// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Dialogs
import org.kde.kirigami as Kirigami
import com.nextcloud.debugarchiveviewer

Kirigami.ApplicationWindow {
    id: root

    property url rootFolder

    title: i18nc("@title:window", "Debug Archive Viewer")

    LogFileListModel {
        id: files

        rootFolder: root.rootFolder
    }

    LogFileFilterModel {
        id: filteredFiles

        sourceModel: files
    }

    FolderDialog {
        id: folderDialog

        onAccepted: root.rootFolder = selectedFolder
    }

    pageStack.initialPage: FileListPage {
        files: files
        filteredFiles: filteredFiles

        onOpenFolderRequested: folderDialog.open()
    }
}
