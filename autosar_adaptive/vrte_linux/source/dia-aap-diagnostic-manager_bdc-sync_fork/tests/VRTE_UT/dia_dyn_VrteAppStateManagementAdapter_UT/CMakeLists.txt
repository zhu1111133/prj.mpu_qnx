# \copyright (c) 2023 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#

add_vrte_ut(dia_dyn_VrteAppStateManagementAdapter_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_dyn_VrteAppStateManagementAdapter_UT/dia_dyn_VrteAppStateManagementAdapter_UT.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm/dia_vrte_application_state_management_adapter/dia_dyn_VrteAppStateManagementAdapter.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_AdapterMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_ObjectWithUIDMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_dyn_VrteAppStateManagementAdapter_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm/dia_vrte_application_state_management_adapter"
)
