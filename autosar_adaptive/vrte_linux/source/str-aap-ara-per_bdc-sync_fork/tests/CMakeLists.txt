# @copyright 2021 Robert Bosch GmbH. All rights reserved.

# options should always come first
include(cmake/OptionVariables.cmake)
include(cmake/CreateTest.cmake)
include(cmake/GenerateFlatCfg.cmake)


# ---- Test Dependencies ----

enable_language(C)  # only ctc needs C, so we enable it here rather than in project(...)
set(CTC_HOTA_TARGET_LINK ON)  # prevent find_package from setting link_libraries
find_package(CtcHotaLibrary REQUIRED)
set(CTC_HOTA_TARGET_LINK OFF)  # prevent ctc being linked to our targets automatically (they don't use modern CMake)
include(vrteb_instrument_ctc)

find_package(GTest REQUIRED)
include(GoogleTest)


# ---- Declare Test Groups ----

# sub-test targets
add_custom_target(ara-per-test-bt)
add_custom_target(ara-per-test-sct)
add_custom_target(ara-per-test-ut)

# top level test target
add_custom_target(ara-per-test)
add_dependencies(
    ara-per-test
    ara-per-test-bt
    ara-per-test-sct
    ara-per-test-ut
)

# Note: each custom test target above has a corresponding component with the same name


# ---- Configure Files ----

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/scripts/test_common.sh.inc.in"
    "${PROJECT_BINARY_DIR}/scripts/test_common.sh.inc"
    @ONLY
)


# ---- Define Tests ----

# add helpers subdirectory
add_subdirectory(include)

# add all test subdirectories
add_subdirectory(VRTE_BT)
add_subdirectory(VRTE_CT)  # old SCTs, part of ara-per-test-sct group
add_subdirectory(VRTE_QT)  # old BTs,  part of ara-per-test-bt  group
#add_subdirectory(VRTE_SCT)
#add_subdirectory(VRTE_UT)


# ---- Check UT Coverage ----

# this check does not require UT targets to actually be created/built
# it's based on info provided by data_vrte_ut(...)
#data_vrte_ut_assert_all_files_tested()


# ---- Install CTC Artifacts ----

# check that we've configured code coverage instrumentation for at least one UT
get_target_property(
    code_coverage_configured
    ara-per-test-ut CODE_COVERAGE_CONFIGURED
)

# instrumentation only available on QNX at the moment
if(code_coverage_configured AND NOT CMAKE_SKIP_INSTALL_RULES AND "${CMAKE_SYSTEM_NAME}" MATCHES "QNX")

    # install as part of ara-per-test component
    install(
        FILES "${CMAKE_CURRENT_BINARY_DIR}/libctchota.so"
        DESTINATION "${CMAKE_INSTALL_TESTDIR}/VRTE_UT/lib"
        COMPONENT "ara-per-test"
        ${test_exclude_from_all}
    )
    install(
        FILES "${PROJECT_BINARY_DIR}/ALL.sym"
        DESTINATION "${CMAKE_INSTALL_TESTDIR}/VRTE_UT/coverage"
        COMPONENT "ara-per-test"
        ${test_exclude_from_all}
    )

    # install as part of ara-per-test-ut component
    install(
        FILES "${CMAKE_CURRENT_BINARY_DIR}/libctchota.so"
        DESTINATION "${CMAKE_INSTALL_TESTDIR}/VRTE_UT/lib"
        COMPONENT "ara-per-test-ut"
        EXCLUDE_FROM_ALL
    )
    install(
        FILES "${PROJECT_BINARY_DIR}/ALL.sym"
        DESTINATION "${CMAKE_INSTALL_TESTDIR}/VRTE_UT/coverage"
        COMPONENT "ara-per-test-ut"
        EXCLUDE_FROM_ALL
    )

endif()
