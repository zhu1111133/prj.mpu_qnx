#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2020-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

cmake_minimum_required(VERSION 3.4)

# Default value, used if semver cannot be calculated below
set(PROJECT_VERSION "5.2.14")

# Calculate semver using GitVersion tool if available
if(DEFINED ENV{GITVERSION_DOTNET_HOME})
   execute_process(
      COMMAND
         $ENV{GITVERSION_DOTNET_HOME}/dotnet-gitversion
         /config $ENV{GITVERSION_DOTNET_HOME}/GitVersion.yml
         /showvariable MajorMinorPatch
      WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
      OUTPUT_VARIABLE SemVer
      ERROR_VARIABLE GitVersionError
      RESULT_VARIABLE GitVersionExitCode
   )

   if(GitVersionExitCode)
      message(WARNING
         "Could not determine semantic version via GitVersion tool: "
         "${GitVersionError}"
      )
   else()
      string(STRIP "${SemVer}" PROJECT_VERSION)
   endif()
endif()

project(dev-aap-ara-log
    LANGUAGES CXX C
    VERSION ${PROJECT_VERSION}
    )

# === Cmake includes ===
include(CMakePrintHelpers)
include(GNUInstallDirs)
if(USE_CCACHE)
    include(cmake/FindCcache.cmake)
endif()

if(NOT EXISTS "${CMAKE_BINARY_DIR}/conanbuildinfo.cmake")
    message(STATUS "conanbuildinfo.cmake not found in build folder, continue with regular build")
else()
    message(STATUS "Using conanbuildinfo.cmake")
    # Allow to use any other compiler that defined in settings
    set(CONAN_DISABLE_CHECK_COMPILER TRUE)

    include(${CMAKE_BINARY_DIR}/conanbuildinfo.cmake)
    conan_basic_setup()
endif()

# ================================= CMake Build Options ===================================
option(ARA_ENABLE_DOXYGEN       "Enables the documentation target"                     OFF)
option(ARA_ENABLE_EXAMPLES      "Install examples"                                     OFF)
option(INSTALL_CORE             "Install core library"                                 OFF)
option(INSTALL_IF               "Install interface library and headers"                OFF)
option(STRIP_TEST               "Strip and save the debug symbols in a separate file"  OFF)
option(USE_CCACHE               "Use ccache for accelerated rebuilds?"                 OFF)
option(TREAT_WARNINGS_AS_ERRORS "Treat warnings as errors"                             OFF)

# For tests
option(ARA_ENABLE_TESTS         "Enables the build of test binaries"                   OFF)
option(ENABLE_UT                "Enable build of unit tests"                           OFF)
option(ENABLE_CT                "Enable build of component tests"                      OFF)
option(ENABLE_BT                "Enable build of binary tests"                         OFF)
option(DO_COVERAGE              "Enable build with ctc tooling"                        OFF)
option(UT_COVERAGE_ANNOTATION   "Enable annotations for CTC++ code coverage report"     ON) # ON by default
option(ENABLE_BT_HEAP_TRACER    "Enable heap tracing when running binary tests"        OFF)

# Internal options for debugging
option(PRINT_CFG                 "Print ecucfg parameters read during initialization"  OFF)
option(RINGBUFFER_INDEX          "Print indexes in ring buffer"                        OFF)
option(DEBUG_REMOTE_SINK         "Print extra log for debugging remote sink"           OFF)
option(DEBUG_FLATCFG             "Print extra log for debugging loading flatcfg"       OFF)
option(DEBUG_CONTROL_THREAD      "Print extra logs by control thread for debugging"    OFF)
option(PRINT_LOGLEVEL            "Print the log levels for console, remote, and file"  OFF)

# Options for Address Sanitizer and Thread Sanitizer
option(ADDRESS_SANITIZER         "adds -fsanitize=address compiler flag"               OFF)
option(THREAD_SANITIZER          "adds -fsanitize=thread compiler flag"                OFF)
option(LEAK_SANITIZER            "adds -fsanitize=leak compiler flag"                  OFF)
option(UNDEFINED_SANITIZER       "adds -fsanitize=undefined compiler flag"             OFF)

