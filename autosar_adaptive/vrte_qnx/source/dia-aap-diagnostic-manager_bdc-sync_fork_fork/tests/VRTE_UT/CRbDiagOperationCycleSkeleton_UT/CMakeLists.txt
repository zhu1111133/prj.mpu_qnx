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
get_target_property (routinesFsmPath dia_coreplugin_routines_FSMFiles INCLUDE_DIRECTORIES)

add_vrte_ut(CRbDiagOperationCycleSkeleton_UT
    SOURCES_CPP
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_eventmanagement/src/dia/vrteplugin/rbdiag/eventmanagement/CRbDiagOperationCycleSkeleton.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/CRbDiagOperationCycleSkeleton_UT/CRbDiagOperationCycleSkeleton_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_ObjectWithUIDMock.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_HashCalculatorMock.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_Logger.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_setContextForNamespaces.cpp"
    INCLUDE_DIRS
    "${ucoreFsmPath}"
    "${demBaseFsmPath}"
    "${routinesFsmPath}"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/CRbDiagOperationCycleSkeleton_UT"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/CRbDiagOperationCycleSkeleton_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_eventmanagement/src"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)

# add deps to FSMFiles --> will generate header and source files
add_dependencies (CRbDiagOperationCycleSkeleton_UT dia_ukernel_FSMFiles)
add_dependencies (CRbDiagOperationCycleSkeleton_UT dia_coreplugin_dem_base_FSMFiles)
add_dependencies (CRbDiagOperationCycleSkeleton_UT dia_coreplugin_routines_FSMFiles)