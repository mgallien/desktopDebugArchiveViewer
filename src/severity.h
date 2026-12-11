/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>

/**
 * Severity of a log line, matching the %{type} values of Qt message patterns.
 */
namespace Severity
{
Q_NAMESPACE
QML_ELEMENT

enum Level {
    /// As a filter: every severity passes. As the highest severity of a file: no line was recognized.
    None = -1,
    Debug,
    Info,
    Warning,
    Critical,
    Fatal,
};
Q_ENUM_NS(Level)

/// Set of severities, one bit per Level.
using Mask = quint8;

[[nodiscard]] constexpr Mask maskOf(Level level)
{
    return level == None ? Mask{0} : Mask(1u << level);
}

/// The highest severity contained in @p mask, or None for an empty mask.
[[nodiscard]] constexpr Level highest(Mask mask)
{
    for (auto level = Fatal; level > None; level = Level(level - 1)) {
        if (mask & maskOf(level)) {
            return level;
        }
    }
    return None;
}
}
