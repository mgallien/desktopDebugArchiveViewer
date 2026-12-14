/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include "severity.h"

#include <QHash>
#include <QList>
#include <QString>
#include <QStringList>

#include <execution>

/**
 * Parses log files written with the desktop client message pattern:
 * "%{time yyyy-MM-dd hh:mm:ss:zzz} [ %{type} %{category} %{file}:%{line} ]...".
 * Files ending in a compression suffix such as ".gz" are decompressed while reading.
 */
namespace LogParser
{
/// Execution policy of the standard algorithms processing log data.
inline constexpr auto executionPolicy = std::execution::par;

/// The severities used by each category of a log file.
using CategorySeverities = QHash<QString, Severity::Mask>;

/// The sorted indices of the lines mentioning each name. A line mentions every quoted text
/// it contains, as the client quotes paths, plus each ancestor folder and path segment of it.
using MentionedFiles = QHash<QString, QList<qsizetype>>;

struct Line {
    qsizetype offset = 0;
    qsizetype length = 0;
    /// Lines without a header belong to the previous message and share its severity and category.
    Severity::Level severity = Severity::None;
    QString category;
};

struct ParsedLog {
    QString text;
    QList<Line> lines;
    CategorySeverities categorySeverities;
    /// Sorted keys of categorySeverities.
    QStringList categories;
    /// The last sync state of the file, such as "Success", or empty when the file has none.
    QString syncResult;
    MentionedFiles mentionedFiles;
};

/// Returns an empty result when the file cannot be read.
[[nodiscard]] ParsedLog parse(const QString &path);
}
