/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logfilelistmodel.h"
#include "testlogs.h"

#include <KLocalizedString>
#include <KZip>

#include <QTemporaryDir>
#include <QTest>

using namespace Qt::StringLiterals;

class TestLogFileListModel : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase()
    {
        KLocalizedString::setApplicationDomain("desktopdebugarchiveviewer");
        QVERIFY(_dir.isValid());
        QVERIFY(TestLogs::write(_dir.path(),
                                u"logs/20261211_1000_nextcloud.log.0"_s,
                                TestLogs::line("warning", "a", "one")
                                    + TestLogs::line("info", "b", "Sync state changed for folder  \"https://cloud.example.com/\" :  \"Success\"")));
        QVERIFY(TestLogs::write(_dir.path(),
                                u"logs/20261211_0900_nextcloud.log.1.gz"_s,
                                TestLogs::line("info", "a", "one") + TestLogs::line("critical", "c", "two")
                                    + TestLogs::line("info", "a", "Completed \"report.odt\"")));
        QVERIFY(TestLogs::write(_dir.path(), u"logs/sub/empty.log"_s, "no header\n"));
        QVERIFY(TestLogs::write(_dir.path(), u"nextcloud.cfg"_s, "[General]\n"));
    }

    void listsLogFilesSortedByPath()
    {
        LogFileListModel model;
        scan(model, _dir.path());

        QCOMPARE(column(model, LogFileListModel::RelativePathRole),
                 QVariantList({u"logs/20261211_0900_nextcloud.log.1.gz"_s, u"logs/20261211_1000_nextcloud.log.0"_s, u"logs/sub/empty.log"_s}));
        QCOMPARE(column(model, LogFileListModel::FileNameRole),
                 QVariantList({u"20261211_0900_nextcloud.log.1.gz"_s, u"20261211_1000_nextcloud.log.0"_s, u"empty.log"_s}));
    }

    void flagsHighestSeverityOfEachFile()
    {
        LogFileListModel model;
        scan(model, _dir.path());

        QCOMPARE(column(model, LogFileListModel::MaxSeverityRole), QVariantList({Severity::Critical, Severity::Warning, Severity::None}));
    }

    void showsFileSeverityAndSyncResultColumns()
    {
        LogFileListModel model;
        scan(model, _dir.path());

        QCOMPARE(model.columnCount(), 3);
        QCOMPARE(headers(model), QVariantList({u"File"_s, u"Highest Severity"_s, u"Sync Result"_s}));
        QCOMPARE(row(model, 0), QVariantList({u"20261211_0900_nextcloud.log.1.gz"_s, Severity::Critical, QString()}));
        QCOMPARE(row(model, 1), QVariantList({u"20261211_1000_nextcloud.log.0"_s, Severity::Warning, u"Success"_s}));
        QCOMPARE(row(model, 2), QVariantList({u"empty.log"_s, Severity::None, QString()}));
    }

    void collectsCategoriesOfAllFiles()
    {
        LogFileListModel model;
        scan(model, _dir.path());

        QCOMPARE(model.categories(), QStringList({u"a"_s, u"b"_s, u"c"_s}));
    }

    void collectsSyncResultsOfAllFiles()
    {
        QTemporaryDir dir;
        QVERIFY(TestLogs::write(dir.path(), u"a.log"_s, TestLogs::syncState("Success")));
        QVERIFY(TestLogs::write(dir.path(), u"b.log.gz"_s, TestLogs::syncState("Error")));
        QVERIFY(TestLogs::write(dir.path(), u"c.log"_s, TestLogs::syncState("Success")));
        QVERIFY(TestLogs::write(dir.path(), u"d.log"_s, TestLogs::line("info", "a", "one")));

        LogFileListModel model;
        scan(model, dir.path());

        QCOMPARE(model.syncResults(), QStringList({u"Error"_s, u"Success"_s}));
        QCOMPARE(column(model, LogFileListModel::SyncResultRole), QVariantList({u"Success"_s, u"Error"_s, u"Success"_s, QString()}));
    }

    void tellsWhichFilesMentionAName()
    {
        QTemporaryDir dir;
        QVERIFY(TestLogs::write(dir.path(), u"a.log"_s, TestLogs::line("info", "a", "Completed \"Documents/report.odt\"")));
        QVERIFY(TestLogs::write(dir.path(), u"b.log.gz"_s, TestLogs::line("info", "a", "Completed \"Photos/report.odt\"")));

        LogFileListModel model;
        scan(model, dir.path());

        QVERIFY(model.mentions(0, u"Documents"_s));
        QVERIFY(!model.mentions(1, u"Documents"_s));
        QVERIFY(model.mentions(0, u"report.odt"_s));
        QVERIFY(model.mentions(1, u"report.odt"_s));
        QVERIFY(!model.mentions(0, u"other.odt"_s));
    }

    void newRootFolderReplacesFiles()
    {
        LogFileListModel model;
        scan(model, _dir.path());
        QVERIFY(model.mentions(0, u"report.odt"_s));
        scan(model, _dir.filePath(u"logs/sub"_s));

        QCOMPARE(column(model, LogFileListModel::RelativePathRole), QVariantList({u"empty.log"_s}));
        QVERIFY(model.categories().isEmpty());
        QVERIFY(model.syncResults().isEmpty());
        QVERIFY(!model.mentions(0, u"report.odt"_s));
    }

    void listsLogFilesOfAnArchive()
    {
        QTemporaryDir dir;
        const auto path = dir.filePath(u"archive.zip"_s);
        KZip archive(path);
        QVERIFY(archive.open(QIODevice::WriteOnly));
        QVERIFY(archive.addLocalDirectory(_dir.filePath(u"logs"_s), u"logs"_s));
        QVERIFY(archive.close());

        LogFileListModel model;
        scan(model, path);

        QCOMPARE(column(model, LogFileListModel::RelativePathRole),
                 QVariantList({u"logs/20261211_0900_nextcloud.log.1.gz"_s, u"logs/20261211_1000_nextcloud.log.0"_s, u"logs/sub/empty.log"_s}));
        QCOMPARE(column(model, LogFileListModel::MaxSeverityRole), QVariantList({Severity::Critical, Severity::Warning, Severity::None}));
    }

    void brokenArchiveHasNoFiles()
    {
        QTemporaryDir dir;
        QVERIFY(TestLogs::write(dir.path(), u"archive.zip"_s, "not a zip"));

        LogFileListModel model;
        scan(model, dir.filePath(u"archive.zip"_s));

        QCOMPARE(model.rowCount(), 0);
    }

private:
    static void scan(LogFileListModel &model, const QString &folder)
    {
        model.setRootFolder(QUrl::fromLocalFile(folder));
        QVERIFY(model.scanning());
        QTRY_VERIFY(!model.scanning());
    }

    static QVariantList column(const LogFileListModel &model, int role)
    {
        QVariantList values;
        for (auto row = 0; row < model.rowCount(); ++row) {
            values.append(model.index(row, 0).data(role));
        }
        return values;
    }

    static QVariantList row(const LogFileListModel &model, int row)
    {
        QVariantList values;
        for (auto column = 0; column < model.columnCount(); ++column) {
            values.append(model.index(row, column).data());
        }
        return values;
    }

    static QVariantList headers(const LogFileListModel &model)
    {
        QVariantList values;
        for (auto column = 0; column < model.columnCount(); ++column) {
            values.append(model.headerData(column, Qt::Horizontal, Qt::DisplayRole));
        }
        return values;
    }

    QTemporaryDir _dir;
};

QTEST_GUILESS_MAIN(TestLogFileListModel)
#include "tst_logfilelistmodel.moc"
