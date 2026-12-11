// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

QQC2.ItemDelegate {
    id: delegate

    required property string fileName
    required property string relativePath
    required property string absolutePath
    required property int maxSeverity

    width: ListView.view.width

    contentItem: RowLayout {
        spacing: Kirigami.Units.largeSpacing

        SeverityLabel {
            Layout.preferredWidth: Kirigami.Units.gridUnit * 4
            severity: delegate.maxSeverity
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 0

            QQC2.Label {
                Layout.fillWidth: true
                text: delegate.fileName
                elide: Text.ElideMiddle
            }

            QQC2.Label {
                Layout.fillWidth: true
                text: delegate.relativePath
                elide: Text.ElideMiddle
                font: Kirigami.Theme.smallFont
                color: Kirigami.Theme.disabledTextColor
            }
        }
    }
}
