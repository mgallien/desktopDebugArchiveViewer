/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include "logparser.h"

#include <QAbstractTableModel>
#include <QtQml/qqmlregistration.h>

/**
 * The lines of a log file, one row per line, with the line text as single column.
 */
class LogLineTableModel : public QAbstractTableModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Provided by LogDocument")

public:
    using QAbstractTableModel::QAbstractTableModel;

    [[nodiscard]] int rowCount(const QModelIndex &parent = {}) const override;
    [[nodiscard]] int columnCount(const QModelIndex &parent = {}) const override;
    [[nodiscard]] QVariant data(const QModelIndex &index, int role) const override;

    /// Shows @p lines, whose offsets point into @p text.
    void setLines(const QString &text, const QList<LogParser::Line> &lines);

private:
    QString _text;
    QList<LogParser::Line> _lines;
};