set(DLT_USER_IPC_PATH  "/tmp" CACHE STRING "Path to the directory where the ipc handles to and from the backend are created")
add_definitions(-DDLT_USER_IPC_PATH="${DLT_USER_IPC_PATH}")

# name of the shared object to be used by BTs to enable and disable heap tracing
# this is always required for the BT builds
set(HEAP_TRACE_CTRL_TARGET "heap_trace-ctrl")

cmake_print_variables(ARA_ENABLE_DOXYGEN)
cmake_print_variables(ARA_ENABLE_TESTS)
cmake_print_variables(ARA_VERSION)
cmake_print_variables(DLT_USER_IPC_PATH)
cmake_print_variables(DO_COVERAGE)
cmake_print_variables(INSTALL_CORE)
cmake_print_variables(INSTALL_IF)
cmake_print_variables(STRIP_TEST)
cmake_print_variables(USE_CCACHE)
cmake_print_variables(ENABLE_INTERNAL_LOG)
cmake_print_variables(PRINT_CFG)
cmake_print_variables(RINGBUFFER_INDEX)
cmake_print_variables(DEBUG_REMOTE_SINK)
cmake_print_variables(DEBUG_FLATCFG)
cmake_print_variables(DEBUG_CONTROL_THREAD)
cmake_print_variables(PRINT_LOGLEVEL)
cmake_print_variables(ENABLE_BT_HEAP_TRACER)
cmake_print_variables(ADDRESS_SANITIZER)
cmake_print_variables(THREAD_SANITIZER)
cmake_print_variables(LEAK_SANITIZER)
cmake_print_variables(UNDEFINED_SANITIZER)
cmake_print_variables(ENABLE_UT)
cmake_print_variables(ENABLE_CT)
cmake_print_variables(ENABLE_BT)
cmake_print_variables(TREAT_WARNINGS_AS_ERRORS)
cmake_print_variables(UT_COVERAGE_ANNOTATION)

# === Dependencies ===
find_package(Threads REQUIRED)

find_package(core-types REQUIRED)
find_package(exm-executionclient-lib REQUIRED)
find_package(log-dlt-lib REQUIRED)

find_program(FLATC NAMES flatc REQUIRED)
find_package(flatbuffers REQUIRED)
find_package(flatcfg-lib REQUIRED)

if(ARA_ENABLE_TESTS)
    # Needed by tests, in order to pull in the LOG DSL files & generate the test flatcfg bins
    find_package(log-cfg-adaptor REQUIRED)
endif()

# needed for do_complete_linux_build.sh
if(NOT DEFINED ENV{VRTEB_FS_PROCESSOR_CLI_HOME})
    message(STATUS "VRTEB_FS_PROCESSOR_CLI_HOME variable not set or unavailable, setting fallback.")
    set(ENV{VRTEB_FS_PROCESSOR_CLI_HOME} "${CMAKE_SOURCE_DIR}/_dep_source/vrte_fs_processor_cli")
    message(STATUS "ENV{VRTEB_FS_PROCESSOR_CLI_HOME}=$ENV{VRTEB_FS_PROCESSOR_CLI_HOME}")
endif()

if(TREAT_WARNINGS_AS_ERRORS)
#   set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror -Wfatal-errors")
endif()

# === Global Configuration ===
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(VRTEB_CONTINUE_ON_ERROR false)
set(LOG_FRAMEWORK_IF_VERSION ${ARA_VERSION})
set(LOG_FRAMEWORK_CORE_VERSION ${ARA_VERSION})

add_subdirectory(cmake)

# Add special targets to only build/install certain parts.
# These can be called with:
# _build> cmake --build . --target <target>
add_custom_target(build_library)
add_custom_target(install_library
        COMMAND "${CMAKE_COMMAND}"
                --install .
                --component=library
        COMMENT "Install LOG Libraries"
        DEPENDS build_library
    )

