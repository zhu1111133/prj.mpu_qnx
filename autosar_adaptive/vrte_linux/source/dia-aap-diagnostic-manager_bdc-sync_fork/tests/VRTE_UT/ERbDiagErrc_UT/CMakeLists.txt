# \copyright (c) 2021 Robert Bosch GmbH. All rights reserved.

add_vrte_ut(ERbDiagErrc_UT
    SOURCES_CPP
    "ERbDiagErrc_UT.cpp"

    INCLUDE_DIRS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/ERbDiagErrc_UT"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)
