// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Controls as QQC2

QQC2.ComboBox {
    id: control

    property list<string> categories
    // Empty for all categories.
    property string category

    signal categorySelected(string selected)

    model: [i18nc("@item:inlistbox", "All categories")].concat(categories)
    currentIndex: categories.indexOf(category) + 1
    onActivated: index => control.categorySelected(index === 0 ? "" : categories[index - 1])
}
