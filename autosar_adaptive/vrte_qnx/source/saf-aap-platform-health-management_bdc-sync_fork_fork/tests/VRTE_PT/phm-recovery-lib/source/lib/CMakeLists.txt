# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

find_package(ara-phm-recovery-notification CONFIG REQUIRED)

add_executable(phm_recovery_lib_test 
    phm_recovery_lib_test.cpp
    recovery_action_example.cpp)

target_include_directories(phm_recovery_lib_test 
    PRIVATE 
        ${PROJECT_SOURCE_DIR}/source/lib
        ${ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIRS})

target_link_libraries(phm_recovery_lib_test 
    PUBLIC 
        ${ARA_PHM_RECOVERY_NOTIFICATION_LIBRARIES})

install(TARGETS phm_recovery_lib_test DESTINATION .)
