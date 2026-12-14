/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include <KCompressionDevice>

#include <QDir>
#include <QFile>
#include <QFileInfo>

#include <memory>

namespace TestLogs
{
/// A log line in the desktop client format, ending with a line feed.
inline QByteArray line(const QByteArray &type, const QByteArray &category, const QByteArray &message)
{
    return "2026-12-11 10:00:00:000 [ " + type + ' ' + category + " file.cpp:42 ]:\t" + message + '\n';
}

/// A sync state line of the desktop client announcing @p state.
inline QByteArray syncState(const QByteArray &state)
{
    return line("info", "nextcloud.gui.application", "Sync state changed for folder  \"https://cloud.example.com/\" :  \"" + state + '"');
}

/// Writes @p content below @p root, gzip-compressed when @p relativePath ends in ".gz".
inline bool write(const QString &root, const QString &relativePath, const QByteArray &content)
{
    const auto path = QDir(root).filePath(relativePath);
    if (!QDir().mkpath(QFileInfo(path).path())) {
        return false;
    }
    auto device = relativePath.endsWith(QLatin1String(".gz")) ? std::unique_ptr<QIODevice>(new KCompressionDevice(path, KCompressionDevice::GZip))
                                                              : std::unique_ptr<QIODevice>(new QFile(path));
    return device->open(QIODevice::WriteOnly) && device->write(content) == content.size();
}
}
