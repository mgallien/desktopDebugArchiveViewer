/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logparser.h"
#include "testlogs.h"

#include <QTemporaryDir>
#include <QTest>

using namespace Qt::StringLiterals;

namespace
{
constexpr auto lineCount = 500'000;
}

class BenchLogParser : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase()
    {
        QVERIFY(_dir.isValid());
        QByteArray content;
        for (auto i = 0; i < lineCount; ++i) {
            content += TestLogs::line(i % 10 ? "info" : "warning",
                                      i % 3 ? "nextcloud.sync.networkjob" : "nextcloud.sync.engine",
                                      "OCC::PropfindJob created for \"https://cloud.example.com\" + \"/remote.php/dav/files/user/Documents/Projects\" \"\"");
        }
        QVERIFY(TestLogs::write(_dir.path(), u"big.log"_s, content));
    }

    void parse()
    {
        const auto path = _dir.filePath(u"big.log"_s);
        auto log = LogParser::ParsedLog();
        QBENCHMARK {
            log = LogParser::parse(path);
        }
        QCOMPARE(log.lines.size(), lineCount);
    }

private:
    QTemporaryDir _dir;
};

QTEST_GUILESS_MAIN(BenchLogParser)
#include "bench_logparser.moc"
