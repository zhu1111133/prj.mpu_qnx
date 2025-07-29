# @copyright 2021 Robert Bosch GmbH. All rights reserved.

enable_testing()

find_package(GTest REQUIRED)
find_library(GMOCK gmock)

#
# setup interface library
add_library(flatcfg_demo_testing INTERFACE)
target_compile_definitions(
    flatcfg_demo_testing
    INTERFACE
    GTEST_OS_SOLARIS=0
    GTEST_HAS_GLOBAL_WSTRING=0
    GTEST_OS_LINUX=0
    GTEST_OS_WINDOWS=0
    GTEST_OS_WINDOWS_MOBILE=0
    GTEST_OS_WINDOWS_PHONE=0
    GTEST_OS_WINDOWS_RT=0
    GTEST_OS_WINDOWS_DESKTOP=0
    GTEST_OS_WINDOWS_MINGW=0
    GTEST_OS_SYMBIAN=0
    GTEST_OS_MAC=0
    GTEST_OS_HPUX=0
    GTEST_OS_AIX=0
    GTEST_OS_OPENBSD=0
    GTEST_OS_FUCHSIA=0
    GTEST_OS_LINUX_ANDROID=0
    GTEST_OS_CYGWIN=0
    GTEST_OS_SOLARIS=0
    GTEST_USES_PCRE=0
    GTEST_HAS_STD_WSTRING=0
    GTEST_HAS_ABSL=0
    GTEST_ENV_HAS_TR1_TUPLE_=0
    GTEST_HAS_DOWNCAST_=0
    GTEST_HAS_MUTEX_AND_THREAD_LOCAL_=0
    GTEST_HAS_NOTIFICATION_=0
    GTEST_DONT_DEFINE_FAIL=0
    GTEST_DONT_DEFINE_SUCCEED=0
    GTEST_DONT_DEFINE_ASSERT_EQ=0
    GTEST_DONT_DEFINE_ASSERT_NE=0
    GTEST_DONT_DEFINE_ASSERT_LE=0
    GTEST_DONT_DEFINE_ASSERT_LT=0
    GTEST_DONT_DEFINE_ASSERT_GE=0
    GTEST_DONT_DEFINE_ASSERT_GT=0
    GTEST_DONT_DEFINE_TEST=0
)

get_filename_component(GMOCK_LIBRARY_DIR "${GTEST_LIBRARIES}" DIRECTORY)
link_directories(${GMOCK_LIBRARY_DIR})

target_include_directories(
    flatcfg_demo_testing
    INTERFACE
    ${GTEST_INCLUDE_DIRS}
    ${PROJECT_SOURCE_DIR}/src/
    ${PROJECT_SOURCE_DIR}/tests/
    ${flatcfg-lib_MOCK_INCLUDE_DIRS}
)

target_link_libraries(
    flatcfg_demo_testing
    INTERFACE
    GTest::gtest_main
    GTest::gmock_main
)

#
# export flatcfg::Testing
add_library(flatcfg::Testing ALIAS flatcfg_demo_testing)

# interface library which holds the targets as properties and all tested cpp files as sources
add_library(ut-coverage INTERFACE)

#
# Unit test function helper
# - add an executable with NAME
# - add cpp files specified in SRC
# - include standard repository directories 'source' and 'include'
# - include additional directories specified by INCLUDES
# - link flatcfg::Testing automatically
# - maintain list of UT targets
# - maintain list of tested files
function(flatcfg_demo_ut)
    cmake_parse_arguments(FLATCFG_DEMO_UT
        ""
        "NAME"
        "SRC;INCLUDES;TESTED_FILES"
        ${ARGN}
    )

    add_executable(
        ${FLATCFG_DEMO_UT_NAME}
        ${FLATCFG_DEMO_UT_SRC}
    )

    target_include_directories(
        ${FLATCFG_DEMO_UT_NAME}
        PRIVATE
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include
        ${FLATCFG_DEMO_UT_INCLUDES}
    )

    target_link_libraries(
        ${FLATCFG_DEMO_UT_NAME}
        flatcfg::Testing
    )

    # add tested files to sources to be checked later
    target_sources(ut-coverage INTERFACE ${FLATCFG_DEMO_UT_TESTED_FILES})

    # add current target to ut-coverage property (used as CTC_TARGETS list later) and propagate
    set_property(
        TARGET ut-coverage
        APPEND
        PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${FLATCFG_DEMO_UT_NAME}"
    )
endfunction()

add_subdirectory(VRTE_UT)
