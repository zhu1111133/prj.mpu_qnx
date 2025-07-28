# ==============================================================================================
#  C O P Y R I G H T
# ----------------------------------------------------------------------------------------------
#  Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy,
#  use or distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# ==============================================================================================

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
        "INCLUDE_GENERATED_HEADER"
        "NAME"
        "SRC;INCLUDES"
        ${ARGN}
        )

    # Add an executable with NAME using cpp files specified in SRC
    add_executable(${TSYNC_UT_NAME}
		    ${TSYNC_UT_SRC}
        )


    # Include standard repository directories 'src' and 'include'
    # and additional directories specified by INCLUDES
    if (${TSYNC_UT_INCLUDE_GENERATED_HEADER})
        add_dependencies(${TSYNC_UT_NAME} tsync-cfg-model)
        target_include_directories(${TSYNC_UT_NAME}
            PRIVATE
                ${TSYNC_UT_INCLUDES}
                ${CMAKE_BINARY_DIR}/model   # NOTE: this will solve the issue of no such file or directory  #include "log_flatcfg_generated.h"
            )
    else()
        target_include_directories(${TSYNC_UT_NAME}
            BEFORE PRIVATE
                ${TSYNC_UT_INCLUDES}
            )
    endif()

    add_test(${TSYNC_UT_NAME} ${TSYNC_UT_NAME})

    if(WITH_TSYNC_UT_CTC_ANNOTATION)
        add_compile_definitions(__CODE_COVERAGE_ANNOTATION__)
    endif()
    # Include standard repository directories 'src' and 'include'
    # and additional directories specified by INCLUDES
    target_include_directories(${TSYNC_UT_NAME}
        PRIVATE
			$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
            $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>
            $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src/ara/tsync>
            $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
            $<BUILD_INTERFACE:${core-types_INCLUDE_DIRS}>
            $<BUILD_INTERFACE:${exm-executionclient-lib_INCLUDE_DIRS}
        )

    target_include_directories(${TSYNC_UT_NAME} SYSTEM
        PRIVATE
            $<BUILD_INTERFACE:${GTEST_INCLUDE_DIR}>
        )

    target_compile_features(${TSYNC_UT_NAME} PRIVATE cxx_std_14)

    # Link tsync::Tesing automatically
    target_link_libraries(${TSYNC_UT_NAME}
        PRIVATE
            tsync::Testing
            ${flatcfg-lib_LIBRARIES}
        )

    # set CTC_TARGETS list and propagate
    set_property(TARGET ctc-coverage
            APPEND
            PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${TSYNC_UT_NAME}"
        )
    if(DO_COVERAGE)
        coverage_instrument_targets(
            VERBOSE
            TARGETS ${TSYNC_UT_NAME}
        )
    endif()

    install(TARGETS ${TSYNC_UT_NAME}
			RUNTIME DESTINATION share/tests/VRTE_UT/${PROJECT_NAME}
			COMPONENT UT
        )

    # Add the UT as dependency to the build target
    add_dependencies(build_UT ${TSYNC_UT_NAME})

endfunction()
