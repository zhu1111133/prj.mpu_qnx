# @copyright 2021-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

add_vrte_ut(LiFoRingbuffer_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/LiFoRingbuffer_UT/LiFoRingbuffer_UT.cpp"
    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/rbdiag_udsservices_test_app/src"
)
