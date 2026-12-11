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

    padding: 0

    header: QQC2.ToolBar {
        contentItem: RowLayout {
            spacing: Kirigami.Units.smallSpacing

            SeverityComboBox {
                severity: page.document.severityFilter
                onSeveritySelected: selected => page.document.severityFilter = selected
            }

            CategoryComboBox {
                Layout.fillWidth: true
                categories: page.document.categories
                category: page.document.categoryFilter
                onCategorySelected: selected => page.document.categoryFilter = selected
            }

            QQC2.Label {
                // i18n: %1 is the number of lines passing the filters, %2 the number of lines in the file
                text: i18nc("@info:status", "%1 / %2 lines", page.document.shownLines, page.document.totalLines)
            }
        }
    }

    QQC2.ScrollView {
        anchors.fill: parent

        QQC2.TextArea {
            id: textArea

            readOnly: true
            textFormat: TextEdit.PlainText
            wrapMode: TextEdit.NoWrap
            font: Kirigami.Theme.fixedWidthFont
            text: page.document.text

            SyntaxHighlighter {
                textEdit: textArea
                definition: Repository.definitionForName("Log File (simplified)")
                theme: Repository.defaultTheme(Kirigami.ColorUtils.brightnessForColor(Kirigami.Theme.backgroundColor) === Kirigami.ColorUtils.Dark
                                               ? Repository.DarkTheme
                                               : Repository.LightTheme)
            }
        }
    }

    QQC2.BusyIndicator {
        anchors.centerIn: parent
        running: page.document.loading
        visible: running
    }
}
