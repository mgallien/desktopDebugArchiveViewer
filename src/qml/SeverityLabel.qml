// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Controls as QQC2
import org.kde.kirigami as Kirigami
import com.nextcloud.debugarchiveviewer

// Shows a severity with the name it has in log files.
QQC2.Label {
    property int severity: Severity.None
    property bool highlighted: false

    readonly property list<string> names: ["", "debug", "info", "warning", "critical", "fatal"]
    readonly property list<color> colors: [
        Kirigami.Theme.disabledTextColor,
        Kirigami.Theme.disabledTextColor,
        Kirigami.Theme.textColor,
        Kirigami.Theme.neutralTextColor,
        Kirigami.Theme.negativeTextColor,
        Kirigami.Theme.negativeTextColor,
    ]

    text: names[severity - Severity.None]
    color: highlighted ? Kirigami.Theme.highlightedTextColor : colors[severity - Severity.None]
    font.bold: severity === Severity.Fatal
}
