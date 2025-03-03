# @copyright 2024 ETAS GmbH. All rights reserved.

add_vrte_ut(DynamicAccessListDiagServiceBuilder_UT
   SOURCES_CPP
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/ara/diag/dynamic_access_list_diag_service_builder.cpp"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/ara/diag/internal/DynamicAccessListDiagServiceBuilderImpl.cpp"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DynamicAccessListDiagServiceBuilder_UT/DynamicAccessListDiagServiceBuilder_UT.cpp"
   INCLUDE_DIRS
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Logger"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
)
