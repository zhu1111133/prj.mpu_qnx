cmake_minimum_required(VERSION 3.21)

# -----------------------------------------------------------------------
# Unit-test build for security_app_rpmb_keyinjection
#
# Build structure:
#   keyinjection_ut   – static library that compiles the SUT source
#                           against stub headers (no real SDK needed)
#   Security_KeyInjection_RPMB_Tests – GTest executable built with
#                           add_gtest_rabbit()
# -----------------------------------------------------------------------

set(KEYINJECT_TEST_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(KEYINJECT_STUB_ROOT ${KEYINJECT_TEST_ROOT}/stub)
get_filename_component(KEYINJECT_APP_ROOT "${KEYINJECT_TEST_ROOT}/../keyinjection/app"    REALPATH)
get_filename_component(KEYINJECT_LIB_ROOT "${KEYINJECT_TEST_ROOT}/../keyinjection/lib"    REALPATH)

# -----------------------------------------------------------------------
# Static library: SUT source compiled with stub headers taking precedence
# over the real SDK headers via BEFORE in target_include_directories.
# -----------------------------------------------------------------------
add_library(keyinjection_ut STATIC
   ${KEYINJECT_LIB_ROOT}/src/security_app_rpmb_keyinjection.cpp
   ${KEYINJECT_STUB_ROOT}/stubs.cpp
)

target_compile_definitions(keyinjection_ut PRIVATE SIOCGDRVSPEC=0x89F0)

# Stub headers MUST come before any real SDK paths so the preprocessor
# picks up our lightweight replacements.
target_include_directories(keyinjection_ut
    PUBLIC
        ${KEYINJECT_STUB_ROOT}          # stub headers (hb_st_key_manager.h etc.)
        ${KEYINJECT_LIB_ROOT}/inc      # security_app_rpmb_keyinjection.hpp
)

# -----------------------------------------------------------------------
# GTest target
# -----------------------------------------------------------------------
add_gtest_rabbit(
    NAME "Security_KeyInjection_RPMB_Tests"
    TEST_SOURCES
        ${KEYINJECT_TEST_ROOT}/security_app_rpmb_keyinjection_unittest.cpp
    SOURCES_UNDER_TEST
        ${KEYINJECT_LIB_ROOT}/inc/security_app_rpmb_keyinjection.hpp
        ${KEYINJECT_LIB_ROOT}/src/security_app_rpmb_keyinjection.cpp
    LIBRARIES
        keyinjection_ut
        int::unittest_settings
    GMOCK
)

add_dependencies(mpc4_mcu_app_all_unit_tests Security_KeyInjection_RPMB_Tests)

# -----------------------------------------------------------------------
# GTest target: application logic in main.cpp (anonymous-namespace functions
# and KeyInjectionApp class).  main.cpp is included directly into the test
# TU so its anonymous-namespace symbols are accessible; real main() is
# guarded out with SECURITY_APP_UNIT_TEST.
# -----------------------------------------------------------------------
add_gtest_rabbit(
    NAME "Security_KeyInjection_Main_Tests"
    TEST_SOURCES
        ${KEYINJECT_TEST_ROOT}/main_unittest.cpp
    SOURCES_UNDER_TEST
       ${KEYINJECT_APP_ROOT}/main.cpp
    LIBRARIES
        keyinjection_ut
        int::unittest_settings
    GMOCK
)

add_dependencies(mpc4_mcu_app_all_unit_tests Security_KeyInjection_Main_Tests)
