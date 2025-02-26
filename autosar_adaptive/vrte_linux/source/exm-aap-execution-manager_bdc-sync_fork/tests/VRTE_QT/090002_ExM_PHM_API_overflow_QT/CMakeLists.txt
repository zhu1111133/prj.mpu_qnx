# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2022 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

# initializing QT
init_qt_2_0()

# defining output directory for installed files
set(QT_INSTALL_DIR tests/VRTE_QT/${THIS_TEST_NAME})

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

# dlt-daemon configuration
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_dltd__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/dlt/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/qt_am_machine/dltd/dltd__qt_am_machine_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/dlt/etc/ecu-cfg/${ARA_VERSION})

# LOG configuration for every process of the QT
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_rb_exmd__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/daemons/exm/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_phmmock__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/PHMMock/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_b__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_B/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_c__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_C/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_d__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_D/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_stm_daemon_mock__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/stm_daemon_mock/etc/ecu-cfg/${ARA_VERSION})

# #################################################################################

# Create executable for application PHMMock2
add_executable(PHMMock2 PHMMock.cpp)
target_link_libraries(PHMMock2 PRIVATE EXM::PSC EXM::REP EXM::UTILS ${core-types_LIBRARIES} ${log-framework-if_LIBRARIES})

target_include_directories(PHMMock2 PRIVATE ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_client/inc)

install(TARGETS PHMMock2 DESTINATION ${QT_INSTALL_DIR}/apps/PHMMock/bin COMPONENT VRTE_QT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

# Create executable for application T_stm_daemon_mock
setup_qt_application_2_0(
    TARGET stm_daemon_mock_090002
    SUBFOLDER ${QT_INSTALL_DIR}/apps/stm_daemon_mock/bin
    SOURCES T_stm_daemon_mock.cpp
    LIBRARIES STM_MOCK_APP_SHARED ${log-framework-if_LIBRARIES}
    INCLUDES ${CMAKE_CURRENT_SOURCE_DIR}/../common_models/apis/include/
)

# Create executable for application T_process_B
setup_qt_application_2_0(
    TARGET process_B_090002
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_B/bin
    SOURCES T_process_B.cpp
    LIBRARIES ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_C
setup_qt_application_2_0(
    TARGET process_C_090002
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_C/bin
    SOURCES T_process_C.cpp
    LIBRARIES ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_D
setup_qt_application_2_0(
    TARGET process_D_090002
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_D/bin
    SOURCES T_process_D.cpp
    LIBRARIES ${log-framework-if_LIBRARIES}
)
