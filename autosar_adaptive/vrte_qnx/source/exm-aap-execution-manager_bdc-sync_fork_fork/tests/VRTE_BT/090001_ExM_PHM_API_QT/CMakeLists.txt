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
)

# generating manifests for valgrind
manifests_generation_2_0(
    ARXMLBASEDIR ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}_val
    SWCL SWCL_ExM_QT
    OUTPUTDIR ${CMAKE_CURRENT_SOURCE_DIR}/valgrind
    TAG prettyplease
)

# #################################################################################
# #             QT specific configuration
# #################################################################################

# prepare QT specific configuration in directory structure
# exm configuration
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/exm/exm__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/exm/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/valgrind/bins/SWCL_ExM_QT/exm/exm__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}_val/daemons/exm/etc/ecu-cfg/${ARA_VERSION})

# ucms-ipc configuration
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/ucms-ipc/ucmsipc__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/exm/etc/ecu-cfg/${ARA_VERSION})

# dlt-daemon configuration
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_dltd__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/dlt/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/qt_am_machine/dltd/dltd__qt_am_machine_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/dlt/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/valgrind/bins/SWCL_ExM_QT/log/log_dltd__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}_val/daemons/dlt/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/valgrind/bins/qt_am_machine/dltd/dltd__qt_am_machine_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}_val/daemons/dlt/etc/ecu-cfg/${ARA_VERSION})

# phm configuration for Alive Supervision
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/phm/phm_rb_exmd__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/exm/etc/ecu-cfg/${ARA_VERSION})

# LOG configuration for every process of the QT
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_rb_exmd__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/exm/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_phmmock__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/PHMMock/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_b__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_B/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_c__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_C/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_d__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_D/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_e__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_E/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_stm_daemon_mock__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/stm_daemon_mock/etc/ecu-cfg/${ARA_VERSION})

# #################################################################################

# Create executable for application PHMMock
add_executable(PHMMock1 PHMMock.cpp)
target_link_libraries(PHMMock1 PRIVATE EXM::PSC EXM::REP EXM::TEST_SUPPORT EXM::UTILS ${core-types_LIBRARIES} ${log-framework-if_LIBRARIES})

target_include_directories(PHMMock1 PRIVATE ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_client/inc)
target_include_directories(PHMMock1 BEFORE PRIVATE ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc/)

install(TARGETS PHMMock1 DESTINATION ${QT_INSTALL_DIR}/apps/PHMMock/bin COMPONENT VRTE_BT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

# Create executable for application T_stm_daemon_mock
setup_qt_application_2_0(
    TARGET stm_daemon_mock_090001
    SUBFOLDER ${QT_INSTALL_DIR}/apps/stm_daemon_mock/bin
    SOURCES T_stm_daemon_mock.cpp
    LIBRARIES EXM::TEST_SUPPORT STM_MOCK_APP_SHARED ${log-framework-if_LIBRARIES}
    INCLUDES ${EM_APPL}/deliverables/src/ara_exec_state_client/inc ${EM_APPL}/deliverables/inc/${AR_VERSION}/ ${EM_APPL}/tests/VRTE_BT/common_models/stm_mock/include ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc/
)

# Create executable for application T_process_B
setup_qt_application_2_0(
    TARGET process_B_090001
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_B/bin
    SOURCES T_process_B.cpp
    LIBRARIES EXM::TEST_SUPPORT ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_C
setup_qt_application_2_0(
    TARGET process_C_090001
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_C/bin
    SOURCES T_process_C.cpp
    LIBRARIES EXM::TEST_SUPPORT ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_D
setup_qt_application_2_0(
    TARGET process_D_090001
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_D/bin
    SOURCES T_process_D.cpp
    LIBRARIES EXM::TEST_SUPPORT ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_E
setup_qt_application_2_0(
    TARGET process_E_090001
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_E/bin
    SOURCES T_process_E.cpp
    LIBRARIES EXM::TEST_SUPPORT ${log-framework-if_LIBRARIES}
)
