/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logfilefiltermodel.h"
#include "logfilelistmodel.h"
#include "testlogs.h"

#include <QTemporaryDir>
#include <QTest>

using namespace Qt::StringLiterals;

class TestLogFileFilterModel : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase()
    {
        QVERIFY(_dir.isValid());
        QVERIFY(TestLogs::write(_dir.path(),
                                u"a.log"_s,
                                TestLogs::line("warning", "a", "one") + TestLogs::line("info", "b", "two") + TestLogs::syncState("Success")
                                    + TestLogs::line("info", "b", "Completed \"Documents/report.odt\"")));
        QVERIFY(TestLogs::write(_dir.path(),
                                u"b.log.gz"_s,
                                TestLogs::line("info", "a", "one") + TestLogs::syncState("Error")
                                    + TestLogs::line("info", "a", "Completed \"Photos/report.odt\"")));
        QVERIFY(TestLogs::write(_dir.path(), u"c.log"_s, "no header\n"));

        _files.setRootFolder(QUrl::fromLocalFile(_dir.path()));
        QTRY_VERIFY(!_files.scanning());
    }

    void filtersFiles_data()
    {
        QTest::addColumn<Severity::Level>("severity");
        QTest::addColumn<QString>("category");
        QTest::addColumn<QString>("syncResult");
        QTest::addColumn<QString>("fileName");
        QTest::addColumn<QStringList>("expected");

        QTest::newRow("no filter") << Severity::None << QString() << QString() << QString() << QStringList{u"a.log"_s, u"b.log.gz"_s, u"c.log"_s};
        QTest::newRow("severity below the highest of a file")
            << Severity::Info << QString() << QString() << QString() << QStringList{u"a.log"_s, u"b.log.gz"_s};
        QTest::newRow("highest severity") << Severity::Warning << QString() << QString() << QString() << QStringList{u"a.log"_s};
        QTest::newRow("unused severity") << Severity::Fatal << QString() << QString() << QString() << QStringList{};
        QTest::newRow("category in several files") << Severity::None << u"a"_s << QString() << QString() << QStringList{u"a.log"_s, u"b.log.gz"_s};
        QTest::newRow("category in one file") << Severity::None << u"b"_s << QString() << QString() << QStringList{u"a.log"_s};
        QTest::newRow("unknown category") << Severity::None << u"z"_s << QString() << QString() << QStringList{};
        QTest::newRow("severity and category on one line") << Severity::Info << u"b"_s << QString() << QString() << QStringList{u"a.log"_s};
        QTest::newRow("severity and category on different lines") << Severity::Warning << u"b"_s << QString() << QString() << QStringList{};
        QTest::newRow("sync result") << Severity::None << QString() << u"Success"_s << QString() << QStringList{u"a.log"_s};
        QTest::newRow("other sync result") << Severity::None << QString() << u"Error"_s << QString() << QStringList{u"b.log.gz"_s};
        QTest::newRow("unknown sync result") << Severity::None << QString() << u"Aborted"_s << QString() << QStringList{};
        QTest::newRow("sync result and severity") << Severity::Info << QString() << u"Error"_s << QString() << QStringList{u"b.log.gz"_s};
        QTest::newRow("sync result and other severity") << Severity::Warning << QString() << u"Error"_s << QString() << QStringList{};
        QTest::newRow("sync result and category") << Severity::None << u"b"_s << u"Success"_s << QString() << QStringList{u"a.log"_s};
        QTest::newRow("sync result and other category") << Severity::None << u"b"_s << u"Error"_s << QString() << QStringList{};
        QTest::newRow("file name in several files") << Severity::None << QString() << QString() << u"report.odt"_s << QStringList{u"a.log"_s, u"b.log.gz"_s};
        QTest::newRow("folder name") << Severity::None << QString() << QString() << u"Documents"_s << QStringList{u"a.log"_s};
        QTest::newRow("full path") << Severity::None << QString() << QString() << u"Photos/report.odt"_s << QStringList{u"b.log.gz"_s};
        QTest::newRow("partial name") << Severity::None << QString() << QString() << u"report"_s << QStringList{};
        QTest::newRow("unknown name") << Severity::None << QString() << QString() << u"other.odt"_s << QStringList{};
        QTest::newRow("name and severity") << Severity::Warning << QString() << QString() << u"report.odt"_s << QStringList{u"a.log"_s};
        QTest::newRow("name and category") << Severity::None << u"b"_s << QString() << u"Photos"_s << QStringList{};
        QTest::newRow("name and sync result") << Severity::None << QString() << u"Error"_s << u"report.odt"_s << QStringList{u"b.log.gz"_s};
    }

    void filtersFiles()
    {
        QFETCH(Severity::Level, severity);
        QFETCH(QString, category);
        QFETCH(QString, syncResult);
        QFETCH(QString, fileName);
        QFETCH(QStringList, expected);

        LogFileFilterModel filter;
        filter.setSourceModel(&_files);
        filter.setSeverityFilter(severity);
        filter.setCategoryFilter(category);
        filter.setSyncResultFilter(syncResult);
        filter.setFileNameFilter(fileName);

        QCOMPARE(fileNames(filter), expected);
    }

    void filtersWithoutReadingFilesAgain()
    {
        QTemporaryDir dir;
        QVERIFY(TestLogs::write(dir.path(), u"a.log"_s, TestLogs::line("warning", "a", "idle") + TestLogs::syncState("Error")));
        QVERIFY(TestLogs::write(dir.path(), u"b.log.gz"_s, TestLogs::line("info", "b", "Completed \"report.odt\"") + TestLogs::syncState("Success")));
        LogFileListModel files;
        files.setRootFolder(QUrl::fromLocalFile(dir.path()));
        QTRY_VERIFY(!files.scanning());
        LogFileFilterModel filter;
        filter.setSourceModel(&files);

        QVERIFY(dir.remove());

        filter.setFileNameFilter(u"report.odt"_s);
        QCOMPARE(fileNames(filter), QStringList{u"b.log.gz"_s});
        filter.setFileNameFilter({});
        filter.setSeverityFilter(Severity::Warning);
        QCOMPARE(fileNames(filter), QStringList{u"a.log"_s});
        filter.setSeverityFilter(Severity::None);
        filter.setCategoryFilter(u"a"_s);
        QCOMPARE(fileNames(filter), QStringList{u"a.log"_s});
        filter.setCategoryFilter({});
        filter.setSyncResultFilter(u"Success"_s);
        QCOMPARE(fileNames(filter), QStringList{u"b.log.gz"_s});
    }

private:
    static QStringList fileNames(const LogFileFilterModel &filter)
    {
        QStringList names;
        for (auto row = 0; row < filter.rowCount(); ++row) {
            names.append(filter.index(row, 0).data(LogFileListModel::FileNameRole).toString());
        }
        return names;
    }

    QTemporaryDir _dir;
    LogFileListModel _files;
};

QTEST_GUILESS_MAIN(TestLogFileFilterModel)
#include "tst_logfilefiltermodel.moc"
