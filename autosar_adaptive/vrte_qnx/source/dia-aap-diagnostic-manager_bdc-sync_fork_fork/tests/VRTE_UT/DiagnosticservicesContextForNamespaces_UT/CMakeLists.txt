# @copyright 2023 ETAS GmbH. All rights reserved.

add_vrte_ut(DiagnosticservicesContextForNamespaces_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrte_rbdiag_diagnosticservices/src/dia/vrte/rbdiag/diagnosticservices/DiagnosticservicesContextForNamespaces.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DiagnosticservicesContextForNamespaces_UT/DiagnosticservicesContextForNamespaces_UT.cpp"
    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DiagnosticservicesContextForNamespaces_UT"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DiagnosticservicesContextForNamespaces_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
)
