/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logfilelistmodel.h"
#include "scan_debug.h"

#include <KLocalizedString>
#include <KZip>

#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QtConcurrentMap>

#include <algorithm>
#include <functional>
#include <numeric>

using namespace Qt::StringLiterals;

namespace
{
/// The parsed file without its text and lines, which the list does not need.
LogParser::ParsedLog scanFile(const QString &path)
{
    auto log = LogParser::parse(path);
    log.text.clear();
    log.lines = {};
    for (auto &lines : log.mentionedFiles) {
        lines = {};
    }
    return log;
}

QStringList sortedUnique(QStringList values)
{
    std::sort(LogParser::executionPolicy, values.begin(), values.end());
    values.erase(std::unique(LogParser::executionPolicy, values.begin(), values.end()), values.end());
    return values;
}
}

LogFileListModel::LogFileListModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    connect(&_scanWatcher, &QFutureWatcherBase::resultReadyAt, this, &LogFileListModel::onFileScanned);
    connect(&_scanWatcher, &QFutureWatcherBase::finished, this, &LogFileListModel::onScanFinished);
}

int LogFileListModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : int(_files.size());
}

int LogFileListModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : ColumnCount;
}

QVariant LogFileListModel::data(const QModelIndex &index, int role) const
{
    if (!checkIndex(index, CheckIndexOption::IndexIsValid | CheckIndexOption::ParentIsInvalid)) {
        return {};
    }

    const auto &file = _files.at(index.row());
    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case MaxSeverityColumn:
            return file.maxSeverity;
        case SyncResultColumn:
            return file.syncResult;
        default:
            return data(index, FileNameRole);
        }
    }
    switch (role) {
    case FileNameRole:
        return QFileInfo(file.relativePath).fileName();
    case RelativePathRole:
        return file.relativePath;
    case AbsolutePathRole:
        return file.absolutePath;
    case MaxSeverityRole:
        return file.maxSeverity;
    case CategorySeveritiesRole:
        return QVariant::fromValue(file.categorySeverities);
    case SyncResultRole:
        return file.syncResult;
    default:
        return {};
    }
}

QVariant LogFileListModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole) {
        return {};
    }
    switch (section) {
    case FileNameColumn:
        return i18nc("@title:column", "File");
    case MaxSeverityColumn:
        return i18nc("@title:column", "Highest Severity");
    case SyncResultColumn:
        return i18nc("@title:column", "Sync Result");
    default:
        return {};
    }
}

QHash<int, QByteArray> LogFileListModel::roleNames() const
{
    return {
        {Qt::DisplayRole, "display"},
        {FileNameRole, "fileName"},
        {RelativePathRole, "relativePath"},
        {AbsolutePathRole, "absolutePath"},
        {MaxSeverityRole, "maxSeverity"},
        {CategorySeveritiesRole, "categorySeverities"},
        {SyncResultRole, "syncResult"},
    };
}

QUrl LogFileListModel::rootFolder() const
{
    return _rootFolder;
}

void LogFileListModel::setRootFolder(const QUrl &rootFolder)
{
    if (_rootFolder == rootFolder) {
        return;
    }
    _rootFolder = rootFolder;
    Q_EMIT rootFolderChanged();

    if (_scanning) {
        qCDebug(lcScan) << "cancelling the scan of the previous folder";
    }
    _scanWatcher.cancel();

    const auto root = QDir(logFolder());
    if (!root.exists()) {
        qCWarning(lcScan) << "folder does not exist" << root.path();
    }
    QList<LogFile> files;
    QDirIterator it(root.path(), {u"*.log"_s, u"*.log.*"_s, u"*.gz"_s}, QDir::Files, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        const auto path = it.next();
        files.append({root.relativeFilePath(path), path, {}, Severity::None, {}});
    }
    std::sort(LogParser::executionPolicy, files.begin(), files.end(), [](const LogFile &left, const LogFile &right) {
        return left.relativePath < right.relativePath;
    });
    QStringList paths(files.size());
    std::transform(LogParser::executionPolicy, files.cbegin(), files.cend(), paths.begin(), [](const LogFile &file) {
        return file.absolutePath;
    });

    beginResetModel();
    _files = files;
    _filesMentioning.clear();
    endResetModel();

    if (!_categories.isEmpty()) {
        _categories.clear();
        Q_EMIT categoriesChanged();
    }
    if (!_syncResults.isEmpty()) {
        _syncResults.clear();
        Q_EMIT syncResultsChanged();
    }

    qCInfo(lcScan) << "found" << paths.size() << "log files in" << root.path();
    _scanTimer.start();
    _scanWatcher.setFuture(QtConcurrent::mapped(paths, scanFile));
    if (!_scanning) {
        _scanning = true;
        Q_EMIT scanningChanged();
    }
}

QString LogFileListModel::logFolder()
{
    const auto path = _rootFolder.toLocalFile();
    if (!QFileInfo(path).isFile()) {
        return path;
    }
    _extractedArchive.emplace();
    KZip archive(path);
    if (!archive.open(QIODevice::ReadOnly) || !archive.directory()->copyTo(_extractedArchive->path())) {
        qCWarning(lcScan) << "cannot extract" << path << archive.errorString();
    }
    return _extractedArchive->path();
}

bool LogFileListModel::scanning() const
{
    return _scanning;
}

QStringList LogFileListModel::categories() const
{
    return _categories;
}

QStringList LogFileListModel::syncResults() const
{
    return _syncResults;
}

bool LogFileListModel::mentions(int row, const QString &name) const
{
    const auto rows = _filesMentioning.constFind(name);
    return rows != _filesMentioning.cend() && rows->testBit(row);
}

void LogFileListModel::onFileScanned(int row)
{
    auto &file = _files[row];
    const auto log = _scanWatcher.resultAt(row);
    file.categorySeverities = log.categorySeverities;
    file.syncResult = log.syncResult;
    for (auto name = log.mentionedFiles.keyBegin(); name != log.mentionedFiles.keyEnd(); ++name) {
        auto &rows = _filesMentioning[*name];
        rows.resize(_files.size());
        rows.setBit(row);
    }
    file.maxSeverity = Severity::highest(std::reduce(LogParser::executionPolicy,
                                                     file.categorySeverities.cbegin(),
                                                     file.categorySeverities.cend(),
                                                     Severity::Mask{0},
                                                     std::bit_or<Severity::Mask>()));

    Q_EMIT dataChanged(index(row, 0), index(row, ColumnCount - 1), {Qt::DisplayRole, MaxSeverityRole, CategorySeveritiesRole, SyncResultRole});
}

void LogFileListModel::onScanFinished()
{
    QStringList categories;
    QStringList syncResults;
    for (const auto &file : std::as_const(_files)) {
        categories.append(file.categorySeverities.keys());
        if (!file.syncResult.isEmpty()) {
            syncResults.append(file.syncResult);
        }
    }
    _categories = sortedUnique(categories);
    _syncResults = sortedUnique(syncResults);
    qCInfo(lcScan) << "scanned" << _files.size() << "files in" << _scanTimer.elapsed() << "ms," << _categories.size() << "categories," << _syncResults.size()
                   << "sync results";
    Q_EMIT categoriesChanged();
    Q_EMIT syncResultsChanged();
    _scanning = false;
    Q_EMIT scanningChanged();
    if (auto results = _scanWatcher.future(); results.resultCount() > 0) {
        // Taking the first result discards the others, whose names are in _filesMentioning now.
        results.takeResult();
    }
}
