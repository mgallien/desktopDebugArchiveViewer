# SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
# SPDX-License-Identifier: GPL-2.0-or-later
include(ECMAddTests)

set(SRC ${CMAKE_SOURCE_DIR}/src)

ecm_add_test(tst_logparser.cpp ${SRC}/severity.h ${SRC}/logparser.cpp
    TEST_NAME tst_logparser
    LINK_LIBRARIES Qt6::Test Qt6::Qml KF6::Archive
)

target_include_directories(tst_logparser PRIVATE ${SRC})
