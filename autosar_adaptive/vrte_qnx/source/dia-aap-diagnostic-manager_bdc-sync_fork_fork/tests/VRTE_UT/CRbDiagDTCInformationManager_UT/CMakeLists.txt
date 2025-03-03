# \copyright (c) 2022 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
get_target_property (ucoreFsmPath dia_ukernel_FSMFiles INCLUDE_DIRECTORIES)
get_target_property (demBaseFsmPath dia_coreplugin_dem_base_FSMFiles INCLUDE_DIRECTORIES)
get_target_property (engineFsmPath dia_coreplugin_engine_FSMFiles INCLUDE_DIRECTORIES)
get_target_property (routinesFsmPath dia_coreplugin_routines_FSMFiles INCLUDE_DIRECTORIES)

add_vrte_ut(CRbDiagDTCInformationManager_UT
    SOURCES_CPP
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_eventmanagement/src/dia/vrteplugin/rbdiag/eventmanagement/CRbDiagDTCInformationManager.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/CRbDiagDTCInformationManager_UT/CRbDiagDTCInformationManager_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LockMock.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_ObjectWithUIDMock.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_HashCalculatorMock.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_Logger.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_setContextForNamespaces.cpp"
    INCLUDE_DIRS
    "${ucoreFsmPath}"
    "${demBaseFsmPath}"
    "${engineFsmPath}"
    "${routinesFsmPath}"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/CRbDiagDTCInformationManager_UT"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/CRbDiagDTCInformationManager_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_eventmanagement/src"
)

# add deps to FSMFiles --> will generate header and source files
add_dependencies (CRbDiagDTCInformationManager_UT dia_ukernel_FSMFiles)
add_dependencies (CRbDiagDTCInformationManager_UT dia_coreplugin_dem_base_FSMFiles)
add_dependencies (CRbDiagDTCInformationManager_UT dia_coreplugin_engine_FSMFiles)
add_dependencies (CRbDiagDTCInformationManager_UT dia_coreplugin_routines_FSMFiles)