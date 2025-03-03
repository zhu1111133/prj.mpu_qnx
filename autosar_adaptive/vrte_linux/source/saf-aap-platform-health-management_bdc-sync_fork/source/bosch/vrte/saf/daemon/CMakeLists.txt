# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =============================================================================

# ####################
# Build daemon library
# ####################

add_library(daemon OBJECT
    VersionInfo_RbPhmd.cpp
    PhmDaemonCmdLineParser.cpp
    PhmDaemon.cpp
    SwClusterHandler.cpp
    PhmSignalHandler.cpp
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

if(BUILD_PACKAGE_TEST_BT)
    # Deamon without the default process activation that automatically
    # sets all processes to kRunning
    add_library(daemon-exm OBJECT
        VersionInfo_RbPhmd.cpp
        PhmDaemonCmdLineParser.cpp
        PhmDaemon.cpp
        SwClusterHandler.cpp
        PhmSignalHandler.cpp
    )

    target_link_libraries(daemon-exm
        PUBLIC
            factory
            rb-watchdog-if
    )

    target_include_directories(daemon-exm
        PUBLIC
            ${PROJECT_SOURCE_DIR}/include
            ${PROJECT_SOURCE_DIR}/source
    )

    target_compile_definitions(daemon-exm
        PRIVATE MODE_DEPENDENCY_ON
    )
endif()
# ###############################
# Build the PHM daemon executable
# ###############################

add_executable(rb-phmd 
    rb-phmd.cpp
)

target_link_libraries(rb-phmd
    daemon
    factory
    ifexm
    ifappl_common
    ifappl_daemon
    ipc
    logging
    recoverynotify
    recovery_action_api
    recovery-notification-lib
    supervision
    timers
    vrte::exm-executionclient-lib
    vrte::core-types
    rb-watchdog-if
    exm-database-client-stub
    exm-state-client-stub
)

install(
    TARGETS rb-phmd
    DESTINATION saf-aap-platform-health-management/bin
    COMPONENT package_daemon
)

add_dependencies(package_daemon rb-phmd)

if(BUILD_PACKAGE_TEST_BT)
    add_executable(rb-phmd-exm
        rb-phmd.cpp
    )

    target_link_libraries(rb-phmd-exm
        daemon-exm
        factory
        ifexm
        ifappl_common
        ifappl_daemon
        ipc
        logging
        recoverynotify
        recovery_action_api
        recovery-notification-lib
        supervision
        timers
        vrte::exm-executionclient-lib
        vrte::core-types
        rb-watchdog-if
        exm-mock-lib
    )

    install(
        TARGETS rb-phmd-exm
        DESTINATION saf-aap-platform-health-management/bin
        COMPONENT package_daemon
    )

    add_dependencies(package_daemon rb-phmd-exm)
endif()