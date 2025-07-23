# @copyright 2023 ETAS GmbH. All rights reserved.

add_vrte_ut(AraComUdsServiceHandlerWrapperManager_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrte_rbdiag_diagnosticservices/src/dia/vrte/rbdiag/diagnosticservices/AraComUdsServiceHandlerWrapperManager.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/AraComUdsServiceHandlerWrapperManager_UT/AraComUdsServiceHandlerWrapperManager_UT.cpp"
    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/AraComUdsServiceHandlerWrapperManager_UT"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/AraComUdsServiceHandlerWrapperManager_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/UdsServiceHandlerWrapper"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrte_rbdiag_diagnosticservices/src"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)
