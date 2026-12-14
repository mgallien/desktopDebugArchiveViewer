// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.syntaxhighlighting
import com.nextcloud.debugarchiveviewer

Kirigami.Page {
    id: page

    readonly property LogDocument document: LogDocument {}
    readonly property var highlightingTheme: Repository.defaultTheme(Kirigami.ColorUtils.brightnessForColor(Kirigami.Theme.backgroundColor) === Kirigami.ColorUtils.Dark
                                                                     ? Repository.DarkTheme
                                                                     : Repository.LightTheme)

    padding: 0

    header: QQC2.ToolBar {
        contentItem: RowLayout {
            spacing: Kirigami.Units.smallSpacing

            SeverityComboBox {
                severity: page.document.severityFilter
                onSeveritySelected: selected => page.document.severityFilter = selected
            }

            FilterComboBox {
                Layout.fillWidth: true
                values: page.document.categories
                allText: i18nc("@item:inlistbox", "All categories")
                value: page.document.categoryFilter
                onValueSelected: selected => page.document.categoryFilter = selected
            }

            Kirigami.SearchField {
                id: fileNameField

                placeholderText: i18nc("@info:placeholder", "File or folder name…")
                onAccepted: page.document.fileNameFilter = text

                Connections {
                    target: page.document

                    function onFileNameFilterChanged() {
                        fileNameField.text = page.document.fileNameFilter;
                    }
                }
            }

            QQC2.Label {
                // i18n: %1 is the number of lines passing the filters, %2 the number of lines in the file
                text: i18nc("@info:status", "%1 / %2 lines", page.document.shownLines, page.document.totalLines)
            }
        }
    }

    QQC2.ScrollView {
        anchors.fill: parent

        TableView {
            model: page.document.lines
            clip: true
            delegate: LogLineDelegate {
                theme: page.highlightingTheme
            }
        }
    }

    QQC2.BusyIndicator {
        anchors.centerIn: parent
        running: page.document.loading
        visible: running
    }
}
