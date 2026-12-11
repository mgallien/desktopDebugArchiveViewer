/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include "logparser.h"

#include <QElapsedTimer>
#include <QFutureWatcher>
#include <QObject>
#include <QtQml/qqmlregistration.h>

/**
 * One log file loaded for display, with the lines filtered by severity and category.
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
    /// Sorted categories used in this file.
    Q_PROPERTY(QStringList categories READ categories NOTIFY categoriesChanged)
    /// The lines passing both filters.
    Q_PROPERTY(QString text READ text NOTIFY textChanged)
    Q_PROPERTY(int shownLines READ shownLines NOTIFY textChanged)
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
    [[nodiscard]] QStringList categories() const;
    [[nodiscard]] QString text() const;
    [[nodiscard]] int shownLines() const;
    [[nodiscard]] int totalLines() const;

Q_SIGNALS:
    void pathChanged();
    void loadingChanged();
    void severityFilterChanged();
    void categoryFilterChanged();
    void categoriesChanged();
    void textChanged();

private:
    void onLoaded();
    void updateText();

    QString _path;
    Severity::Level _severityFilter = Severity::None;
    QString _categoryFilter;
    LogParser::ParsedLog _log;
    QString _text;
    int _shownLines = 0;
    bool _loading = false;
    QElapsedTimer _loadTimer;
    QFutureWatcher<LogParser::ParsedLog> _loadWatcher;
};
