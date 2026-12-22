// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Dialogs
import org.kde.kirigami as Kirigami
import com.nextcloud.debugarchiveviewer

Kirigami.ApplicationWindow {
    id: root

    property url rootFolder

    function showCurrentFile() {
        if (fileListPage.currentPath === "") {
            pageStack.pop(fileListPage);
            return;
        }
        if (pageStack.depth < 2) {
            pageStack.push(logPage);
        }
        logPage.document.severityFilter = filteredFiles.severityFilter;
        logPage.document.categoryFilter = filteredFiles.categoryFilter;
        logPage.document.fileNameFilter = filteredFiles.fileNameFilter;
        logPage.document.path = fileListPage.currentPath;
    }

    title: i18nc("@title:window", "Debug Archive Viewer")

    LogFileListModel {
        id: files

        rootFolder: root.rootFolder
    }

    LogFileFilterModel {
        id: filteredFiles

        sourceModel: files
    }

    LogPage {
        id: logPage

        visible: false
        title: fileListPage.currentFileName
    }

    FileDialog {
        id: archiveDialog

        nameFilters: [i18nc("@item:inlistbox", "Debug archives (*.zip)")]
        onAccepted: root.rootFolder = selectedFile
    }

    FolderDialog {
        id: folderDialog

        onAccepted: root.rootFolder = selectedFolder
    }

    pageStack.initialPage: FileListPage {
        id: fileListPage

        files: files
        filteredFiles: filteredFiles

        onOpenArchiveRequested: archiveDialog.open()
        onOpenFolderRequested: folderDialog.open()
        onCurrentPathChanged: root.showCurrentFile()
    }
}
