/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include "severity.h"

#include <QSortFilterProxyModel>
#include <QtQml/qqmlregistration.h>

/**
 * Filters a LogFileListModel down to the files containing lines with a given severity
 * and category, and with a given sync result. When both the severity and the category
 * filters are set, a single line must match both of them.
 */
class LogFileFilterModel : public QSortFilterProxyModel
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(Severity::Level severityFilter READ severityFilter WRITE setSeverityFilter NOTIFY severityFilterChanged)
    /// Empty to accept every category.
    Q_PROPERTY(QString categoryFilter READ categoryFilter WRITE setCategoryFilter NOTIFY categoryFilterChanged)
    /// Empty to accept every sync result.
    Q_PROPERTY(QString syncResultFilter READ syncResultFilter WRITE setSyncResultFilter NOTIFY syncResultFilterChanged)

public:
    using QSortFilterProxyModel::QSortFilterProxyModel;

    [[nodiscard]] Severity::Level severityFilter() const;
    void setSeverityFilter(Severity::Level severityFilter);
    [[nodiscard]] QString categoryFilter() const;
    void setCategoryFilter(const QString &categoryFilter);
    [[nodiscard]] QString syncResultFilter() const;
    void setSyncResultFilter(const QString &syncResultFilter);

Q_SIGNALS:
    void severityFilterChanged();
    void categoryFilterChanged();
    void syncResultFilterChanged();

protected:
    [[nodiscard]] bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;

private:
    void startFilterChange();
    void finishFilterChange();

    Severity::Level _severityFilter = Severity::None;
    QString _categoryFilter;
    QString _syncResultFilter;
};
