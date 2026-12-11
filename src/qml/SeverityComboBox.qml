// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Controls as QQC2
import com.nextcloud.debugarchiveviewer

QQC2.ComboBox {
    id: control

    property int severity: Severity.None

    signal severitySelected(int selected)

    model: [
        i18nc("@item:inlistbox", "All severities"),
        i18nc("@item:inlistbox", "Debug"),
        i18nc("@item:inlistbox", "Info"),
        i18nc("@item:inlistbox", "Warning"),
        i18nc("@item:inlistbox", "Critical"),
        i18nc("@item:inlistbox", "Fatal"),
    ]
    currentIndex: severity - Severity.None
    onActivated: index => control.severitySelected(index + Severity.None)
}