if(ARA_ENABLE_TESTS)
# BTs
    if(ENABLE_BT)
        add_custom_target(build_BT)
        add_custom_target(install_BT
                COMMAND "${CMAKE_COMMAND}"
                        --install .
                        --component=BT
                COMMENT "Install BT"
                DEPENDS build_BT
            )
    endif()
# CTs
    if(ENABLE_CT)
        add_custom_target(build_CT)
        add_custom_target(install_CT
                COMMAND "${CMAKE_COMMAND}"
                        --install .
                        --component=CT
                COMMENT "Install CT"
                DEPENDS build_CT
            )
    endif()
# UTs
    if(ENABLE_UT)
        add_custom_target(build_UT)
        add_custom_target(install_UT
                COMMAND "${CMAKE_COMMAND}"
                        --install .
                        --component=UT
                COMMENT "Install UT"
                DEPENDS build_UT
            )
    endif()
endif()


################################## UT WORKAROUND P1 ################################
# Quick workaround to deploy UT dependent libraries to Cloudia image.
# Specifically do NOT use Conan exported CMake variables here, as it
# breaks the Native Linux Builds.
if(ARA_ENABLE_TESTS)
    set(UT_LIBPATH "${CMAKE_SOURCE_DIR}/ut_libs")
    file(MAKE_DIRECTORY ${UT_LIBPATH})

    find_library(UT_CORELIB core-types REQUIRED)
    find_library(UT_DLTLIB rb-dlt REQUIRED)
    find_library(UT_EXMLIB rb-ara-exec REQUIRED)
    find_library(UT_JSONLIB rb-json-parser REQUIRED) # needed by ecucfg and exec
    find_library(UT_FLATCFG flatcfg REQUIRED)

    file(COPY ${UT_CORELIB} ${UT_JSONLIB} ${UT_DLTLIB} ${UT_EXMLIB} ${UT_ECFGLIB}
         DESTINATION ${UT_LIBPATH}
    )
endif()
# SEE src/bosch/vrte/log/CMakeLists.txt for Part 2
################################# UT WORKAROUND ENDS ###############################

# === Build ===
add_subdirectory(model)
add_subdirectory(src/bosch/vrte/log)

if(ARA_ENABLE_TESTS)
    add_subdirectory(tests)

    # heap tracer reporting only needed for BTs
    if(ENABLE_BT)
        add_subdirectory(tools)
    endif()
endif()

if(ARA_ENABLE_EXAMPLES)
    add_subdirectory(examples)
endif()

# # === Deployment & Installation ===

if(INSTALL_CORE)
    configure_file(cmake/log-framework-coreConfig.cmake.in          log-framework-coreConfig.cmake @ONLY)
    configure_file(cmake/log-framework-coreConfigVersion.cmake.in   log-framework-coreConfigVersion.cmake @ONLY)

    install(FILES
                ${PROJECT_BINARY_DIR}/log-framework-coreConfig.cmake
                ${PROJECT_BINARY_DIR}/log-framework-coreConfigVersion.cmake
            DESTINATION lib/cmake/log-framework-core
            COMPONENT library
    )
endif()

if(INSTALL_IF)
    configure_file(cmake/log-framework-ifConfig.cmake.in            log-framework-ifConfig.cmake @ONLY)
    configure_file(cmake/log-framework-ifConfigVersion.cmake.in     log-framework-ifConfigVersion.cmake @ONLY)

    # Install all public headers
    install(DIRECTORY
                ${CMAKE_SOURCE_DIR}/include/bosch
            DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
            COMPONENT library
    )
    install(DIRECTORY
                ${CMAKE_SOURCE_DIR}/include/ara
            DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
            COMPONENT library
    )

    # Install all exported mocks for users
    install(FILES
                tests/common/external_mock/LoggerMock.h
                tests/common/external_mock/LoggingMock.h
                tests/common/external_mock/LogStreamStub.h
            DESTINATION
                share/include/mocks
    )

    install(FILES
                ${PROJECT_BINARY_DIR}/log-framework-ifConfig.cmake
                ${PROJECT_BINARY_DIR}/log-framework-ifConfigVersion.cmake
            DESTINATION lib/cmake/log-framework-if
            COMPONENT library
    )
endif()
