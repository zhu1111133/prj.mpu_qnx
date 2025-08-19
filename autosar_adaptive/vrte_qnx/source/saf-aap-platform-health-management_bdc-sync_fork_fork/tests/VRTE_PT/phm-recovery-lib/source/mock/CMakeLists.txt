# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

find_package(ara-phm-recovery-notification CONFIG REQUIRED)
find_package(GTest REQUIRED)

add_executable(recovery_action_example_ut 
    recovery_action_example_ut.cpp
    ${PROJECT_SOURCE_DIR}/source/lib/recovery_action_example.cpp)

target_include_directories(recovery_action_example_ut 
    PRIVATE 
        ${PROJECT_SOURCE_DIR}/source/lib
        ${GTEST_INCLUDE_DIRS} 
        ${ARA_PHM_RECOVERY_NOTIFICATION_MOCK_INCLUDE_DIRS})

target_link_libraries(recovery_action_example_ut 
    PRIVATE
        ${ARA_PHM_RECOVERY_NOTIFICATION_MOCK_LIBRARIES}
    PUBLIC 
        GTest::gtest_main 
        GTest::gmock_main)

install(TARGETS recovery_action_example_ut DESTINATION .)
