# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

find_package(ara-phm CONFIG REQUIRED)
find_package(GTest REQUIRED)

add_executable(phm_lib_mock_test 
    supervised_entity_example_ut.cpp
    ${PROJECT_SOURCE_DIR}/source/lib/supervised_entity_example.cpp)

target_include_directories(phm_lib_mock_test 
    PRIVATE
    ${PROJECT_SOURCE_DIR}/source/lib/
        ${GTEST_INCLUDE_DIRS} 
        ${ARA_PHM_MOCK_INCLUDE_DIRS})

target_link_libraries(phm_lib_mock_test
    PRIVATE
        ${ARA_PHM_MOCK_LIBRARIES} 
    PUBLIC 
        GTest::gtest_main 
        GTest::gmock_main)

install(TARGETS phm_lib_mock_test DESTINATION .)
