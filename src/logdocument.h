/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include "loglinetablemodel.h"
#include "logparser.h"

#include <QElapsedTimer>
#include <QFutureWatcher>
#include <QObject>
#include <QtQml/qqmlregistration.h>

/**
 * One log file loaded for display, with the lines filtered by severity, category and
 * mentioned file or folder name.
 */
class LogDocument : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QString path READ path WRITE setPath NOTIFY pathChanged)
    Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)
    Q_PROPERTY(Severity::Level severityFilter READ severityFilter WRITE setSeverityFilter NOTIFY severityFilterChanged)
    /// Empty to show every category.
    Q_PROPERTY(QString categoryFilter READ categoryFilter WRITE setCategoryFilter NOTIFY categoryFilterChanged)
    /// A name as indexed in LogParser::MentionedFiles, empty to show every line.
    Q_PROPERTY(QString fileNameFilter READ fileNameFilter WRITE setFileNameFilter NOTIFY fileNameFilterChanged)
    /// Sorted categories used in this file.
    Q_PROPERTY(QStringList categories READ categories NOTIFY categoriesChanged)
    /// The lines passing all filters.
    Q_PROPERTY(LogLineTableModel *lines READ lines CONSTANT)
    Q_PROPERTY(int shownLines READ shownLines NOTIFY shownLinesChanged)
    Q_PROPERTY(int totalLines READ totalLines NOTIFY categoriesChanged)

public:
    explicit LogDocument(QObject *parent = nullptr);

    [[nodiscard]] QString path() const;
    void setPath(const QString &path);
    [[nodiscard]] bool loading() const;
    [[nodiscard]] Severity::Level severityFilter() const;
    void setSeverityFilter(Severity::Level severityFilter);
    [[nodiscard]] QString categoryFilter() const;
    void setCategoryFilter(const QString &categoryFilter);
    [[nodiscard]] QString fileNameFilter() const;
    void setFileNameFilter(const QString &fileNameFilter);
    [[nodiscard]] QStringList categories() const;
    [[nodiscard]] LogLineTableModel *lines();
    [[nodiscard]] int shownLines() const;
    [[nodiscard]] int totalLines() const;

Q_SIGNALS:
    void pathChanged();
    void loadingChanged();
    void severityFilterChanged();
    void categoryFilterChanged();
    void fileNameFilterChanged();
    void categoriesChanged();
    void shownLinesChanged();

private:
    void onLoaded();
    void updateLines();

    QString _path;
    Severity::Level _severityFilter = Severity::None;
    QString _categoryFilter;
    QString _fileNameFilter;
    LogParser::ParsedLog _log;
    LogLineTableModel _lines;
    bool _loading = false;
    QElapsedTimer _loadTimer;
    QFutureWatcher<LogParser::ParsedLog> _loadWatcher;
};
