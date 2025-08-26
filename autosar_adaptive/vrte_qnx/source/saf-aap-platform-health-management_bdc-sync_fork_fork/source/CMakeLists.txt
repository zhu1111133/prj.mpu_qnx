#==================================================================================
# C O P Y R I G H T
#----------------------------------------------------------------------------------
# Copyright (c) 2023-2024, by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==================================================================================

# Build Software Components
add_subdirectory(bosch/vrte/saf/logging)
add_subdirectory(bosch/vrte/saf/timers)

if(   BUILD_PACKAGE_DAEMON 
   OR BUILD_PACKAGE_LIB
   OR BUILD_PACKAGE_TEST_BT
   OR BUILD_PACKAGE_TEST_CT)
    add_subdirectory(ara/phm/phmlib)
    add_subdirectory(bosch/vrte/saf/ipc)
    add_subdirectory(bosch/vrte/saf/ifappl)
endif()

if(   BUILD_PACKAGE_DAEMON 
   OR BUILD_PACKAGE_RECOVERY_LIB
   OR BUILD_PACKAGE_TEST_CT)
    add_subdirectory(ara/phm/recoverynotification)
    add_subdirectory(bosch/vrte/saf/recovery)
endif()

if(   BUILD_PACKAGE_DAEMON
   OR BUILD_PACKAGE_TEST_CT
   OR BUILD_PACKAGE_TEST_BT)
    add_subdirectory(bosch/vrte/saf/common)
    add_subdirectory(bosch/vrte/saf/daemon)
    add_subdirectory(bosch/vrte/saf/factory)
    add_subdirectory(bosch/vrte/saf/supervision)
    add_subdirectory(bosch/vrte/saf/watchdog)
    add_subdirectory(bosch/vrte/saf/ifexm)
endif()

if(BUILD_PACKAGE_TEST_BT)
    add_subdirectory(bosch/vrte/saf/heap)
endif()

###### Creating library: rb-phm-recovery-notification ######
if(   BUILD_PACKAGE_RECOVERY_LIB
   OR BUILD_PACKAGE_TEST_CT)

    add_library(rb-phm-recovery-notification SHARED
        VersionInfo_LibrbPhmRecoveryNotification.cpp
    )

    target_include_directories(rb-phm-recovery-notification
        PUBLIC
            ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
    )

    target_link_libraries(rb-phm-recovery-notification 
        PUBLIC
            vrte::core-types
            vrte::exm-stateclient-lib
            vrte::log-framework-if
        PRIVATE
            vrte::com-communication-manager
            logging
            recovery-notification-lib
            recovery_action_api
            timers
    )

    add_dependencies(package_recovery_lib rb-phm-recovery-notification)
endif()

###### Creating library: rb-phm ######
if(   BUILD_PACKAGE_LIB
   OR BUILD_PACKAGE_TEST_BT
   OR BUILD_PACKAGE_TEST_CT)

    add_library(rb-phm SHARED 
        VersionInfo_LibrbPhm.cpp
    )

    target_include_directories(rb-phm
        PUBLIC
            ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
    )

    target_link_libraries(rb-phm
        PUBLIC
            vrte::core-types
            vrte::flatcfg-lib
            vrte::log-framework-if
        PRIVATE
            phm-lib
            ipc
            logging
            timers
            vrte::pipc_sa
    )

    add_dependencies(package_lib rb-phm)
endif()
