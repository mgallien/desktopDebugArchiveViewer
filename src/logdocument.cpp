/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logdocument.h"
#include "document_debug.h"
#include "filter_debug.h"

#include <QtConcurrentRun>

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
    updateText();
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
    updateText();
}

QStringList LogDocument::categories() const
{
    return _log.categories;
}

QString LogDocument::text() const
{
    return _text;
}

int LogDocument::shownLines() const
{
    return _shownLines;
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
    updateText();
    _loading = false;
    Q_EMIT loadingChanged();
}

void LogDocument::updateText()
{
    const auto text = QStringView(_log.text);
    _text.clear();
    _shownLines = 0;
    for (const auto &line : std::as_const(_log.lines)) {
        const auto severityMatches = _severityFilter == Severity::None || line.severity == _severityFilter;
        const auto categoryMatches = _categoryFilter.isEmpty() || line.category == _categoryFilter;
        if (severityMatches && categoryMatches) {
            _text += text.sliced(line.offset, line.length);
            _text += u'\n';
            ++_shownLines;
        }
    }
    qCDebug(lcFilter) << "lines with severity" << _severityFilter << "and category" << _categoryFilter << ":" << _shownLines << "of" << totalLines();
    Q_EMIT textChanged();
}
