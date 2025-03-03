# \copyright (c) 2019 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#

add_vrte_ut(dia_dyn_vrteplugin_rbdiag_eventmanagement_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_dyn_vrteplugin_rbdiag_eventmanagement_UT/dia_dyn_vrteplugin_rbdiag_eventmanagement_UT.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_eventmanagement/dia_dyn_vrteplugin_rbdiag_eventmanagement.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_PluginMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_ObjectWithUIDMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_PluginManager.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_dyn_vrteplugin_rbdiag_eventmanagement_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_eventmanagement"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_ukernel"
)
