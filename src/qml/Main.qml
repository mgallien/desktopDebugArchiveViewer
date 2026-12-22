// SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Dialogs
import org.kde.kirigami as Kirigami
import com.nextcloud.debugarchiveviewer

Kirigami.ApplicationWindow {
    id: root

    property url rootFolder

    function openFile(path: string, fileName: string) {
        if (pageStack.depth < 2) {
            pageStack.push(logPage);
        }
        logPage.title = fileName;
        logPage.document.severityFilter = filteredFiles.severityFilter;
        logPage.document.categoryFilter = filteredFiles.categoryFilter;
        logPage.document.fileNameFilter = filteredFiles.fileNameFilter;
        logPage.document.path = path;
        pageStack.currentIndex = 1;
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
        files: files
        filteredFiles: filteredFiles

        onOpenArchiveRequested: archiveDialog.open()
        onOpenFolderRequested: folderDialog.open()
        onFileSelected: (path, fileName) => root.openFile(path, fileName)
    }
}
