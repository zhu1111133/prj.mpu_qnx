#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

include(test_generation)
include(phmcore_generation)

phm_sct(NAME Daemon_SCT
    SRC_FILES 
        Daemon_SCT.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/daemon/rb-phmd.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/timers/CycleTimer.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/timers/TimeConversion.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/timers/Timers_OsClock.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/watchdog/WatchdogImpl.cpp
    INCLUDES
        ${log-framework-if_MOCK_INCLUDE_DIRS}
        ${phm_model_gen_dir}/phm_model
        ${phm_model_gen_dir}/phmcore_model
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log/ara/log
    LINKS
        vrte::exm-executionclient-lib
        vrte::log-framework-if
        daemon
        factory
        ifexm
        ifappl
        ipc
        recovery_action_api
        supervision
        exm-database-client-mock-lib-sct
        exm-state-client-mock-lib-sct
	)

# Logging to Console is enabled.
target_compile_definitions(Daemon_SCT PRIVATE -DUNITTEST_MAIN_TO_FUNCTION)

foreach(num RANGE 19)
    set(software_cluster_name ct_daemon_${num})

    test_generation(
        ALIVE DEADLINE LOGICAL RECOVERY
        CONFIG_NAME ${software_cluster_name}
        SUPERVISED_ENTITIES 2
        CHECKPOINTS 5
        PROCESSES 10
        ALIVE_MIN 1
        ALIVE_MAX 4
        ALIVE_REF_CYCLE 100
        ALIVE_FAILED_CYCLE_TOLERANCE 5
        DEADLINE_MIN 1
        DEADLINE_MAX 10
        SKIP_PROC_FILES TRUE
        SKIP_CORE_FILES TRUE
    )

    install(
        FILES ${PROJECT_BINARY_DIR}/tests/VRTE_SCT/daemon/${software_cluster_name}/binary/phm__${software_cluster_name}_flatcfg.bin
        DESTINATION tests/phm/component/etc/ecu-cfg/daemon/multiple_software_cluster
        COMPONENT package_test_ct
    )

    if (${num} EQUAL "0")
        install(
            FILES ${PROJECT_BINARY_DIR}/tests/VRTE_SCT/daemon/${software_cluster_name}/binary/phm__${software_cluster_name}_flatcfg.bin
            DESTINATION tests/phm/component/etc/ecu-cfg/daemon/single_software_cluster
        )
        install(
            FILES ${PROJECT_BINARY_DIR}/tests/VRTE_SCT/daemon/${software_cluster_name}/binary/phm__${software_cluster_name}_flatcfg.bin
            DESTINATION tests/phm/component/etc/ecu-cfg/daemon/single_watchdog    
        )
        install(
            FILES ${PROJECT_BINARY_DIR}/tests/VRTE_SCT/daemon/${software_cluster_name}/binary/phm__${software_cluster_name}_flatcfg.bin
            DESTINATION tests/phm/component/etc/ecu-cfg/daemon/multiple_watchdogs    
        )
    endif()
endforeach()

phmcore_generation(
    CONFIG_NAME single_watchdog
    CYCLE_TIMES 10
    WDG_MAX 2000
    WDG_FILE /dev/watchdog
    SUPERVISION_BUFFER_SIZE 150
    CUSTOM_INSTALL_DIR tests/phm/component/etc/ecu-cfg/daemon/single_watchdog
)

if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    phmcore_generation(
        CONFIG_NAME multiple_watchdogs
        CYCLE_TIMES 10
        WDG_MAX 1000 2000 3000 4000 5000 6000 7000 8000 9000 30000
        WDG_FILE /dev/watchdog
        SUPERVISION_BUFFER_SIZE 150
        CUSTOM_INSTALL_DIR tests/phm/component/etc/ecu-cfg/daemon/multiple_watchdogs
    )
else()
    phmcore_generation(
        CONFIG_NAME multiple_watchdogs
        CYCLE_TIMES 10
        WDG_MAX 100 200 300 400 500 600 700 800 900 30000
        WDG_FILE /dev/watchdog
        SUPERVISION_BUFFER_SIZE 150
        CUSTOM_INSTALL_DIR tests/phm/component/etc/ecu-cfg/daemon/multiple_watchdogs
    )
endif()

phmcore_generation(
    CONFIG_NAME config1
    CYCLE_TIMES 10
    WDG_MAX 2000
    WDG_FILE /dev/watchdog
    SUPERVISION_BUFFER_SIZE 150
    CUSTOM_INSTALL_DIR tests/phm/component/etc/ecu-cfg/daemon/multiple_core_configs
)

phmcore_generation(
    CONFIG_NAME config2
    CYCLE_TIMES 20
    WDG_MAX 2000
    WDG_FILE /dev/watchdog
    SUPERVISION_BUFFER_SIZE 150
    CUSTOM_INSTALL_DIR tests/phm/component/etc/ecu-cfg/daemon/multiple_core_configs
)
