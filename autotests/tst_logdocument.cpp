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
const auto infoA = TestLogs::line("info", "a", "Completed \"Documents/report.odt\"");
const auto warningB = TestLogs::line("warning", "b", "Conflict on \"Photos/report.odt\"");
const auto continuation = "  continuation of two\n"_ba;
const auto warningA = TestLogs::line("warning", "a", "Removed \"Documents/old.odt\"");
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
        QTest::addColumn<QString>("fileName");
        QTest::addColumn<QByteArray>("expected");
        QTest::addColumn<int>("shownLines");

        QTest::newRow("severity") << Severity::Warning << QString() << QString() << warningB + continuation + warningA << 3;
        QTest::newRow("category") << Severity::None << u"a"_s << QString() << infoA + warningA << 2;
        QTest::newRow("severity and category") << Severity::Warning << u"b"_s << QString() << warningB + continuation << 2;
        QTest::newRow("unused severity") << Severity::Debug << QString() << QString() << QByteArray() << 0;
        QTest::newRow("file name") << Severity::None << QString() << u"report.odt"_s << infoA + warningB << 2;
        QTest::newRow("folder name") << Severity::None << QString() << u"Documents"_s << infoA + warningA << 2;
        QTest::newRow("full path") << Severity::None << QString() << u"Documents/old.odt"_s << warningA << 1;
        QTest::newRow("unknown name") << Severity::None << QString() << u"other.odt"_s << QByteArray() << 0;
        QTest::newRow("file name and severity") << Severity::Warning << QString() << u"report.odt"_s << warningB << 1;
        QTest::newRow("file name and category") << Severity::None << u"a"_s << u"Photos"_s << QByteArray() << 0;
    }

    void filtersLines()
    {
        QFETCH(Severity::Level, severity);
        QFETCH(QString, category);
        QFETCH(QString, fileName);
        QFETCH(QByteArray, expected);
        QFETCH(int, shownLines);

        LogDocument document;
        load(document);
        document.setSeverityFilter(severity);
        document.setCategoryFilter(category);
        document.setFileNameFilter(fileName);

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

    void appliesFileNameFilterSetBeforeLoading()
    {
        LogDocument document;
        document.setFileNameFilter(u"Photos"_s);
        load(document);

        QCOMPARE(shownText(document), QString::fromUtf8(warningB));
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
