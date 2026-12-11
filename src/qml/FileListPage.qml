// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import com.nextcloud.debugarchiveviewer

Kirigami.ScrollablePage {
    id: page

    required property LogFileListModel files
    required property LogFileFilterModel filteredFiles

    signal openFolderRequested()
    signal fileSelected(string path, string fileName)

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

            SeverityComboBox {
                severity: page.filteredFiles.severityFilter
                onSeveritySelected: selected => page.filteredFiles.severityFilter = selected
            }

            CategoryComboBox {
                Layout.fillWidth: true
                categories: page.files.categories
                category: page.filteredFiles.categoryFilter
                onCategorySelected: selected => page.filteredFiles.categoryFilter = selected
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

        model: page.filteredFiles
        delegate: LogFileDelegate {
            id: fileDelegate

            onClicked: page.fileSelected(fileDelegate.absolutePath, fileDelegate.fileName)
        }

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
