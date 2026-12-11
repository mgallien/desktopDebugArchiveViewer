/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logparser.h"
#include "logparser_debug.h"

#include <KCompressionDevice>

#include <array>
#include <optional>

using namespace Qt::StringLiterals;

namespace
{
constexpr auto timestampPattern = QStringView(u"0000-00-00 00:00:00:000");
constexpr auto headerSeparator = QStringView(u" [ ");
constexpr std::array<QStringView, 5> severityNames{u"debug", u"info", u"warning", u"critical", u"fatal"};

struct Header {
    Severity::Level severity = Severity::None;
    QStringView category;
};

bool isTimestamp(QStringView text)
{
    for (auto i = qsizetype{0}; i < timestampPattern.size(); ++i) {
        const auto matches = timestampPattern[i] == u'0' ? text[i].isDigit() : text[i] == timestampPattern[i];
        if (!matches) {
            return false;
        }
    }
    return true;
}

Severity::Level severityFromName(QStringView name)
{
    for (auto i = 0; i < int(severityNames.size()); ++i) {
        if (severityNames[i] == name) {
            return Severity::Level(i);
        }
    }
    return Severity::None;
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
    auto severity = Severity::None;
    QString category;
    for (auto offset = qsizetype{0}; offset < text.size();) {
        auto end = text.indexOf(u'\n', offset);
        if (end < 0) {
            end = text.size();
        }
        auto line = text.sliced(offset, end - offset);
        if (line.endsWith(u'\r')) {
            line.chop(1);
        }

        if (const auto header = parseHeader(line)) {
            severity = header->severity;
            auto it = result.categorySeverities.find(header->category.toString());
            if (it == result.categorySeverities.end()) {
                it = result.categorySeverities.insert(header->category.toString(), {});
            }
            *it |= Severity::maskOf(severity);
            category = it.key();
        }

        result.lines.append({offset, line.size(), severity, category});
        offset = end + 1;
    }

    result.categories = result.categorySeverities.keys();
    result.categories.sort();
    qCDebug(lcLogParser) << "parsed" << path << result.lines.size() << "lines," << result.categories.size() << "categories";
    return result;
}
