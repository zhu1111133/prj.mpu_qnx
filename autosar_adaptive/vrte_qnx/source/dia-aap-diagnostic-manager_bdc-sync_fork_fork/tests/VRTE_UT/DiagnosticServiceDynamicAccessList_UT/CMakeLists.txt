# @copyright 2024 ETAS GmbH. All rights reserved.

add_vrte_ut(DiagnosticServiceDynamicAccessList_UT
   SOURCES_CPP
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DiagnosticServiceDynamicAccessList_UT/DiagnosticServiceDynamicAccessList_UT.cpp"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/ara/diag/diagnostic_service_dynamic_access_list.cpp"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/ara/diag/internal/DiagnosticServiceDynamicAccessListImpl.cpp"
   INCLUDE_DIRS
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/DynamicAccessListDiagServiceBuilder"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks_externals"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Logger"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
)
