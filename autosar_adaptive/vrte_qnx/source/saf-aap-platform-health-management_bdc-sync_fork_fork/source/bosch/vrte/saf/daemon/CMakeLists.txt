# =================================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------------
# copyright (c) 2023-2024, by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================

# ####################
# Build daemon library
# ####################

add_library(daemon OBJECT
    VersionInfo_RbPhmd.cpp
    PhmDaemonCmdLineParser.cpp
    PhmDaemon.cpp
    SwClusterHandler.cpp
)

target_link_libraries(daemon 
    PUBLIC
        factory
        rb-watchdog-if
)

target_include_directories(daemon 
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/source
)

# ###############################
# Build the PHM daemon executable
# ###############################

add_executable(rb-phmd 
    rb-phmd.cpp
)

# Caution! Heap verification should not be enabled in develop and main.
if(BUILD_PACKAGE_TEST_BT AND TEST_BT_HEAP_VERIFICATION)
    target_link_libraries(rb-phmd
        common
        daemon
        factory
        heap
        ifexm
        ifappl
        ipc
        logging
        recoverynotify
        recovery_action_api
        recovery-notification-lib
        supervision
        timers
        vrte::exm-executionclient-lib
        vrte::exm-processstate-client-lib
        vrte::core-types
        rb-watchdog-if
    )
else()
    target_link_libraries(rb-phmd
        common
        daemon
        factory
        ifexm
        ifappl
        ipc
        logging
        recoverynotify
        recovery_action_api
        recovery-notification-lib
        supervision
        timers
        vrte::exm-executionclient-lib
        vrte::exm-processstate-client-lib
        vrte::core-types
        rb-watchdog-if
    )
endif()

install(
    TARGETS rb-phmd
    DESTINATION saf-aap-platform-health-management/bin
    COMPONENT package_daemon
)

add_dependencies(package_daemon rb-phmd)
