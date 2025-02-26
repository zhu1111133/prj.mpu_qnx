# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

# initializing QT
init_qt_2_0()

# defining output directory for installed files
set(QT_INSTALL_DIR tests/VRTE_BT/${THIS_TEST_NAME})

# generating manifests
# for now the only thing that needs to be changed from QT to QT is the AXMLS list
manifests_generation_2_0(
    ARXMLBASEDIR ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}
    SWCL SWCL_ExM_QT
    IGNOREWARNS SWS_EM_EXT_216704 # the purpose of this QT is verifying different priority values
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
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_a__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_A/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_b__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_B/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_c__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_C/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_d__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_D/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_e__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_E/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_f__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_F/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_g__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_G/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_h__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_H/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_stm_daemon_mock__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/stm_daemon_mock/etc/ecu-cfg/${ARA_VERSION})

if(${TARGET} STREQUAL "QNX")
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/check_qnx/check.log")
        set(CHECKLOG ${CMAKE_CURRENT_SOURCE_DIR}/check_qnx/check.log)
        message(STATUS "CHECKLOG " ${CHECKLOG})
        install(FILES ${CHECKLOG} DESTINATION ${QT_INSTALL_DIR})
    endif()
else()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/check_linux/check.log")
        set(CHECKLOG ${CMAKE_CURRENT_SOURCE_DIR}/check_linux/check.log)
        message(STATUS "CHECKLOG " ${CHECKLOG})
        install(FILES ${CHECKLOG} DESTINATION ${QT_INSTALL_DIR})
    endif()
endif()

# ####################################################################################

# Create executable for application T_process_A
setup_qt_application_2_0(
    TARGET process_A_070081
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_A/bin
    SOURCES T_process_A.cpp T_common.cpp
    LIBRARIES EXM::TEST_SUPPORT ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_B
setup_qt_application_2_0(
    TARGET process_B_070081
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_B/bin
    SOURCES T_process_B.cpp T_common.cpp
    LIBRARIES EXM::TEST_SUPPORT ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_C
setup_qt_application_2_0(
    TARGET process_C_070081
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_C/bin
    SOURCES T_process_C.cpp T_common.cpp
    LIBRARIES EXM::TEST_SUPPORT ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_D
setup_qt_application_2_0(
    TARGET process_D_070081
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_D/bin
    SOURCES T_process_D.cpp T_common.cpp
    LIBRARIES EXM::TEST_SUPPORT ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_E
setup_qt_application_2_0(
    TARGET process_E_070081
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_E/bin
    SOURCES T_process_E.cpp T_common.cpp
    LIBRARIES EXM::TEST_SUPPORT ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_F
setup_qt_application_2_0(
    TARGET process_F_070081
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_F/bin
    SOURCES T_process_F.cpp T_common.cpp
    LIBRARIES EXM::TEST_SUPPORT ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_G
setup_qt_application_2_0(
    TARGET process_G_070081
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_G/bin
    SOURCES T_process_G.cpp T_common.cpp
    LIBRARIES EXM::TEST_SUPPORT ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_H
setup_qt_application_2_0(
    TARGET process_H_070081
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_H/bin
    SOURCES T_process_H.cpp T_common.cpp
    LIBRARIES EXM::TEST_SUPPORT ${log-framework-if_LIBRARIES}
)

# Installing the target for application T_stm_daemon_mock
setup_qt_application_2_0(
    TARGET stm_daemon_mock_070081
    SUBFOLDER ${QT_INSTALL_DIR}/apps/stm_daemon_mock/bin
    SOURCES T_stm_daemon_mock.cpp T_common.cpp
    LIBRARIES EXM::TEST_SUPPORT STM_MOCK_APP_SHARED ${log-framework-if_LIBRARIES}
    INCLUDES ${EM_APPL}/deliverables/src/ara_exec_state_client/inc ${EM_APPL}/deliverables/inc/${AR_VERSION}/ ${EM_APPL}/tests/VRTE_BT/common_models/stm_mock/include
)
