cmake_minimum_required(VERSION 3.20)
message(STATUS "CMAKE_VERSION ${CMAKE_VERSION}")

# Version is set in an arbitrary fashion to 0.1
project(com-communication-manager VERSION 0.1)

# Testing needs to be enabled in the top-level cmake file
enable_testing()

# Workaround for VRTEB including directories of all dependencies: Clear everything.
# We want to include directories explicitly per target to have clean dependencies.
# This also improves the build time.
set_property(DIRECTORY PROPERTY INCLUDE_DIRECTORIES)

# Functions required for the configurable build options
include(cmake/PipelineInterfaceAzure.cmake)

# ###########################################################
# ####          CONFIGURABLE BUILD OPTIONS              #####
# ###########################################################

# option(COM_ENABLE_COVERAGE_CTC "Build tests with code coverage" ON)
#option(COM_BUILD_COMPONENT_TESTS "Toggle building component tests" ON)
# option(COM_BUILD_BINARY_TESTS "Toggle building binary tests" ON)
# option(COM_BUILD_UNIT_TESTS "Toggle building unit tests" ON)
# option(COM_BUILD_FTL_SCA "Toggle building generated code for SCA" ON)
option(COM_ENABLE_COVERAGE_CTC "Build tests with code coverage" OFF)
option(COM_BUILD_COMPONENT_TESTS "Toggle building component tests" OFF)
option(COM_BUILD_BINARY_TESTS "Toggle building binary tests" OFF)
option(COM_BUILD_UNIT_TESTS "Toggle building unit tests" OFF)
option(COM_BUILD_FTL_SCA "Toggle building generated code for SCA" OFF)
option(COM_BUILD_HEAP_FREE_EXAMPLES "Toggle building COM examples for heap measurement on QNX" OFF)
option(COM_BUILD_BENCHMARKS "Toggle building COM benchmarks" OFF)
option(COM_BUILD_IN_SOMEIP "Toggle building COM for someip" OFF)
option(COM_USE_CUSTOM_DSL  "Toggle setting to use the custom COM dsl file" ON)
option(COM_USE_CUSTOM_FTLS "Toggle setting COM VrteComApi to use internal COM ftl files" ON)

# Modify the value with a BT test name in order to build just that BT.
set("COM_BUILD_SINGLE_BT" "" CACHE INTERNAL "Build only a single BT" FORCE)

if(NOT "${COM_BUILD_SINGLE_BT}" STREQUAL "" AND ${IS_NOT_PIPELINE_BUILD})
    set(COM_BUILD_COMPONENT_TESTS OFF)
    set(COM_BUILD_UNIT_TESTS OFF)
    set(COM_BUILD_FTL_SCA OFF)
endif()

if(COM_BUILD_HEAP_FREE_EXAMPLES)
    # Heap measurement tool only supports QNX 
    if (${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
        add_compile_options(-O0)
        # Remove potentially configured optimization options. Otherwise there are jumps and not resolvable symbols in the logs.
        string(REPLACE "-O1" "" CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS})
        string(REPLACE "-O2" "" CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS})
        message(WARNING 
        "Building the heap measurement examples due to COM_BUILD_HEAP_FREE_EXAMPLES being ON... " 
        "Disabling all optimizations for symbol resolution! "
        "This should not be active for creating a package. Please switch off COM_BUILD_HEAP_FREE_EXAMPLES again!")
        add_definitions(-DENABLE_HEAP_MEASUREMENT) 
        set(HEAP_TRACER_LIB "heap_tracer" CACHE STRING INTERNAL)
        add_subdirectory(tools/heap_trace)
    else()
        message(WARNING 
        "Building the heap measurement examples due to COM_BUILD_HEAP_FREE_EXAMPLES being ON... " 
        "However, heap measurement is only supported for QNX! "
        "There will be no heap measurement logs generated!")
    endif()
endif()

# Variant for ARA version
if(${ARA_VERSION} MATCHES "^ar-20-11")
    set(ARA_HEADER "ar_20_11")
elseif(${ARA_VERSION} MATCHES "^ar-21-11")
    set(ARA_HEADER "ar_21_11")
else()
    message(FATAL_ERROR "Unsupported ARA_VERSION ${ARA_VERSION}")
endif()

# Don't show duplicate install directions of the same files
set(CMAKE_INSTALL_MESSAGE "LAZY" CACHE STRING "CMake policy for showing install messages")
# Always export the CMake compile commands, helpful for debugging the build and required for language servers
set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "CMake policy for generating compile_commands.json")
# Default setting for libraries is building SHARED libs
set(BUILD_SHARED_LIBS ON)

