# @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

add_vrte_ut(ReadByDataElement_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_udsservices/src/dia/vrteplugin/rbdiag/udsservices/ReadByDataElement.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/ReadByDataElement_UT/ReadByDataElement_UT.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_EngineManagerMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_MicroCoreMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LockMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LockScopeMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_ObjectWithUIDMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_HashCalculatorMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_Logger.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_setContextForNamespaces.cpp"
    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/ReadByDataElement_UT"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/ReadByDataElement_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/UdsServiceHandlerWrapper"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrte_rbdiag_diagnosticservices/src"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_udsservices/src"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/SrvHandlers"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
)
