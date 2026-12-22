/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include "logparser.h"

#include <QAbstractTableModel>
#include <QBitArray>
#include <QElapsedTimer>
#include <QFutureWatcher>
#include <QTemporaryDir>
#include <QUrl>
#include <QtQml/qqmlregistration.h>

#include <optional>

/**
 * Lists the log files found below a folder or in a zipped debug archive.
 *
 * Rows appear as soon as the folder is listed. The severity, category, sync result and
 * mentioned names data are filled in while the files are scanned in the background. The roles give the same
 * value in every column.
 */
class LogFileListModel : public QAbstractTableModel
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QUrl rootFolder READ rootFolder WRITE setRootFolder NOTIFY rootFolderChanged)
    Q_PROPERTY(bool scanning READ scanning NOTIFY scanningChanged)
    /// Sorted categories used in any of the files, known once scanning finished.
    Q_PROPERTY(QStringList categories READ categories NOTIFY categoriesChanged)
    /// Sorted sync results of the files, known once scanning finished.
    Q_PROPERTY(QStringList syncResults READ syncResults NOTIFY syncResultsChanged)

public:
    enum Roles {
        FileNameRole = Qt::UserRole + 1,
        RelativePathRole,
        AbsolutePathRole,
        MaxSeverityRole,
        /// LogParser::CategorySeverities of the file.
        CategorySeveritiesRole,
        SyncResultRole,
    };
    Q_ENUM(Roles)

    enum Columns {
        FileNameColumn,
        MaxSeverityColumn,
        SyncResultColumn,
        ColumnCount,
    };
    Q_ENUM(Columns)

    explicit LogFileListModel(QObject *parent = nullptr);

    [[nodiscard]] int rowCount(const QModelIndex &parent = {}) const override;
    [[nodiscard]] int columnCount(const QModelIndex &parent = {}) const override;
    [[nodiscard]] QVariant data(const QModelIndex &index, int role) const override;
    [[nodiscard]] QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

    [[nodiscard]] QUrl rootFolder() const;
    void setRootFolder(const QUrl &rootFolder);
    [[nodiscard]] bool scanning() const;
    [[nodiscard]] QStringList categories() const;
    [[nodiscard]] QStringList syncResults() const;
    /// Whether the file at @p row mentions @p name, a name as indexed in LogParser::MentionedFiles.
    [[nodiscard]] bool mentions(int row, const QString &name) const;

Q_SIGNALS:
    void rootFolderChanged();
    void scanningChanged();
    void categoriesChanged();
    void syncResultsChanged();

private:
    struct LogFile {
        QString relativePath;
        QString absolutePath;
        LogParser::CategorySeverities categorySeverities;
        Severity::Level maxSeverity = Severity::None;
        QString syncResult;
    };

    [[nodiscard]] QString logFolder();
    void onFileScanned(int row);
    void onScanFinished();

    QUrl _rootFolder;
    std::optional<QTemporaryDir> _extractedArchive;
    QList<LogFile> _files;
    QStringList _categories;
    QStringList _syncResults;
    /// One bit per row, set when the file mentions the name. Kept for all files at once,
    /// so a name mentioned by many files is stored once.
    QHash<QString, QBitArray> _filesMentioning;
    bool _scanning = false;
    QElapsedTimer _scanTimer;
    QFutureWatcher<LogParser::ParsedLog> _scanWatcher;
};
