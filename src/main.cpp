/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "debugarchiveviewer-version.h"

#include <KAboutData>
#include <KLocalizedQmlContext>
#include <KLocalizedString>

#include <QApplication>
#include <QCommandLineParser>
#include <QDir>
#include <QQmlApplicationEngine>
#include <QUrl>

using namespace Qt::StringLiterals;

int main(int argc, char *argv[])
{
    // A QApplication, not a QGuiApplication: the KDE platform theme only provides its native file dialogs to widget applications.
    QApplication app(argc, argv);
    KLocalizedString::setApplicationDomain("desktopdebugarchiveviewer");

    KAboutData aboutData(u"desktopdebugarchiveviewer"_s,
                         i18nc("@title", "Debug Archive Viewer"),
                         QString::fromLatin1(DEBUGARCHIVEVIEWER_VERSION_STRING),
                         i18nc("@info", "Browse the log files of a Nextcloud desktop client debug archive"),
                         KAboutLicense::GPL_V2,
                         i18nc("@info:credit", "© 2026 Nextcloud GmbH and Nextcloud contributors"),
                         {},
                         {},
                         {});
    aboutData.setLicense(KAboutLicense::GPL_V2, KAboutLicense::OrLaterVersions);
    aboutData.setOrganizationDomain("nextcloud.com");
    KAboutData::setApplicationData(aboutData);

    QCommandLineParser parser;
    aboutData.setupCommandLine(&parser);
    parser.addPositionalArgument(u"folder"_s, i18nc("@info:shell", "Folder where a debug archive was extracted"));
    parser.process(app);
    aboutData.processCommandLine(&parser);

    QQmlApplicationEngine engine;
    KLocalization::setupLocalizedContext(&engine);
    if (const auto arguments = parser.positionalArguments(); !arguments.isEmpty()) {
        engine.setInitialProperties({{u"rootFolder"_s, QUrl::fromLocalFile(QDir(arguments.first()).absolutePath())}});
    }
    engine.loadFromModule("com.nextcloud.debugarchiveviewer", "Main");
    if (engine.rootObjects().isEmpty()) {
        return 1;
    }

    return app.exec();
}
