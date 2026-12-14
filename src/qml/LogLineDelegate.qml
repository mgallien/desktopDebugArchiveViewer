// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import org.kde.kirigami as Kirigami
import org.kde.syntaxhighlighting

// One log line, highlighted on its own.
TextEdit {
    id: delegate

    required property string display
    property alias theme: highlighter.theme

    text: display
    readOnly: true
    selectByMouse: true
    textFormat: TextEdit.PlainText
    wrapMode: TextEdit.NoWrap
    font: Kirigami.Theme.fixedWidthFont
    color: Kirigami.Theme.textColor
    selectionColor: Kirigami.Theme.highlightColor
    selectedTextColor: Kirigami.Theme.highlightedTextColor

    SyntaxHighlighter {
        id: highlighter

        textEdit: delegate
        definition: Repository.definitionForName("Log File (simplified)")
    }
}
