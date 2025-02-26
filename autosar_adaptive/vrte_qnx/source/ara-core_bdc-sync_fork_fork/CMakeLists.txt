#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2020-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

# ---- Initialize Project ----

cmake_minimum_required(VERSION 3.21)

include(cmake/PreventInSourceBuilds.cmake)

# consumer calls find_package(<package_name>)
set(package_name "core-types")

# Default value, used if semver cannot be calculated below
set(PROJECT_VERSION "4.1.6")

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

project(
    ara_core
    VERSION "${PROJECT_VERSION}"
    DESCRIPTION "xAAP library implementation of AUTOSAR AdaptivePlatformCore specification"
    HOMEPAGE_URL "https://dev.azure.com/bosch-denso-common/VRTE-Central/_git/ara-core"
    LANGUAGES CXX
)

include(cmake/OptionVariables.cmake)
include(cmake/Sanitizers.cmake)

# TODO: Deprecate after migration to CMake v3.24+ or when enabled centrally in the toolchain files
if(_ARA_CORE_ENABLE_WERROR)
   set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror -Wfatal-errors")
endif()

# ---- Legacy Section ----

# helpful for debugging
set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# compile everything with ccache
if(_ARA_CORE_USE_CCACHE)
    include(cmake/FindCcache.cmake)
endif()

# compile everything with gcov
if(_ARA_CORE_GCOV_INSTRUMENT)
    include(tests/gcov.cmake)
    set_coverage_flags()
endif()

# print debug info
message( STATUS )
message( STATUS "-------------------------------------------------------------------------------" )
if(CMAKE_BUILD_TYPE)
    message( STATUS "CMAKE_BUILD_TYPE                = ${CMAKE_BUILD_TYPE}" )
else()
    message( STATUS "CMAKE_BUILD_TYPE                = (default)" )
endif()
# CMAKE_COMPILE_WARNING_AS_ERROR can be enabled after migration to CMake v3.24+
# message( STATUS "CMAKE_COMPILE_WARNING_AS_ERROR   = ${CMAKE_COMPILE_WARNING_AS_ERROR}" )
message( STATUS "CMAKE_GENERATOR                  = ${CMAKE_GENERATOR}" )
message( STATUS "CMAKE_SYSTEM_NAME                = ${CMAKE_SYSTEM_NAME}" )
message( STATUS "ARA_CORE_BUILD_TESTING           = ${ARA_CORE_BUILD_TESTING}" )
message( STATUS "_ARA_CORE_BUILD_EXAMPLES         = ${_ARA_CORE_BUILD_EXAMPLES}" )
message( STATUS "_ARA_CORE_USE_CCACHE             = ${_ARA_CORE_USE_CCACHE}" )
message( STATUS "_ARA_CORE_ENABLE_WERROR          = ${_ARA_CORE_ENABLE_WERROR}" )
message( STATUS "_ARA_CORE_UT_COVERAGE_ANNOTATION = ${_ARA_CORE_UT_COVERAGE_ANNOTATION}" )
message( STATUS "-------------------------------------------------------------------------------" )
message( STATUS )


# ---- Declare Library ----

# target that we can modify (e.g. set properties or add sources)
# target name should not be same as ${PROJECT_NAME}, otherwise issues for consumer if they use add_subdirectory
set(target_name "ara-core-lib")
add_library(${target_name} ${build_type})

# target consumer will link against (only imported and alias targets can contain ::)
# contains :: to cause CMake configuration error rather than linker error for consumer if target is missing
add_library(ara::core ALIAS ${target_name})

# add sources to target
add_subdirectory(src)


# ---- Library Dependencies ----

# find dependencies
find_package(Threads REQUIRED)

# std::call_once needs pthread to be linked, but there is a bug in gcc, where it is discarded.
# this flag will add `-Wl,--no-as-needed` to the linker to keep pthread around
# Without this we will see this print in the Future_BT:
# "terminate called after throwing an instance of 'std::system_error'"
if("${CMAKE_THREAD_LIBS_INIT}" MATCHES "pthread")
    set_target_properties(${target_name} PROPERTIES
        LINK_WHAT_YOU_USE TRUE
    )
endif()

# link dependencies
target_link_libraries(${target_name} PUBLIC
    "${CMAKE_DL_LIBS}"
    Threads::Threads
)


# ---- Library Properties ----

set_target_properties(${target_name} PROPERTIES
    # CXX_VISIBILITY_PRESET hidden
    # VISIBILITY_INLINES_HIDDEN YES
    VERSION "${PROJECT_VERSION}"
    SOVERSION "${PROJECT_VERSION_MAJOR}"
    EXPORT_NAME "core"
    OUTPUT_NAME "core-types"
)

# header files from /include
target_include_directories(${target_name} SYSTEM PUBLIC
    "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
)

# header (and source) files from /src
target_include_directories(${target_name} PRIVATE
    "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src/ara/core>"
)

# we require C++14 to build
target_compile_features(${target_name} PUBLIC cxx_std_17)


# ---- Install Rules ----

if(NOT CMAKE_SKIP_INSTALL_RULES)
    include(cmake/InstallRules.cmake)
endif()


# ---- Build Tests ----

if(ARA_CORE_BUILD_TESTING)

    # need to enable testing in case BUILD_TESTING is disabled
    # CTest expects that the top level project enables testing
    if(PROJECT_IS_TOP_LEVEL)
        enable_testing()
    endif()

    # add tests
    add_subdirectory(tests)

endif()


# ---- Build Examples ----

if(_ARA_CORE_BUILD_EXAMPLES)
    add_subdirectory(example)
endif()
