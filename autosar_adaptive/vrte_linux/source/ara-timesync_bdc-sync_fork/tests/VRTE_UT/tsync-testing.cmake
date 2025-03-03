# ******************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# ******************************************************************************************************************

# Locate GTest and GMOCK
find_package(GTest REQUIRED)
find_library(GMOCK gmock)
if(GMOCK)
    message(STATUS "GMOCK was found")
else()
    message(FATAL_ERROR, "GMOCK was not found!")
endif()

# Locate Threads
find_package(Threads REQUIRED)

# setup interface library
add_library(tsync_test_if INTERFACE)

target_compile_definitions(
    tsync_test_if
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

set(BUILD_FLAGS "${CMAKE_CXX_FLAGS} -O0 -g -fprofile-arcs -ftest-coverage")
set_target_properties(tsync_test_if PROPERTIES COMPILE_OPTIONS ${BUILD_FLAGS})

target_compile_options(tsync_test_if INTERFACE ${COMPILER_FLAGS})

get_filename_component(GMOCK_LIBRARY_DIR "${GTEST_LIBRARIES}" DIRECTORY)
target_link_directories(tsync_test_if PRIVATE ${GMOCK_LIBRARY_DIR})

target_include_directories(tsync_test_if SYSTEM
    INTERFACE
		${GTEST_INCLUDE_DIRS}
    )

target_link_libraries(tsync_test_if
    INTERFACE
        ${core-types_LIBRARIES}
        Threads::Threads
        $<$<PLATFORM_ID:Linux>:rt>
		GTest::gtest_main
		GTest::gmock_main
        ${CMAKE_DL_LIBS}
    )

# export tsync::Testing
add_library(tsync::Testing ALIAS tsync_test_if)

# interface library which holds the ctc targets as properties
add_library(ctc-coverage INTERFACE)

# custom target utilising lcov for codecoverage results
set(LCOV_COMMON --no-external)
add_custom_target(coverage
        COMMAND lcov ${LCOV_COMMON} -c -i -d ${CMAKE_BINARY_DIR} -b ${CMAKE_SOURCE_DIR} -o cov_before.info
        COMMAND ctest
        COMMAND lcov ${LCOV_COMMON} -c -d ${CMAKE_BINARY_DIR} -b ${CMAKE_SOURCE_DIR} -o cov_after.info
        COMMAND lcov ${LCOV_COMMON} -a cov_before.info -a cov_after.info -o cov.info
        COMMAND genhtml -o ${CMAKE_BINARY_DIR}/html cov.info
    )

# Unit test function helper
function(tsync_ut)
    cmake_parse_arguments(TSYNC_UT
        ""
        "NAME"
        "SRC;INCLUDES"
        ${ARGN}
        )

    # Add an executable with NAME using cpp files specified in SRC
    add_executable(${TSYNC_UT_NAME}
		    ${TSYNC_UT_SRC}
        )

    add_test(${TSYNC_UT_NAME} ${TSYNC_UT_NAME})

    # Include standard repository directories 'src' and 'include'
    # and additional directories specified by INCLUDES
    target_include_directories(${TSYNC_UT_NAME}
        PRIVATE
			$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
            $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>
            $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
            $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src/ara/tsync/tsync-utility-lib>
            $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src/ara/tsync/daemon>
            $<BUILD_INTERFACE:${core-types_INCLUDE_DIRS}>
            $<BUILD_INTERFACE:${exm-executionclient-lib_INCLUDE_DIRS}
			${TSYNC_UT_INCLUDES}
        )

    target_include_directories(${TSYNC_UT_NAME} SYSTEM
        PRIVATE
            $<BUILD_INTERFACE:${GTEST_INCLUDE_DIR}>
        )

    set_target_properties(${TSYNC_UT_NAME} PROPERTIES CXX_STANDARD 14)

    # Link tsync::Tesing automatically
    target_link_libraries(${TSYNC_UT_NAME}
        PRIVATE
            tsync::Testing
        )

    # set CTC_TARGETS list and propagate
    set_property(TARGET ctc-coverage
            APPEND
            PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${TSYNC_UT_NAME}"
        )

    install(TARGETS ${TSYNC_UT_NAME}
			RUNTIME DESTINATION share/tests/VRTE_UT/${PROJECT_NAME}
			COMPONENT UT
        )

    # Add the UT as dependency to the build target
    add_dependencies(build_UT ${TSYNC_UT_NAME})

endfunction()