# ###########################################################
# ####          FUNCTIONS, MACROS, HELPERS              #####
# ###########################################################

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_LIST_DIR}/cmake)
include(cmake/LibraryApi.cmake)
include(cmake/VrteFsCliApi.cmake)
if(gcov-coverage)
    include(${CMAKE_SOURCE_DIR}/cmake/GcovCodeCoverage.cmake)
endif(gcov-coverage)

# FTL-related variables will be set in subdirectory
add_subdirectory(com-aap-generator-templates)
include(cmake/VrteComApi.cmake)


# ###########################################################
# ####          COMPILER OPTIONS                        #####
# ###########################################################

# Treat all compiler warnings as errors, so they don't pop up in dependent clusters etc.
add_compile_options(-Werror)
# Warn whenever a switch statement has an index of enumerated type and lacks a case for
# one or more of the named codes of that enumeration.
add_compile_options(-Wswitch-enum)

if(use-sanitizer)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-omit-frame-pointer -fsanitize=address -fsanitize=leak")
    set(CMAKE_LINKER_FLAGS "${CMAKE_LINKER_FLAGS} -fno-omit-frame-pointer -fsanitize=address -fsanitize=leak")
endif(use-sanitizer)


# ###########################################################
# ####          FIND PACKAGES                           #####
# ###########################################################

find_package(Threads REQUIRED)
include(cmake/FindPackageAdapters.cmake)


# ###########################################################
# ####                  SOURCE & TEST                   #####
# ###########################################################

# Build all deliverable sources with position independent code
add_compile_options("-fpic")

# Include PIPC

# As long as we add PIPC as submodule, we have to take care of a couple of things manually
set(PIPC_BUILD_DAEMON "OFF")
set(PIPC_ENABLE_TESTING "OFF")
set(PIPC_ENABLE_VRTE_PIPELINE_BUILD "ON")
add_subdirectory(extern/p-ipc)

# #### Set COM dsl files directory
set(COM_DSL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/source/someip/configReader/dsl/${ARA_HEADER}" CACHE INTERNAL "Path to COM DSL directory")
set(COM_CLIENT_DSL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/source/config/dsl/" CACHE INTERNAL "Path to COM Client DSL directory")

# #### Build COM sources & tests
add_subdirectory(source)
if(NOT COM_BUILD_IN_SOMEIP)
    if (COM_BUILD_BENCHMARKS)
        find_package(benchmark QUIET)

        if(NOT benchmark_FOUND)
            message(STATUS "Lib benchmark not found, fetching it from github.")
            # Only compile the lib, we are not interested in tests etc.
            set(BENCHMARK_ENABLE_TESTING OFF)
            set(BENCHMARK_ENABLE_EXCEPTIONS OFF)
            set(BENCHMARK_ENABLE_INSTALL OFF)
            set(BENCHMARK_ENABLE_GTEST_TESTS OFF)
            FetchContent_Populate(
                benchmark
                GIT_REPOSITORY https://github.com/google/benchmark.git
                GIT_TAG        v1.6.0
                SOURCE_DIR     external/benchmark
            )
            add_subdirectory(${benchmark_SOURCE_DIR} EXCLUDE_FROM_ALL)
            target_compile_options(benchmark PUBLIC -Wno-error)
        endif()
    endif()
    add_subdirectory(tests)
endif()


# ###########################################################
# ####                  LIB EXPORT                      #####
# ###########################################################

install(
    EXPORT com-communication-managerTargets
    DESTINATION lib/cmake/com-communication-manager
    FILE com-communication-managerTargets.cmake
    NAMESPACE COM::
    COMPONENT lib.dev
)

configure_file(cmake/com-communication-managerConfig.cmake.in
    "${CMAKE_BINARY_DIR}/com-communication-managerConfig.cmake"
    @ONLY)

# TODO: Recommended to do so, but do we need this with conan?
include(CMakePackageConfigHelpers)
write_basic_package_version_file("com-communication-managerConfigVersion.cmake"
    VERSION ${com-communication-manager_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(
    FILES
        "${CMAKE_BINARY_DIR}/com-communication-managerConfig.cmake"
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/VrteComApi.cmake"
    DESTINATION
        "lib/cmake/com-communication-manager"
    COMPONENT
        lib.dev
)
