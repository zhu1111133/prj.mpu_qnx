# @copyright 2019-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

get_target_property (ucoreFsmPath dia_ukernel_FSMFiles INCLUDE_DIRECTORIES)
get_target_property (engineFsmPath dia_coreplugin_engine_FSMFiles INCLUDE_DIRECTORIES)
get_target_property (routinesFsmPath dia_coreplugin_routines_FSMFiles INCLUDE_DIRECTORIES)

add_vrte_ut(dia_EngineConfig_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/src/dia_EngineConfig.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_EngineConfig_UT/dia_EngineConfig_UT.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_EngineConfig_UT/mocks/dia_ConfigurationManagerMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_EngineConfig_UT/mocks/dia_PropertyManagerMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_ObjectWithUIDMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_HashCalculatorMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_Logger.cpp"
    INCLUDE_DIRS
        "${ucoreFsmPath}"
        "${engineFsmPath}"
        "${routinesFsmPath}"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_EngineConfig_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"       
)

# add deps to FSMFiles --> will generate header and source files
add_dependencies (dia_EngineConfig_UT dia_ukernel_FSMFiles)
add_dependencies (dia_EngineConfig_UT dia_coreplugin_engine_FSMFiles)
add_dependencies (dia_EngineConfig_UT dia_coreplugin_routines_FSMFiles)