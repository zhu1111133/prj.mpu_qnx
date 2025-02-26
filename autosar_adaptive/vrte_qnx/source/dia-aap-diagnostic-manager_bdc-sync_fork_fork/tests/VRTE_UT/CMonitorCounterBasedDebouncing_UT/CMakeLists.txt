# \copyright (c) 2024 ETAS GmbH. All rights reserved.

add_vrte_ut(CMonitorCounterBasedDebouncing_UT
    SOURCES_CPP
    "CMonitorCounterBasedDebouncing_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/bosch/vrte/dia/rb_diag_eventmanagement/CMonitorCounterBasedDebouncing.cpp"

    INCLUDE_DIRS
    "mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Logger"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)
