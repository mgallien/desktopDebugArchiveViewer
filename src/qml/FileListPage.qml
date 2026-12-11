// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import com.nextcloud.debugarchiveviewer

Kirigami.ScrollablePage {
    id: page

    required property LogFileListModel files

    signal openFolderRequested()

    title: i18nc("@title", "Log Files")

    actions: [
        Kirigami.Action {
            icon.name: "document-open-folder"
            text: i18nc("@action:button", "Open Folder…")
            onTriggered: page.openFolderRequested()
        }
    ]

    header: QQC2.ToolBar {
        contentItem: RowLayout {
            spacing: Kirigami.Units.smallSpacing

            Item {
                Layout.fillWidth: true
            }

            QQC2.BusyIndicator {
                Layout.preferredHeight: Kirigami.Units.iconSizes.medium
                running: page.files.scanning
                visible: running
            }
        }
    }

    ListView {
        id: fileList

        model: page.files
        delegate: LogFileDelegate {}

        Kirigami.PlaceholderMessage {
            anchors.centerIn: parent
            width: parent.width - Kirigami.Units.gridUnit * 4
            visible: fileList.count === 0 && !page.files.scanning
            icon.name: "folder-open"
            text: page.files.rootFolder.toString() === ""
                  ? i18nc("@info:placeholder", "Open the folder where a debug archive was extracted")
                  : i18nc("@info:placeholder", "No log file matches")
        }
    }
}
