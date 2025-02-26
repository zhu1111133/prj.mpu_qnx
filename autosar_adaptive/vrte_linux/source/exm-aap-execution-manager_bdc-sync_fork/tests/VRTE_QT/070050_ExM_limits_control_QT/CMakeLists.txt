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
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_a__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_A/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_b__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_B/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_c__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_C/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_d__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_D/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_e__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_E/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_f__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_F/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_process_g__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/process_G/etc/ecu-cfg/${ARA_VERSION})
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/bins/SWCL_ExM_QT/log/log_stm_daemon_mock__SWCL_ExM_QT_flatcfg.bin DESTINATION ${QT_INSTALL_DIR}/apps/stm_daemon_mock/etc/ecu-cfg/${ARA_VERSION})

# ####################################################################################

# Create executable for application T_process_A
setup_qt_application_2_0(
    TARGET process_A_070050
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_A/bin
    SOURCES T_process_A.cpp
    LIBRARIES ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_B
setup_qt_application_2_0(
    TARGET process_B_070050
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_B/bin
    SOURCES T_process_B.cpp
    LIBRARIES ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_C
setup_qt_application_2_0(
    TARGET process_C_070050
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_C/bin
    SOURCES T_process_C.cpp
    LIBRARIES ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_D
setup_qt_application_2_0(
    TARGET process_D_070050
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_D/bin
    SOURCES T_process_D.cpp
    LIBRARIES ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_E
setup_qt_application_2_0(
    TARGET process_E_070050
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_E/bin
    SOURCES T_process_E.cpp
    LIBRARIES ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_F
setup_qt_application_2_0(
    TARGET process_F_070050
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_F/bin
    SOURCES T_process_F.cpp
    LIBRARIES ${log-framework-if_LIBRARIES}
)

# Create executable for application T_process_G
setup_qt_application_2_0(
    TARGET process_G_070050
    SUBFOLDER ${QT_INSTALL_DIR}/apps/process_G/bin
    SOURCES T_process_G.cpp
    LIBRARIES ${log-framework-if_LIBRARIES}
)

# Installing the target for application T_stm_daemon_mock
setup_qt_application_2_0(
    TARGET stm_daemon_mock_070050
    SUBFOLDER ${QT_INSTALL_DIR}/apps/stm_daemon_mock/bin
    SOURCES T_stm_daemon_mock.cpp
    LIBRARIES STM_MOCK_APP_SHARED ${log-framework-if_LIBRARIES}
    INCLUDES ${CMAKE_CURRENT_SOURCE_DIR}/../common_models/apis/include/
)
