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
                                TestLogs::line("warning", "a", "one") + TestLogs::line("info", "b", "two") + TestLogs::syncState("Success")));
        QVERIFY(TestLogs::write(_dir.path(), u"b.log.gz"_s, TestLogs::line("info", "a", "one") + TestLogs::syncState("Error")));
        QVERIFY(TestLogs::write(_dir.path(), u"c.log"_s, "no header\n"));

        _files.setRootFolder(QUrl::fromLocalFile(_dir.path()));
        QTRY_VERIFY(!_files.scanning());
    }

    void filtersFiles_data()
    {
        QTest::addColumn<Severity::Level>("severity");
        QTest::addColumn<QString>("category");
        QTest::addColumn<QString>("syncResult");
        QTest::addColumn<QStringList>("expected");

        QTest::newRow("no filter") << Severity::None << QString() << QString() << QStringList{u"a.log"_s, u"b.log.gz"_s, u"c.log"_s};
        QTest::newRow("severity below the highest of a file") << Severity::Info << QString() << QString() << QStringList{u"a.log"_s, u"b.log.gz"_s};
        QTest::newRow("highest severity") << Severity::Warning << QString() << QString() << QStringList{u"a.log"_s};
        QTest::newRow("unused severity") << Severity::Fatal << QString() << QString() << QStringList{};
        QTest::newRow("category in several files") << Severity::None << u"a"_s << QString() << QStringList{u"a.log"_s, u"b.log.gz"_s};
        QTest::newRow("category in one file") << Severity::None << u"b"_s << QString() << QStringList{u"a.log"_s};
        QTest::newRow("unknown category") << Severity::None << u"z"_s << QString() << QStringList{};
        QTest::newRow("severity and category on one line") << Severity::Info << u"b"_s << QString() << QStringList{u"a.log"_s};
        QTest::newRow("severity and category on different lines") << Severity::Warning << u"b"_s << QString() << QStringList{};
        QTest::newRow("sync result") << Severity::None << QString() << u"Success"_s << QStringList{u"a.log"_s};
        QTest::newRow("other sync result") << Severity::None << QString() << u"Error"_s << QStringList{u"b.log.gz"_s};
        QTest::newRow("unknown sync result") << Severity::None << QString() << u"Aborted"_s << QStringList{};
        QTest::newRow("sync result and severity") << Severity::Info << QString() << u"Error"_s << QStringList{u"b.log.gz"_s};
        QTest::newRow("sync result and other severity") << Severity::Warning << QString() << u"Error"_s << QStringList{};
        QTest::newRow("sync result and category") << Severity::None << u"b"_s << u"Success"_s << QStringList{u"a.log"_s};
        QTest::newRow("sync result and other category") << Severity::None << u"b"_s << u"Error"_s << QStringList{};
    }

    void filtersFiles()
    {
        QFETCH(Severity::Level, severity);
        QFETCH(QString, category);
        QFETCH(QString, syncResult);
        QFETCH(QStringList, expected);

        LogFileFilterModel filter;
        filter.setSourceModel(&_files);
        filter.setSeverityFilter(severity);
        filter.setCategoryFilter(category);
        filter.setSyncResultFilter(syncResult);

        QStringList fileNames;
        for (auto row = 0; row < filter.rowCount(); ++row) {
            fileNames.append(filter.index(row, 0).data(LogFileListModel::FileNameRole).toString());
        }
        QCOMPARE(fileNames, expected);
    }

private:
    QTemporaryDir _dir;
    LogFileListModel _files;
};

QTEST_GUILESS_MAIN(TestLogFileFilterModel)
#include "tst_logfilefiltermodel.moc"
