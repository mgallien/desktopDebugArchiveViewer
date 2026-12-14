/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logparser.h"
#include "logparser_debug.h"

#include <KCompressionDevice>

#include <algorithm>
#include <array>
#include <numeric>
#include <optional>

using namespace Qt::StringLiterals;

namespace
{
constexpr auto timestampPattern = QStringView(u"0000-00-00 00:00:00:000");
constexpr auto headerSeparator = QStringView(u" [ ");
constexpr auto syncStateMarker = QStringView(u"Sync state changed for folder");
constexpr std::array<QStringView, 5> severityNames{u"debug", u"info", u"warning", u"critical", u"fatal"};

struct Header {
    Severity::Level severity = Severity::None;
    QStringView category;
};

bool isTimestamp(QStringView text)
{
    return std::equal(timestampPattern.cbegin(), timestampPattern.cend(), text.cbegin(), [](QChar pattern, QChar character) {
        return pattern == u'0' ? character.isDigit() : character == pattern;
    });
}

Severity::Level severityFromName(QStringView name)
{
    const auto severityName = std::ranges::find(severityNames, name);
    return severityName == severityNames.cend() ? Severity::None : Severity::Level(severityName - severityNames.cbegin());
}

std::optional<Header> parseHeader(QStringView line)
{
    const auto typeStart = timestampPattern.size() + headerSeparator.size();
    if (line.size() <= typeStart || !isTimestamp(line) || line.sliced(timestampPattern.size(), headerSeparator.size()) != headerSeparator) {
        return {};
    }

    const auto rest = line.sliced(typeStart);
    const auto typeEnd = rest.indexOf(u' ');
    const auto categoryEnd = rest.indexOf(u' ', typeEnd + 1);
    if (typeEnd < 0 || categoryEnd < 0) {
        return {};
    }

    const auto severity = severityFromName(rest.first(typeEnd));
    if (severity == Severity::None) {
        return {};
    }
    return Header{severity, rest.sliced(typeEnd + 1, categoryEnd - typeEnd - 1)};
}

/// The text between the last two quotes of @p line, or an empty view.
QStringView lastQuoted(QStringView line)
{
    const auto closingQuote = std::find(line.crbegin(), line.crend(), u'"');
    const auto openingQuote = closingQuote == line.crend() ? closingQuote : std::find(std::next(closingQuote), line.crend(), u'"');
    return openingQuote == line.crend() ? QStringView() : QStringView(openingQuote.base(), std::prev(closingQuote.base()));
}

/// The text after the last sync state marker of @p text up to the end of its line, or an empty view.
QStringView lastSyncState(QStringView text)
{
    const auto marker = std::find_end(LogParser::executionPolicy, text.cbegin(), text.cend(), syncStateMarker.cbegin(), syncStateMarker.cend());
    if (marker == text.cend()) {
        return {};
    }
    return QStringView(marker, std::find(marker, text.cend(), u'\n'));
}

/// Appends @p path, its ancestor folders and its path segments to @p names.
void appendPathNames(QList<QStringView> &names, QStringView path)
{
    names.append(path);
    for (auto slash = path.indexOf(u'/', 1); slash > 0; slash = path.indexOf(u'/', slash + 1)) {
        names.append(path.first(slash));
    }
    for (const auto segment : path.tokenize(u'/', Qt::SkipEmptyParts)) {
        names.append(segment);
    }
}

/// The names mentioned by the quoted texts of @p line, possibly more than once.
QList<QStringView> mentionedNames(QStringView line)
{
    QList<QStringView> names;
    auto openingQuote = std::find(line.cbegin(), line.cend(), u'"');
    while (openingQuote != line.cend()) {
        const auto closingQuote = std::find(std::next(openingQuote), line.cend(), u'"');
        if (closingQuote == line.cend()) {
            break;
        }
        if (const auto quoted = QStringView(std::next(openingQuote), closingQuote); !quoted.isEmpty()) {
            appendPathNames(names, quoted);
        }
        openingQuote = std::find(std::next(closingQuote), line.cend(), u'"');
    }
    return names;
}

/// The lines of @p text without their line ending.
QList<QStringView> splitLines(QStringView text)
{
    QList<QStringView> lines;
    for (auto lineStart = text.cbegin(); lineStart != text.cend();) {
        const auto lineEnd = std::find(lineStart, text.cend(), u'\n');
        auto line = QStringView(lineStart, lineEnd);
        if (line.endsWith(u'\r')) {
            line.chop(1);
        }
        lines.append(line);
        lineStart = lineEnd == text.cend() ? lineEnd : std::next(lineEnd);
    }
    return lines;
}
}

LogParser::ParsedLog LogParser::parse(const QString &path)
{
    KCompressionDevice device(path);
    if (!device.open(QIODevice::ReadOnly)) {
        qCWarning(lcLogParser) << "cannot open" << path << device.errorString();
        return {};
    }

    ParsedLog result;
    result.text = QString::fromUtf8(device.readAll());

    const auto text = QStringView(result.text);
    const auto lineTexts = splitLines(text);
    QList<std::optional<Header>> headers(lineTexts.size());
    std::transform(executionPolicy, lineTexts.cbegin(), lineTexts.cend(), headers.begin(), parseHeader);

    result.lines.resize(lineTexts.size());
    std::transform(lineTexts.cbegin(),
                   lineTexts.cend(),
                   headers.cbegin(),
                   result.lines.begin(),
                   [&text, &result](QStringView line, const std::optional<Header> &header) {
                       const auto offset = qsizetype(line.data() - text.data());
                       if (!header) {
                           return Line{offset, line.size(), Severity::None, {}};
                       }
                       const auto category = header->category.toString();
                       auto severities = result.categorySeverities.find(category);
                       if (severities == result.categorySeverities.end()) {
                           severities = result.categorySeverities.insert(category, {});
                       }
                       *severities |= Severity::maskOf(header->severity);
                       return Line{offset, line.size(), header->severity, severities.key()};
                   });
    std::inclusive_scan(executionPolicy, result.lines.cbegin(), result.lines.cend(), result.lines.begin(), [](const Line &previous, const Line &current) {
        return current.severity == Severity::None ? Line{current.offset, current.length, previous.severity, previous.category} : current;
    });

    QList<QList<QStringView>> lineNames(lineTexts.size());
    std::transform(executionPolicy, lineTexts.cbegin(), lineTexts.cend(), lineNames.begin(), mentionedNames);
    QHash<QStringView, QList<qsizetype>> linesOfName;
    for (auto lineIndex = qsizetype(0); lineIndex < lineNames.size(); ++lineIndex) {
        for (const auto name : lineNames.at(lineIndex)) {
            auto &lines = linesOfName[name];
            if (lines.isEmpty() || lines.constLast() != lineIndex) {
                lines.append(lineIndex);
            }
        }
    }
    result.mentionedFiles.reserve(linesOfName.size());
    for (auto name = linesOfName.cbegin(); name != linesOfName.cend(); ++name) {
        result.mentionedFiles.insert(name.key().toString(), name.value());
    }

    result.syncResult = lastQuoted(lastSyncState(text)).toString();

    result.categories = result.categorySeverities.keys();
    result.categories.sort();
    qCDebug(lcLogParser) << "parsed" << path << result.lines.size() << "lines," << result.categories.size() << "categories," << result.mentionedFiles.size()
                         << "mentioned names";
    return result;
}
