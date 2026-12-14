/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "loglinetablemodel.h"

int LogLineTableModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : int(_lines.size());
}

int LogLineTableModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : 1;
}

QVariant LogLineTableModel::data(const QModelIndex &index, int role) const
{
    if (role != Qt::DisplayRole || !checkIndex(index, CheckIndexOption::IndexIsValid | CheckIndexOption::ParentIsInvalid)) {
        return {};
    }
    const auto &line = _lines.at(index.row());
    return _text.sliced(line.offset, line.length);
}

void LogLineTableModel::setLines(const QString &text, const QList<LogParser::Line> &lines)
{
    beginResetModel();
    _text = text;
    _lines = lines;
    endResetModel();
}
