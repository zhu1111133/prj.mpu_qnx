# @copyright 2023 ETAS GmbH. All rights reserved.

add_vrte_ut(VersionInfo_LibrbDmVrteRbdiagDiagnosticservices_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrte_rbdiag_diagnosticservices/src/dia/vrte/rbdiag/diagnosticservices/VersionInfo_LibrbDmVrteRbdiagDiagnosticservices.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/VersionInfo_LibrbDmVrteRbdiagDiagnosticservices_UT/VersionInfo_LibrbDmVrteRbdiagDiagnosticservices_UT.cpp"
    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrte_rbdiag_diagnosticservices/src/dia/vrte/rbdiag/diagnosticservices"
)
