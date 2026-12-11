/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logfilelistmodel.h"
#include "scan_debug.h"

#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QSet>
#include <QtConcurrentMap>

#include <algorithm>

using namespace Qt::StringLiterals;

namespace
{
LogParser::CategorySeverities scanFile(const QString &path)
{
    return LogParser::parse(path).categorySeverities;
}
}

LogFileListModel::LogFileListModel(QObject *parent)
    : QAbstractListModel(parent)
{
    connect(&_scanWatcher, &QFutureWatcherBase::resultReadyAt, this, &LogFileListModel::onFileScanned);
    connect(&_scanWatcher, &QFutureWatcherBase::finished, this, &LogFileListModel::onScanFinished);
}

int LogFileListModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : int(_files.size());
}

QVariant LogFileListModel::data(const QModelIndex &index, int role) const
{
    if (!checkIndex(index, CheckIndexOption::IndexIsValid | CheckIndexOption::ParentIsInvalid)) {
        return {};
    }

    const auto &file = _files.at(index.row());
    switch (role) {
    case Qt::DisplayRole:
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
    default:
        return {};
    }
}

QHash<int, QByteArray> LogFileListModel::roleNames() const
{
    return {
        {FileNameRole, "fileName"},
        {RelativePathRole, "relativePath"},
        {AbsolutePathRole, "absolutePath"},
        {MaxSeverityRole, "maxSeverity"},
        {CategorySeveritiesRole, "categorySeverities"},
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

    const auto root = QDir(_rootFolder.toLocalFile());
    if (!root.exists()) {
        qCWarning(lcScan) << "folder does not exist" << root.path();
    }
    QList<LogFile> files;
    QStringList paths;
    QDirIterator it(root.path(), {u"*.log"_s, u"*.log.*"_s, u"*.gz"_s}, QDir::Files, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        const auto path = it.next();
        files.append({root.relativeFilePath(path), path, {}, Severity::None});
    }
    std::ranges::sort(files, {}, &LogFile::relativePath);
    for (const auto &file : std::as_const(files)) {
        paths.append(file.absolutePath);
    }

    beginResetModel();
    _files = files;
    endResetModel();

    if (!_categories.isEmpty()) {
        _categories.clear();
        Q_EMIT categoriesChanged();
    }

    qCInfo(lcScan) << "found" << paths.size() << "log files in" << root.path();
    _scanTimer.start();
    _scanWatcher.setFuture(QtConcurrent::mapped(paths, scanFile));
    if (!_scanning) {
        _scanning = true;
        Q_EMIT scanningChanged();
    }
}

bool LogFileListModel::scanning() const
{
    return _scanning;
}

QStringList LogFileListModel::categories() const
{
    return _categories;
}

void LogFileListModel::onFileScanned(int row)
{
    auto &file = _files[row];
    file.categorySeverities = _scanWatcher.resultAt(row);
    auto mask = Severity::Mask{0};
    for (const auto severities : std::as_const(file.categorySeverities)) {
        mask |= severities;
    }
    file.maxSeverity = Severity::highest(mask);

    const auto changed = index(row);
    Q_EMIT dataChanged(changed, changed, {MaxSeverityRole, CategorySeveritiesRole});
}

void LogFileListModel::onScanFinished()
{
    QSet<QString> categories;
    for (const auto &file : std::as_const(_files)) {
        categories.unite(QSet<QString>(file.categorySeverities.keyBegin(), file.categorySeverities.keyEnd()));
    }
    _categories = categories.values();
    _categories.sort();
    qCInfo(lcScan) << "scanned" << _files.size() << "files in" << _scanTimer.elapsed() << "ms," << _categories.size() << "categories";
    Q_EMIT categoriesChanged();
    _scanning = false;
    Q_EMIT scanningChanged();
}
