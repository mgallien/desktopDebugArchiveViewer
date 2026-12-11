/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include "logparser.h"

#include <QAbstractListModel>
#include <QElapsedTimer>
#include <QFutureWatcher>
#include <QUrl>
#include <QtQml/qqmlregistration.h>

/**
 * Lists the log files found below a folder, typically an extracted debug archive.
 *
 * Rows appear as soon as the folder is listed. The severity and category roles are
 * filled in while the files are scanned in the background.
 */
class LogFileListModel : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QUrl rootFolder READ rootFolder WRITE setRootFolder NOTIFY rootFolderChanged)
    Q_PROPERTY(bool scanning READ scanning NOTIFY scanningChanged)
    /// Sorted categories used in any of the files, known once scanning finished.
    Q_PROPERTY(QStringList categories READ categories NOTIFY categoriesChanged)

public:
    enum Roles {
        FileNameRole = Qt::UserRole + 1,
        RelativePathRole,
        AbsolutePathRole,
        MaxSeverityRole,
        /// LogParser::CategorySeverities of the file.
        CategorySeveritiesRole,
    };
    Q_ENUM(Roles)

    explicit LogFileListModel(QObject *parent = nullptr);

    [[nodiscard]] int rowCount(const QModelIndex &parent = {}) const override;
    [[nodiscard]] QVariant data(const QModelIndex &index, int role) const override;
    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

    [[nodiscard]] QUrl rootFolder() const;
    void setRootFolder(const QUrl &rootFolder);
    [[nodiscard]] bool scanning() const;
    [[nodiscard]] QStringList categories() const;

Q_SIGNALS:
    void rootFolderChanged();
    void scanningChanged();
    void categoriesChanged();

private:
    struct LogFile {
        QString relativePath;
        QString absolutePath;
        LogParser::CategorySeverities categorySeverities;
        Severity::Level maxSeverity = Severity::None;
    };

    void onFileScanned(int row);
    void onScanFinished();

    QUrl _rootFolder;
    QList<LogFile> _files;
    QStringList _categories;
    bool _scanning = false;
    QElapsedTimer _scanTimer;
    QFutureWatcher<LogParser::CategorySeverities> _scanWatcher;
};
