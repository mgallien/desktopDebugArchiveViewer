/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-FileCopyrightText: 2018 Nextcloud GmbH and Nextcloud contributors
 * SPDX-FileCopyrightText: 2012 ownCloud GmbH
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "app_debug.h"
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
    // The desktop client message pattern, so the viewer can also open its own logs.
    qSetMessagePattern(u"%{time yyyy-MM-dd hh:mm:ss:zzz} [ %{type} %{category} %{file}:%{line} ]%{if-debug}\t[ %{function} ]%{endif}:\t%{message}"_s);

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
    aboutData.setDesktopFileName(u"com.nextcloud.desktopdebugarchiveviewer"_s);
    KAboutData::setApplicationData(aboutData);

    QCommandLineParser parser;
    aboutData.setupCommandLine(&parser);
    parser.addPositionalArgument(u"path"_s, i18nc("@info:shell", "Debug archive, or folder where it was extracted"));
    parser.process(app);
    aboutData.processCommandLine(&parser);

    qCInfo(lcApp) << aboutData.displayName() << aboutData.version();

    QQmlApplicationEngine engine;
    KLocalization::setupLocalizedContext(&engine);
    if (const auto arguments = parser.positionalArguments(); !arguments.isEmpty()) {
        const auto rootFolder = QUrl::fromLocalFile(QDir(arguments.first()).absolutePath());
        qCInfo(lcApp) << "opening" << rootFolder.toLocalFile();
        engine.setInitialProperties({{u"rootFolder"_s, rootFolder}});
    }
    engine.loadFromModule("com.nextcloud.debugarchiveviewer", "Main");
    if (engine.rootObjects().isEmpty()) {
        qCCritical(lcApp) << "cannot load the user interface";
        return 1;
    }

    return app.exec();
}
