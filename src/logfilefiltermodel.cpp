/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logfilefiltermodel.h"
#include "filter_debug.h"

#include "logfilelistmodel.h"

#include <algorithm>

Severity::Level LogFileFilterModel::severityFilter() const
{
    return _severityFilter;
}

void LogFileFilterModel::setSeverityFilter(Severity::Level severityFilter)
{
    if (_severityFilter == severityFilter) {
        return;
    }
    startFilterChange();
    _severityFilter = severityFilter;
    finishFilterChange();
    Q_EMIT severityFilterChanged();
}

QString LogFileFilterModel::categoryFilter() const
{
    return _categoryFilter;
}

void LogFileFilterModel::setCategoryFilter(const QString &categoryFilter)
{
    if (_categoryFilter == categoryFilter) {
        return;
    }
    startFilterChange();
    _categoryFilter = categoryFilter;
    finishFilterChange();
    Q_EMIT categoryFilterChanged();
}

QString LogFileFilterModel::syncResultFilter() const
{
    return _syncResultFilter;
}

void LogFileFilterModel::setSyncResultFilter(const QString &syncResultFilter)
{
    if (_syncResultFilter == syncResultFilter) {
        return;
    }
    startFilterChange();
    _syncResultFilter = syncResultFilter;
    finishFilterChange();
    Q_EMIT syncResultFilterChanged();
}

QString LogFileFilterModel::fileNameFilter() const
{
    return _fileNameFilter;
}

void LogFileFilterModel::setFileNameFilter(const QString &fileNameFilter)
{
    if (_fileNameFilter == fileNameFilter) {
        return;
    }
    startFilterChange();
    _fileNameFilter = fileNameFilter;
    finishFilterChange();
    Q_EMIT fileNameFilterChanged();
}

void LogFileFilterModel::startFilterChange()
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 10, 0)
    beginFilterChange();
#endif
}

void LogFileFilterModel::finishFilterChange()
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 10, 0)
    endFilterChange(QSortFilterProxyModel::Direction::Rows);
#else
    invalidateRowsFilter();
#endif
    qCDebug(lcFilter) << "files with severity" << _severityFilter << ", category" << _categoryFilter << ", sync result" << _syncResultFilter << "and name"
                      << _fileNameFilter << ":" << rowCount() << "of" << (sourceModel() ? sourceModel()->rowCount() : 0);
}

bool LogFileFilterModel::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
    const auto index = sourceModel()->index(sourceRow, 0, sourceParent);
    if (!_syncResultFilter.isEmpty() && index.data(LogFileListModel::SyncResultRole).toString() != _syncResultFilter) {
        return false;
    }
    if (!_fileNameFilter.isEmpty()) {
        const auto files = qobject_cast<const LogFileListModel *>(sourceModel());
        if (!files || !files->mentions(sourceRow, _fileNameFilter)) {
            return false;
        }
    }

    const auto categorySeverities = index.data(LogFileListModel::CategorySeveritiesRole).value<LogParser::CategorySeverities>();
    const auto matchesSeverity = [this](Severity::Mask mask) {
        return _severityFilter == Severity::None || (mask & Severity::maskOf(_severityFilter));
    };

    if (_categoryFilter.isEmpty()) {
        return _severityFilter == Severity::None || std::ranges::any_of(categorySeverities, matchesSeverity);
    }
    const auto it = categorySeverities.constFind(_categoryFilter);
    return it != categorySeverities.cend() && matchesSeverity(*it);
}
