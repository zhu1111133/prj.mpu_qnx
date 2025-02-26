# \copyright (c) 2023 Robert Bosch GmbH. All rights reserved.

add_vrte_ut(ERbDiagEventStatus_UT
    SOURCES_CPP
    "ERbDiagEventStatus_UT.cpp"

    INCLUDE_DIRS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/ERbDiagEventStatus_UT"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)
