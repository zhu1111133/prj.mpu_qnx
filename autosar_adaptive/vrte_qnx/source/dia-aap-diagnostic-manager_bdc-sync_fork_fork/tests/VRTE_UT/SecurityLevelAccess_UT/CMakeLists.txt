# @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

get_target_property (securityFsmPath dia_coreplugin_security_FSMFiles INCLUDE_DIRECTORIES)
get_target_property (engineFsmPath dia_coreplugin_engine_FSMFiles INCLUDE_DIRECTORIES)
get_target_property (routinesFsmPath dia_coreplugin_routines_FSMFiles INCLUDE_DIRECTORIES)

add_vrte_ut(SecurityLevelAccess_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_udsservices/src/dia/vrteplugin/rbdiag/udsservices/SecurityLevelAccess.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/SecurityLevelAccess_UT/SecurityLevelAccess_UT.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_utilities_mock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_ObjectWithUIDMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_HashCalculatorMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_Logger.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_setContextForNamespaces.cpp"
    INCLUDE_DIRS
        "${securityFsmPath}"
        "${engineFsmPath}"
        "${routinesFsmPath}"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/SecurityLevelAccess_UT"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/SecurityLevelAccess_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/UdsServiceHandlerWrapper"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Engine/EngineManager"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Engine/EngineServer"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrte_rbdiag_diagnosticservices/src"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_udsservices/src"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/SrvHandlers"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
)

# add deps to FSMFiles --> will generate header and source files
add_dependencies (SecurityLevelAccess_UT dia_coreplugin_security_FSMFiles)
add_dependencies (SecurityLevelAccess_UT dia_coreplugin_engine_FSMFiles)
add_dependencies (SecurityLevelAccess_UT dia_coreplugin_routines_FSMFiles)