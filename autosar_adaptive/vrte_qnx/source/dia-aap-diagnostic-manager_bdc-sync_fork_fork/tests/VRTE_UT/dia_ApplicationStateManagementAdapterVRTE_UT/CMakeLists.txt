# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

get_target_property (ucoreFsmPath dia_ukernel_FSMFiles INCLUDE_DIRECTORIES)

add_vrte_ut(dia_ApplicationStateManagementAdapterVRTE_UT
    SOURCES_CPP
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm/dia_vrte_application_state_management_adapter/dia_ApplicationStateManagementAdapterVRTE.cpp"
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_doip/dia_DoIPFeatureToggle.h"
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_ApplicationStateManagementAdapterVRTE_UT/dia_ApplicationStateManagementAdapterVRTE_UT.cpp"
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_setContextForNamespaces.cpp"
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_ObjectWithUIDMock.cpp"
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_HashCalculatorMock.cpp"
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_Logger.cpp"
         "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_coreplugin_doip/doipserver/DoIP_Protocol.cpp"
    INCLUDE_DIRS
        "${ucoreFsmPath}"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mock_externals"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_coreplugin_doip"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_coreplugin_doip/doipserver"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm/dia_vrte_application_state_management_adapter"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_ApplicationStateManagementAdapterVRTE_UT"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_ApplicationStateManagementAdapterVRTE_UT/mocks"
)

# add deps to FSMFiles --> will generate header and source files
add_dependencies (dia_ApplicationStateManagementAdapterVRTE_UT dia_ukernel_FSMFiles)

target_compile_definitions(dia_ApplicationStateManagementAdapterVRTE_UT PRIVATE
 -DDIA_UCORE_ANY_TYPE_H_INCLUDED
 -DDEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1
)
