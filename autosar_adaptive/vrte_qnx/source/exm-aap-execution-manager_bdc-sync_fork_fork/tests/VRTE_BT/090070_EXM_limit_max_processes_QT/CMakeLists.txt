# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2022 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================
execute_process(COMMAND bash "-c" "${CMAKE_CURRENT_SOURCE_DIR}/generate_config.sh ${CMAKE_CURRENT_SOURCE_DIR} ${ARA_VERSION}" COMMAND_ECHO STDOUT)

# initializing QT
init_qt_2_0()

# defining output directory for installed files
set(QT_INSTALL_DIR tests/VRTE_BT/${THIS_TEST_NAME})

# generating manifests
# for now the only thing that needs to be changed from QT to QT is the AXMLS list
manifests_generation_2_0(
    ARXMLBASEDIR ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}
    SWCL SWCL_ExM_QT
)

# #################################################################################
# #             QT specific configuration
# #################################################################################

# prepare QT specific configuration in directory structure
# exm configuration
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/exm/exm__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/exm/etc/ecu-cfg/${ARA_VERSION})

# phm configuration for Alive Supervision
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/phm/phm_rb_exmd__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/exm/etc/ecu-cfg/${ARA_VERSION})

# ucms-ipc configuration
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/ucms-ipc/ucmsipc__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/exm/etc/ecu-cfg/${ARA_VERSION})

# dlt-daemon configuration
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_dltd__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/dlt/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/qt_am_machine/dltd/dltd__qt_am_machine_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/dlt/etc/ecu-cfg/${ARA_VERSION})

# LOG configuration for every process of the QT
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_rb_exmd__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/exm/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_stm_daemon_mock__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/stm_daemon_mock/etc/ecu-cfg/${ARA_VERSION})

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/check.log")
    set(CHECKLOG ${CMAKE_CURRENT_SOURCE_DIR}/check.log)
    message(STATUS "CHECKLOG " ${CHECKLOG})
    install(FILES ${CHECKLOG} DESTINATION ${QT_INSTALL_DIR})
endif()

# ####################################################################################

# Create executable for application T_process_A
foreach(i RANGE 1 198)
    if(i LESS 10)
        install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_00${i}__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_00${i}/etc/ecu-cfg/${ARA_VERSION})
        setup_qt_application_2_0(
            TARGET process_00${i}_090070
            SUBFOLDER ${QT_INSTALL_DIR}/apps/process_00${i}/bin
            SOURCES T_process_A.cpp
            LIBRARIES ${log-framework-if_LIBRARIES}
        )
        message(STATUS "SETUP " 00${i})
    elseif((i GREATER 9) AND(i LESS 100))
        install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_0${i}__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_0${i}/etc/ecu-cfg/${ARA_VERSION})
        setup_qt_application_2_0(
            TARGET process_0${i}_090070
            SUBFOLDER ${QT_INSTALL_DIR}/apps/process_0${i}/bin
            SOURCES T_process_A.cpp
            LIBRARIES ${log-framework-if_LIBRARIES}
        )
        message(STATUS "SETUP " 0${i})
    elseif((i GREATER 99) AND(i LESS 199))
        install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_${i}__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_${i}/etc/ecu-cfg/${ARA_VERSION})
        setup_qt_application_2_0(
            TARGET process_${i}_090070
            SUBFOLDER ${QT_INSTALL_DIR}/apps/process_${i}/bin
            SOURCES T_process_A.cpp
            LIBRARIES ${log-framework-if_LIBRARIES}
        )
        message(STATUS "SETUP " ${i})
    endif()
endforeach()

# Installing the target for application T_stm_daemon_mock
setup_qt_application_2_0(
    TARGET stm_daemon_mock_090070
    SUBFOLDER ${QT_INSTALL_DIR}/apps/stm_daemon_mock/bin
    SOURCES T_stm_daemon_mock.cpp
    LIBRARIES STM_MOCK_APP_SHARED ${log-framework-if_LIBRARIES}
    INCLUDES ${EM_APPL}/tests/VRTE_BT/common_models/stm_mock/include ${EM_APPL}/deliverables/src/ara_exec_state_client/inc
)
