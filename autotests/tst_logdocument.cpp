/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logdocument.h"
#include "testlogs.h"

#include <QTemporaryDir>
#include <QTest>

using namespace Qt::StringLiterals;

namespace
{
const auto infoA = TestLogs::line("info", "a", "one");
const auto warningB = TestLogs::line("warning", "b", "two");
const auto continuation = "  continuation of two\n"_ba;
const auto warningA = TestLogs::line("warning", "a", "three");
}

class TestLogDocument : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase()
    {
        QVERIFY(_dir.isValid());
        QVERIFY(TestLogs::write(_dir.path(), u"test.log.gz"_s, infoA + warningB + continuation + warningA));
    }

    void loadsFile()
    {
        LogDocument document;
        load(document);

        QCOMPARE(document.categories(), QStringList({u"a"_s, u"b"_s}));
        QCOMPARE(document.totalLines(), 4);
        QCOMPARE(document.shownLines(), 4);
        QCOMPARE(shownText(document), QString::fromUtf8(infoA + warningB + continuation + warningA));
    }

    void filtersLines_data()
    {
        QTest::addColumn<Severity::Level>("severity");
        QTest::addColumn<QString>("category");
        QTest::addColumn<QByteArray>("expected");
        QTest::addColumn<int>("shownLines");

        QTest::newRow("severity") << Severity::Warning << QString() << warningB + continuation + warningA << 3;
        QTest::newRow("category") << Severity::None << u"a"_s << infoA + warningA << 2;
        QTest::newRow("severity and category") << Severity::Warning << u"b"_s << warningB + continuation << 2;
        QTest::newRow("unused severity") << Severity::Debug << QString() << QByteArray() << 0;
    }

    void filtersLines()
    {
        QFETCH(Severity::Level, severity);
        QFETCH(QString, category);
        QFETCH(QByteArray, expected);
        QFETCH(int, shownLines);

        LogDocument document;
        load(document);
        document.setSeverityFilter(severity);
        document.setCategoryFilter(category);

        QCOMPARE(shownText(document), QString::fromUtf8(expected));
        QCOMPARE(document.shownLines(), shownLines);
        QCOMPARE(document.totalLines(), 4);
    }

    void appliesFiltersSetBeforeLoading()
    {
        LogDocument document;
        document.setSeverityFilter(Severity::Info);
        load(document);

        QCOMPARE(shownText(document), QString::fromUtf8(infoA));
    }

private:
    static QString shownText(LogDocument &document)
    {
        QString text;
        for (auto row = 0; row < document.lines()->rowCount(); ++row) {
            text += document.lines()->index(row, 0).data().toString() + u'\n';
        }
        return text;
    }

    void load(LogDocument &document)
    {
        document.setPath(_dir.filePath(u"test.log.gz"_s));
        QVERIFY(document.loading());
        QTRY_VERIFY(!document.loading());
    }

    QTemporaryDir _dir;
};

QTEST_GUILESS_MAIN(TestLogDocument)
#include "tst_logdocument.moc"
