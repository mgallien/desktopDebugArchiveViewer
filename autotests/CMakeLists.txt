# SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
# SPDX-License-Identifier: GPL-2.0-or-later
include(ECMAddTests)

set(SRC ${CMAKE_SOURCE_DIR}/src)

ecm_add_test(tst_logparser.cpp ${SRC}/severity.h ${SRC}/logparser.cpp
    TEST_NAME tst_logparser
    LINK_LIBRARIES Qt6::Test Qt6::Qml KF6::Archive debugarchiveviewer_logging TBB::tbb
)

ecm_add_test(tst_logfilelistmodel.cpp ${SRC}/severity.h ${SRC}/logparser.cpp ${SRC}/logfilelistmodel.cpp
    TEST_NAME tst_logfilelistmodel
    LINK_LIBRARIES Qt6::Test Qt6::Qml Qt6::Concurrent KF6::Archive KF6::I18n debugarchiveviewer_logging TBB::tbb
)

ecm_add_test(tst_logfilefiltermodel.cpp ${SRC}/severity.h ${SRC}/logparser.cpp ${SRC}/logfilelistmodel.cpp ${SRC}/logfilefiltermodel.cpp
    TEST_NAME tst_logfilefiltermodel
    LINK_LIBRARIES Qt6::Test Qt6::Qml Qt6::Concurrent KF6::Archive KF6::I18n debugarchiveviewer_logging TBB::tbb
)

ecm_add_test(tst_logdocument.cpp ${SRC}/severity.h ${SRC}/logparser.cpp ${SRC}/loglinetablemodel.cpp ${SRC}/logdocument.cpp
    TEST_NAME tst_logdocument
    LINK_LIBRARIES Qt6::Test Qt6::Qml Qt6::Concurrent KF6::Archive debugarchiveviewer_logging TBB::tbb
)

ecm_add_test(bench_logparser.cpp ${SRC}/severity.h ${SRC}/logparser.cpp
    TEST_NAME bench_logparser
    LINK_LIBRARIES Qt6::Test Qt6::Qml KF6::Archive debugarchiveviewer_logging TBB::tbb
)

foreach(test bench_logparser tst_logparser tst_logfilelistmodel tst_logfilefiltermodel tst_logdocument)
    target_include_directories(${test} PRIVATE ${SRC})
endforeach()
