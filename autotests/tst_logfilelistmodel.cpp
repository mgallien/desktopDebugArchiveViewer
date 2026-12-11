/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logfilelistmodel.h"
#include "testlogs.h"

#include <QTemporaryDir>
#include <QTest>

using namespace Qt::StringLiterals;

class TestLogFileListModel : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase()
    {
        QVERIFY(_dir.isValid());
        QVERIFY(
            TestLogs::write(_dir.path(), u"logs/20261211_1000_nextcloud.log.0"_s, TestLogs::line("warning", "a", "one") + TestLogs::line("info", "b", "two")));
        QVERIFY(TestLogs::write(_dir.path(),
                                u"logs/20261211_0900_nextcloud.log.1.gz"_s,
                                TestLogs::line("info", "a", "one") + TestLogs::line("critical", "c", "two")));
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

    void collectsCategoriesOfAllFiles()
    {
        LogFileListModel model;
        scan(model, _dir.path());

        QCOMPARE(model.categories(), QStringList({u"a"_s, u"b"_s, u"c"_s}));
    }

    void newRootFolderReplacesFiles()
    {
        LogFileListModel model;
        scan(model, _dir.path());
        scan(model, _dir.filePath(u"logs/sub"_s));

        QCOMPARE(column(model, LogFileListModel::RelativePathRole), QVariantList({u"empty.log"_s}));
        QVERIFY(model.categories().isEmpty());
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
            values.append(model.index(row).data(role));
        }
        return values;
    }

    QTemporaryDir _dir;
};

QTEST_GUILESS_MAIN(TestLogFileListModel)
#include "tst_logfilelistmodel.moc"
