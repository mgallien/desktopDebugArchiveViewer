/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logdocument.h"
#include "document_debug.h"
#include "filter_debug.h"

#include <QtConcurrentRun>

#include <algorithm>

LogDocument::LogDocument(QObject *parent)
    : QObject(parent)
{
    connect(&_loadWatcher, &QFutureWatcherBase::finished, this, &LogDocument::onLoaded);
}

QString LogDocument::path() const
{
    return _path;
}

void LogDocument::setPath(const QString &path)
{
    if (_path == path) {
        return;
    }
    _path = path;
    Q_EMIT pathChanged();

    qCDebug(lcDocument) << "loading" << _path;
    _loadTimer.start();
    _loadWatcher.setFuture(QtConcurrent::run(&LogParser::parse, _path));
    if (!_loading) {
        _loading = true;
        Q_EMIT loadingChanged();
    }
}

bool LogDocument::loading() const
{
    return _loading;
}

Severity::Level LogDocument::severityFilter() const
{
    return _severityFilter;
}

void LogDocument::setSeverityFilter(Severity::Level severityFilter)
{
    if (_severityFilter == severityFilter) {
        return;
    }
    _severityFilter = severityFilter;
    Q_EMIT severityFilterChanged();
    updateLines();
}

QString LogDocument::categoryFilter() const
{
    return _categoryFilter;
}

void LogDocument::setCategoryFilter(const QString &categoryFilter)
{
    if (_categoryFilter == categoryFilter) {
        return;
    }
    _categoryFilter = categoryFilter;
    Q_EMIT categoryFilterChanged();
    updateLines();
}

QString LogDocument::fileNameFilter() const
{
    return _fileNameFilter;
}

void LogDocument::setFileNameFilter(const QString &fileNameFilter)
{
    if (_fileNameFilter == fileNameFilter) {
        return;
    }
    _fileNameFilter = fileNameFilter;
    Q_EMIT fileNameFilterChanged();
    updateLines();
}

QStringList LogDocument::categories() const
{
    return _log.categories;
}

LogLineTableModel *LogDocument::lines()
{
    return &_lines;
}

int LogDocument::shownLines() const
{
    return _lines.rowCount();
}

int LogDocument::totalLines() const
{
    return int(_log.lines.size());
}

void LogDocument::onLoaded()
{
    _log = _loadWatcher.result();
    qCInfo(lcDocument) << "loaded" << _path << _log.lines.size() << "lines in" << _loadTimer.elapsed() << "ms";
    Q_EMIT categoriesChanged();
    updateLines();
    _loading = false;
    Q_EMIT loadingChanged();
}

void LogDocument::updateLines()
{
    auto candidates = _log.lines;
    if (!_fileNameFilter.isEmpty()) {
        const auto mentioning = _log.mentionedFiles.value(_fileNameFilter);
        candidates = QList<LogParser::Line>(mentioning.size());
        std::transform(LogParser::executionPolicy, mentioning.cbegin(), mentioning.cend(), candidates.begin(), [this](qsizetype index) {
            return _log.lines.at(index);
        });
    }

    QList<LogParser::Line> shown(candidates.size());
    const auto shownEnd = std::copy_if(LogParser::executionPolicy, candidates.cbegin(), candidates.cend(), shown.begin(), [this](const LogParser::Line &line) {
        const auto severityMatches = _severityFilter == Severity::None || line.severity == _severityFilter;
        const auto categoryMatches = _categoryFilter.isEmpty() || line.category == _categoryFilter;
        return severityMatches && categoryMatches;
    });
    shown.erase(shownEnd, shown.end());
    _lines.setLines(_log.text, shown);
    qCDebug(lcFilter) << "lines with severity" << _severityFilter << ", category" << _categoryFilter << "and name" << _fileNameFilter << ":" << shownLines()
                      << "of" << totalLines();
    Q_EMIT shownLinesChanged();
}
