# SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
# SPDX-License-Identifier: GPL-2.0-or-later
add_library(debugarchiveviewer_logging STATIC)
ecm_qt_declare_logging_category(debugarchiveviewer_logging
    HEADER logparser_debug.h
    IDENTIFIER lcLogParser
    CATEGORY_NAME nextcloud.debugarchiveviewer.logparser
    DEFAULT_SEVERITY Info
    DESCRIPTION "Debug archive viewer: reading and parsing log files"
    EXPORT DEBUGARCHIVEVIEWER
)
ecm_qt_declare_logging_category(debugarchiveviewer_logging
    HEADER app_debug.h
    IDENTIFIER lcApp
    CATEGORY_NAME nextcloud.debugarchiveviewer.app
    DEFAULT_SEVERITY Info
    DESCRIPTION "Debug archive viewer: application startup"
    EXPORT DEBUGARCHIVEVIEWER
)
ecm_qt_declare_logging_category(debugarchiveviewer_logging
    HEADER scan_debug.h
    IDENTIFIER lcScan
    CATEGORY_NAME nextcloud.debugarchiveviewer.scan
    DEFAULT_SEVERITY Info
    DESCRIPTION "Debug archive viewer: listing and scanning the log files of a folder"
    EXPORT DEBUGARCHIVEVIEWER
)
ecm_qt_declare_logging_category(debugarchiveviewer_logging
    HEADER document_debug.h
    IDENTIFIER lcDocument
    CATEGORY_NAME nextcloud.debugarchiveviewer.document
    DEFAULT_SEVERITY Info
    DESCRIPTION "Debug archive viewer: loading a log file for display"
    EXPORT DEBUGARCHIVEVIEWER
)
ecm_qt_declare_logging_category(debugarchiveviewer_logging
    HEADER filter_debug.h
    IDENTIFIER lcFilter
    CATEGORY_NAME nextcloud.debugarchiveviewer.filter
    DEFAULT_SEVERITY Info
    DESCRIPTION "Debug archive viewer: filtering files and lines by severity and category"
    EXPORT DEBUGARCHIVEVIEWER
)
target_include_directories(debugarchiveviewer_logging PUBLIC ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries(debugarchiveviewer_logging PUBLIC Qt6::Core)

ecm_qt_install_logging_categories(
    EXPORT DEBUGARCHIVEVIEWER
    FILE desktopdebugarchiveviewer.categories
    DESTINATION ${KDE_INSTALL_LOGGINGCATEGORIESDIR}
)

add_executable(desktopdebugarchiveviewer main.cpp)

qt_add_qml_module(desktopdebugarchiveviewer
    URI com.nextcloud.debugarchiveviewer
    QML_FILES
        qml/Main.qml
        qml/FileListPage.qml
        qml/LogFileDelegate.qml
        qml/LogPage.qml
        qml/LogLineDelegate.qml
        qml/SeverityComboBox.qml
        qml/FilterComboBox.qml
        qml/SeverityLabel.qml
    SOURCES
        severity.h
        logparser.cpp logparser.h
        logfilelistmodel.cpp logfilelistmodel.h
        logfilefiltermodel.cpp logfilefiltermodel.h
        loglinetablemodel.cpp loglinetablemodel.h
        logdocument.cpp logdocument.h
)

target_include_directories(desktopdebugarchiveviewer PRIVATE ${CMAKE_CURRENT_BINARY_DIR})

target_link_libraries(desktopdebugarchiveviewer PRIVATE
    debugarchiveviewer_logging
    Qt6::Gui
    Qt6::Widgets
    Qt6::Quick
    Qt6::Concurrent
    KF6::Archive
    KF6::CoreAddons
    KF6::I18n
    KF6::I18nQml
    TBB::tbb
)

install(TARGETS desktopdebugarchiveviewer ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
install(PROGRAMS com.nextcloud.desktopdebugarchiveviewer.desktop DESTINATION ${KDE_INSTALL_APPDIR})
