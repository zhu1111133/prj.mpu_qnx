cmake_minimum_required(VERSION 3.21)

# -----------------------------------------------------------------------
# Unit-test build for security_app_rpmb_keyinjection
#
# Build structure:
#   keyinjection_ut_lib   – static library that compiles the SUT source
#                           against stub headers (no real SDK needed)
#   Security_KeyInjection_RPMB_Tests – GTest executable built with
#                           add_gtest_rabbit()
# -----------------------------------------------------------------------

set(KEYINJECT_ROOT  ${CMAKE_CURRENT_SOURCE_DIR}/..)
set(KEYINJECT_TEST_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(KEYINJECT_STUB_ROOT ${KEYINJECT_TEST_ROOT}/stub)

# -----------------------------------------------------------------------
# Static library: SUT source compiled with stub headers taking precedence
# over the real SDK headers via BEFORE in target_include_directories.
# -----------------------------------------------------------------------
add_library(keyinjection_ut_lib STATIC
    ${KEYINJECT_LIB_ROOT}/src/security_app_rpmb_keyinjection.cpp
    ${KEYINJECT_STUB_ROOT}/stubs.cpp
)

target_compile_definitions(keyinjection_ut_lib PUBLIC LINUX_X86_64)

# Stub headers MUST come before any real SDK paths so the preprocessor
# picks up our lightweight replacements.
target_include_directories(keyinjection_ut_lib
    PUBLIC
        ${KEYINJECT_STUB_ROOT}          # stub headers (hb_st_key_manager.h etc.)
        ${KEYINJECT_LIB_ROOT}/inc       # security_app_rpmb_keyinjection.hpp
)

# -----------------------------------------------------------------------
# GTest target
# -----------------------------------------------------------------------
add_gtest_rabbit(
    NAME "Security_KeyInjection_RPMB_Tests"
    TEST_SOURCES
        ${KEYINJECT_TEST_ROOT}/security_app_rpmb_keyinjection_unittest.cpp
    SOURCES_UNDER_TEST
        ${KEYINJECT_LIB_ROOT}/src/security_app_rpmb_keyinjection.cpp
    LIBRARIES
        keyinjection_ut_lib
        int::unittest_settings
)

# Register with the umbrella target so that building
# mpc4_mcu_app_all_unit_tests also builds this test.
if(TARGET mpc4_mcu_app_all_unit_tests)
    add_dependencies(mpc4_mcu_app_all_unit_tests Security_KeyInjection_RPMB_Tests)
endif()
