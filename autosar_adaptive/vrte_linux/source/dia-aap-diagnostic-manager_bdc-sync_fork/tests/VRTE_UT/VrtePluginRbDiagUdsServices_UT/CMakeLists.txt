# \copyright (c) 2019 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#

add_vrte_ut(VrtePluginRbDiagUdsServices_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_udsservices/src/dia/vrteplugin/rbdiag/udsservices/VrtePluginRbDiagUdsServices.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/VrtePluginRbDiagUdsServices_UT/VrtePluginRbDiagUdsServices_UT.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/VrtePluginRbDiagUdsServices_UT/mocks/ServiceCreatorMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_ConfigurationManagerMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_ObjectWithUIDMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_PluginMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_ContextManagerMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/VrtePluginRbDiagUdsServices_UT"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/VrtePluginRbDiagUdsServices_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/flatcfg"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_ukernel"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_udsservices/src"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)
