#!/usr/bin/env python3
# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# Copyright (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy,
# use or distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ================================================================================

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_CT ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(${NAME}
    ${NAME}.cpp
)

target_include_directories(${NAME}
    PRIVATE
        ${GTEST_INCLUDE_DIRS}
)

target_link_libraries(${NAME}
    PRIVATE
        ara::core
        GTest::Main
)

core_ct(${NAME})

add_test(${NAME} ${NAME} "--gtest_output=xml:${CT_RESULT_DIR}/${NAME}.xml")
