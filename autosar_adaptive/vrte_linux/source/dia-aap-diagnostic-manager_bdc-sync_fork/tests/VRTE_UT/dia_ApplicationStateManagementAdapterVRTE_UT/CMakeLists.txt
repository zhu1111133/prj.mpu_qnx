# \copyright (c) 2021 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#

add_vrte_ut(dia_ApplicationStateManagementAdapterVRTE_UT
    SOURCES_CPP
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_ApplicationStateManagementAdapterVRTE_UT/mocks/dia_ObjectWithUID.cpp"
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_ApplicationStateManagementAdapterVRTE_UT/mocks/dia_HashCalculator.cpp"
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm/dia_vrte_application_state_management_adapter/dia_ApplicationStateManagementAdapterVRTE.cpp"
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_ApplicationStateManagementAdapterVRTE_UT/dia_ApplicationStateManagementAdapterVRTE_UT.cpp"
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm/dia_vrte_application_state_management_adapter"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_ApplicationStateManagementAdapterVRTE_UT"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_ApplicationStateManagementAdapterVRTE_UT/mocks"
)

target_compile_definitions(dia_ApplicationStateManagementAdapterVRTE_UT PRIVATE
 -DDIA_UCORE_ANY_TYPE_H_INCLUDED
 -DDEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1
)
