# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.

add_vrte_ut(LiFoRingbuffer_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/LiFoRingbuffer_UT/LiFoRingbuffer_UT.cpp"
    INCLUDE_DIRS
        "${PROJECT_SOURCE_DIR}/tests/rbdiag_udsservices_test_app/src"
)
