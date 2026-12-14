/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logparser.h"
#include "testlogs.h"

#include <QRegularExpression>
#include <QTemporaryDir>
#include <QTest>

using namespace Qt::StringLiterals;

class TestLogParser : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase()
    {
        QVERIFY(_dir.isValid());
    }

    void readsHeaderFields_data()
    {
        QTest::addColumn<QByteArray>("content");
        QTest::addColumn<Severity::Level>("severity");
        QTest::addColumn<QString>("category");
        QTest::addColumn<QString>("text");

        QTest::newRow("debug with function") << "2026-12-11 10:00:00:000 [ debug nextcloud.sync.engine engine.cpp:12 ]\t[ OCC::SyncEngine::start ]:\tstart\n"_ba
                                             << Severity::Debug << u"nextcloud.sync.engine"_s
                                             << u"2026-12-11 10:00:00:000 [ debug nextcloud.sync.engine engine.cpp:12 ]\t[ OCC::SyncEngine::start ]:\tstart"_s;
        QTest::newRow("info") << TestLogs::line("info", "nextcloud.gui.application", "started") << Severity::Info << u"nextcloud.gui.application"_s
                              << u"2026-12-11 10:00:00:000 [ info nextcloud.gui.application file.cpp:42 ]:\tstarted"_s;
        QTest::newRow("warning") << TestLogs::line("warning", "nextcloud.sync.networkjob", "timeout") << Severity::Warning << u"nextcloud.sync.networkjob"_s
                                 << u"2026-12-11 10:00:00:000 [ warning nextcloud.sync.networkjob file.cpp:42 ]:\ttimeout"_s;
        QTest::newRow("critical") << TestLogs::line("critical", "nextcloud.sync.database", "corrupt") << Severity::Critical << u"nextcloud.sync.database"_s
                                  << u"2026-12-11 10:00:00:000 [ critical nextcloud.sync.database file.cpp:42 ]:\tcorrupt"_s;
        QTest::newRow("fatal") << TestLogs::line("fatal", "nextcloud.gui.application", "abort") << Severity::Fatal << u"nextcloud.gui.application"_s
                               << u"2026-12-11 10:00:00:000 [ fatal nextcloud.gui.application file.cpp:42 ]:\tabort"_s;
        QTest::newRow("windows line ending") << "2026-12-11 10:00:00:000 [ info nextcloud.gui.application file.cpp:42 ]:\tstarted\r\n"_ba << Severity::Info
                                             << u"nextcloud.gui.application"_s
                                             << u"2026-12-11 10:00:00:000 [ info nextcloud.gui.application file.cpp:42 ]:\tstarted"_s;
        QTest::newRow("unknown type") << TestLogs::line("trace", "nextcloud.gui.application", "started") << Severity::None << QString()
                                      << u"2026-12-11 10:00:00:000 [ trace nextcloud.gui.application file.cpp:42 ]:\tstarted"_s;
        QTest::newRow("no timestamp") << "[ info nextcloud.gui.application file.cpp:42 ]:\tstarted\n"_ba << Severity::None << QString()
                                      << u"[ info nextcloud.gui.application file.cpp:42 ]:\tstarted"_s;
    }

    void readsHeaderFields()
    {
        QFETCH(QByteArray, content);
        QFETCH(Severity::Level, severity);
        QFETCH(QString, category);
        QFETCH(QString, text);

        const auto log = parseContent(content);

        QCOMPARE(log.lines.size(), 1);
        const auto &line = log.lines.first();
        QCOMPARE(line.severity, severity);
        QCOMPARE(line.category, category);
        QCOMPARE(log.text.sliced(line.offset, line.length), text);
    }

    void splitsLines_data()
    {
        QTest::addColumn<QByteArray>("content");
        QTest::addColumn<QStringList>("lines");

        QTest::newRow("empty file") << QByteArray() << QStringList();
        QTest::newRow("trailing line feed") << "a\nb\n"_ba << QStringList({u"a"_s, u"b"_s});
        QTest::newRow("no trailing line feed") << "a\nb"_ba << QStringList({u"a"_s, u"b"_s});
        QTest::newRow("empty lines") << "a\n\n\nb\n\n"_ba << QStringList({u"a"_s, QString(), QString(), u"b"_s, QString()});
        QTest::newRow("windows line endings") << "a\r\n\r\nb\r\n"_ba << QStringList({u"a"_s, QString(), u"b"_s});
    }

    void splitsLines()
    {
        QFETCH(QByteArray, content);
        QFETCH(QStringList, lines);

        const auto log = parseContent(content);

        QStringList texts;
        for (const auto &line : log.lines) {
            texts.append(log.text.sliced(line.offset, line.length));
        }
        QCOMPARE(texts, lines);
    }

    void continuationLinesInheritHeader()
    {
        const auto log = parseContent(TestLogs::line("warning", "nextcloud.sync.engine", "first") + "second\n");

        QCOMPARE(log.lines.size(), 2);
        QCOMPARE(log.lines.at(1).severity, Severity::Warning);
        QCOMPARE(log.lines.at(1).category, u"nextcloud.sync.engine"_s);
        QCOMPARE(log.text.sliced(log.lines.at(1).offset, log.lines.at(1).length), u"second"_s);
    }

    void recordsSeveritiesPerCategory()
    {
        const auto log = parseContent(TestLogs::line("warning", "a", "one") + TestLogs::line("info", "b", "two") + TestLogs::line("critical", "a", "three"));

        const auto expected = LogParser::CategorySeverities{
            {u"a"_s, Severity::maskOf(Severity::Warning) | Severity::maskOf(Severity::Critical)},
            {u"b"_s, Severity::maskOf(Severity::Info)},
        };
        QCOMPARE(log.categorySeverities, expected);
        QCOMPARE(log.categories, QStringList({u"a"_s, u"b"_s}));
    }

    void readsSyncResult_data()
    {
        QTest::addColumn<QByteArray>("content");
        QTest::addColumn<QString>("syncResult");

        const auto start = TestLogs::line("info", "nextcloud.sync.engine", "start");
        const auto syncState = [](const QByteArray &state) {
            return TestLogs::line("info",
                                  "nextcloud.gui.application",
                                  "Sync state changed for folder  \"https://cloud.example.com/remote.php/dav/files/user/\" :  \"" + state + '"');
        };
        QTest::newRow("sync state line") << start + syncState("Success, some files were ignored.") << u"Success, some files were ignored."_s;
        QTest::newRow("last sync state line") << syncState("Preparing to sync") + syncState("Sync running") + syncState("Error") + start << u"Error"_s;
        QTest::newRow("no sync state line") << start << QString();
    }

    void readsSyncResult()
    {
        QFETCH(QByteArray, content);
        QFETCH(QString, syncResult);

        QCOMPARE(parseContent(content).syncResult, syncResult);
    }

    void indexesMentionedNames_data()
    {
        QTest::addColumn<QByteArray>("content");
        QTest::addColumn<LogParser::MentionedFiles>("expected");

        const auto lineOf = [](const QByteArray &message) {
            return TestLogs::line("info", "nextcloud.sync.propagator", message);
        };
        const auto onFirstLine = QList<qsizetype>{0};

        QTest::newRow("path") << lineOf("Completed \"Documents/Projects/report.odt\"")
                              << LogParser::MentionedFiles{
                                     {u"Documents/Projects/report.odt"_s, onFirstLine},
                                     {u"Documents"_s, onFirstLine},
                                     {u"Documents/Projects"_s, onFirstLine},
                                     {u"Projects"_s, onFirstLine},
                                     {u"report.odt"_s, onFirstLine},
                                 };
        QTest::newRow("absolute path") << lineOf("Watching \"/home/user/Nextcloud\"")
                                       << LogParser::MentionedFiles{
                                              {u"/home/user/Nextcloud"_s, onFirstLine},
                                              {u"/home"_s, onFirstLine},
                                              {u"/home/user"_s, onFirstLine},
                                              {u"home"_s, onFirstLine},
                                              {u"user"_s, onFirstLine},
                                              {u"Nextcloud"_s, onFirstLine},
                                          };
        QTest::newRow("folder with trailing slash") << lineOf("Discovered \"Documents/\"")
                                                    << LogParser::MentionedFiles{
                                                           {u"Documents/"_s, onFirstLine},
                                                           {u"Documents"_s, onFirstLine},
                                                       };
        QTest::newRow("name without folder") << lineOf("Completed \"report.odt\"") << LogParser::MentionedFiles{{u"report.odt"_s, onFirstLine}};
        QTest::newRow("several quotes on one line") << lineOf("Moved \"a.txt\" to \"b.txt\"")
                                                    << LogParser::MentionedFiles{{u"a.txt"_s, onFirstLine}, {u"b.txt"_s, onFirstLine}};
        QTest::newRow("same name twice on one line") << lineOf("Renamed \"a/b\" to \"b\"")
                                                     << LogParser::MentionedFiles{
                                                            {u"a/b"_s, onFirstLine},
                                                            {u"a"_s, onFirstLine},
                                                            {u"b"_s, onFirstLine},
                                                        };
        QTest::newRow("name on several lines") << lineOf("Completed \"a.txt\"") + lineOf("idle") + lineOf("Removed \"a.txt\"")
                                               << LogParser::MentionedFiles{{u"a.txt"_s, {0, 2}}};
        QTest::newRow("continuation line") << lineOf("Conflicts:") + "  \"a.txt\"\n" << LogParser::MentionedFiles{{u"a.txt"_s, {1}}};
        QTest::newRow("no quote") << lineOf("idle") << LogParser::MentionedFiles{};
        QTest::newRow("empty quotes") << lineOf("Etag \"\"") << LogParser::MentionedFiles{};
        QTest::newRow("unbalanced quote") << lineOf("Moved \"a.txt\" to \"b.txt") << LogParser::MentionedFiles{{u"a.txt"_s, onFirstLine}};
    }

    void indexesMentionedNames()
    {
        QFETCH(QByteArray, content);
        QFETCH(LogParser::MentionedFiles, expected);

        QCOMPARE(parseContent(content).mentionedFiles, expected);
    }

    void compressedAndPlainFilesGiveSameResult()
    {
        const auto plain = LogParser::parse(QFINDTESTDATA("data/20261211_1000_nextcloud.log.0"));
        const auto compressed = LogParser::parse(QFINDTESTDATA("data/20261211_1000_nextcloud.log.0.gz"));

        QVERIFY(!plain.lines.isEmpty());
        QCOMPARE(compressed.text, plain.text);
        QCOMPARE(compressed.lines.size(), plain.lines.size());
        QCOMPARE(compressed.categorySeverities, plain.categorySeverities);
    }

    void missingFileGivesEmptyResult()
    {
        QTest::ignoreMessage(QtWarningMsg, QRegularExpression(u"^cannot open .*missing\\.log"_s));
        const auto log = LogParser::parse(_dir.filePath(u"missing.log"_s));

        QVERIFY(log.text.isEmpty());
        QVERIFY(log.lines.isEmpty());
        QVERIFY(log.categories.isEmpty());
    }

private:
    LogParser::ParsedLog parseContent(const QByteArray &content)
    {
        const auto fileName = u"test.log"_s;
        if (!TestLogs::write(_dir.path(), fileName, content)) {
            qFatal("cannot write test log");
        }
        return LogParser::parse(_dir.filePath(fileName));
    }

    QTemporaryDir _dir;
};

QTEST_GUILESS_MAIN(TestLogParser)
#include "tst_logparser.moc"
