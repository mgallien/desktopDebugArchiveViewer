// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Controls as QQC2

// One cell of the log file table.
QQC2.ItemDelegate {
    required property var model
    required property int row

    text: model.display
}
