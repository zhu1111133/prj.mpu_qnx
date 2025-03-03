# \copyright (c) 2021 Robert Bosch GmbH. All rights reserved.

add_vrte_ut(CMonitorInternalDebouncing_UT
    SOURCES_CPP
    "CMonitorInternalDebouncing_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/bosch/vrte/dia/rb_diag_eventmanagement/CMonitorInternalDebouncing.cpp"

    INCLUDE_DIRS
    "mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/ProxyMock"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)
