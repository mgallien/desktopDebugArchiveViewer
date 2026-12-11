# SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
# SPDX-License-Identifier: GPL-2.0-or-later
add_executable(desktopdebugarchiveviewer main.cpp)

qt_add_qml_module(desktopdebugarchiveviewer
    URI com.nextcloud.debugarchiveviewer
    QML_FILES
        qml/Main.qml
        qml/FileListPage.qml
        qml/LogFileDelegate.qml
        qml/LogPage.qml
        qml/SeverityComboBox.qml
        qml/CategoryComboBox.qml
        qml/SeverityLabel.qml
    SOURCES
        severity.h
        logparser.cpp logparser.h
        logfilelistmodel.cpp logfilelistmodel.h
        logfilefiltermodel.cpp logfilefiltermodel.h
        logdocument.cpp logdocument.h
)

target_include_directories(desktopdebugarchiveviewer PRIVATE ${CMAKE_CURRENT_BINARY_DIR})

target_link_libraries(desktopdebugarchiveviewer PRIVATE
    Qt6::Widgets
    Qt6::Quick
    Qt6::Concurrent
    KF6::Archive
    KF6::CoreAddons
    KF6::I18n
    KF6::I18nQml
)

install(TARGETS desktopdebugarchiveviewer ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
