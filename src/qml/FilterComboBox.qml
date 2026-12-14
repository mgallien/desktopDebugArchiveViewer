// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Controls as QQC2

QQC2.ComboBox {
    id: control

    property list<string> values
    // Empty for all values.
    property string value
    required property string allText

    signal valueSelected(string selected)

    model: [allText].concat(values)
    currentIndex: values.indexOf(value) + 1
    onActivated: index => control.valueSelected(index === 0 ? "" : values[index - 1])
}
