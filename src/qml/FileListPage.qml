// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

pragma ComponentBehavior: Bound

import QtQml.Models
import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import Qt.labs.qmlmodels
import org.kde.kirigami as Kirigami
import com.nextcloud.debugarchiveviewer

Kirigami.ScrollablePage {
    id: page

    required property LogFileListModel files
    required property LogFileFilterModel filteredFiles
    readonly property string currentPath: currentFileData(LogFileListModel.AbsolutePathRole)
    readonly property string currentFileName: currentFileData(LogFileListModel.FileNameRole)

    signal openArchiveRequested()
    signal openFolderRequested()

    function currentFileData(role: int): string {
        return fileTable.currentRow < 0 ? "" : filteredFiles.data(fileTable.index(fileTable.currentRow, 0), role);
    }

    title: i18nc("@title", "Log Files")

    actions: [
        Kirigami.Action {
            icon.name: "document-open"
            text: i18nc("@action:button", "Open Archive…")
            onTriggered: page.openArchiveRequested()
        },
        Kirigami.Action {
            icon.name: "document-open-folder"
            text: i18nc("@action:button", "Open Folder…")
            onTriggered: page.openFolderRequested()
        }
    ]

    header: ColumnLayout {
        spacing: 0

        QQC2.ToolBar {
            Layout.fillWidth: true

            contentItem: RowLayout {
                spacing: Kirigami.Units.smallSpacing

                SeverityComboBox {
                    severity: page.filteredFiles.severityFilter
                    onSeveritySelected: selected => page.filteredFiles.severityFilter = selected
                }

                FilterComboBox {
                    Layout.fillWidth: true
                    values: page.files.categories
                    allText: i18nc("@item:inlistbox", "All categories")
                    value: page.filteredFiles.categoryFilter
                    onValueSelected: selected => page.filteredFiles.categoryFilter = selected
                }

                FilterComboBox {
                    values: page.files.syncResults
                    allText: i18nc("@item:inlistbox", "All sync results")
                    value: page.filteredFiles.syncResultFilter
                    onValueSelected: selected => page.filteredFiles.syncResultFilter = selected
                }

                Kirigami.SearchField {
                    placeholderText: i18nc("@info:placeholder", "File or folder name…")
                    onAccepted: page.filteredFiles.fileNameFilter = text
                }

                QQC2.BusyIndicator {
                    Layout.preferredHeight: Kirigami.Units.iconSizes.medium
                    running: page.files.scanning
                    visible: running
                }
            }
        }

        QQC2.HorizontalHeaderView {
            id: fileTableHeader

            Layout.fillWidth: true
            syncView: fileTable
            clip: true
        }
    }

    TableView {
        id: fileTable

        model: page.filteredFiles
        selectionModel: ItemSelectionModel {}
        clip: true
        resizableColumns: true
        columnWidthProvider: column => Math.max(fileTableHeader.implicitColumnWidth(column), implicitColumnWidth(column))

        Connections {
            target: page.files

            function onScanningChanged() {
                fileTable.forceLayout();
            }
        }

        delegate: DelegateChooser {
            DelegateChoice {
                column: LogFileListModel.MaxSeverityColumn

                LogFileDelegate {
                    id: severityCell

                    contentItem: SeverityLabel {
                        severity: severityCell.model.maxSeverity
                        highlighted: severityCell.highlighted
                    }
                }
            }

            DelegateChoice {
                LogFileDelegate {}
            }
        }

        Kirigami.PlaceholderMessage {
            parent: fileTable
            anchors.centerIn: parent
            width: parent.width - Kirigami.Units.gridUnit * 4
            visible: fileTable.rows === 0 && !page.files.scanning
            icon.name: "folder-open"
            text: page.files.rootFolder.toString() === ""
                  ? i18nc("@info:placeholder", "Open a debug archive or the folder where it was extracted")
                  : i18nc("@info:placeholder", "No log file matches")
        }
    }
}
