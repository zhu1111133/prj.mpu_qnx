#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

cmake_minimum_required(VERSION 3.4)

# set Project Name and version
project(log-cfg-adaptor
        LANGUAGES CXX C
        VERSION 0.0.1)

set(CMAKE_CXX_STANDARD 14)

include(GNUInstallDirs)
set(DSL_INSTALL_DIR "studioartifacts/dsls")
include(CMakePackageConfigHelpers)
include(cmake/FindCcache.cmake) # Has to be called AFTER the project macro, to be able to read the compiler variable

# verbose Make
set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# cmake CACHE variables do not override values already set on the CLI
set(ARA_VERSION  "ar-21-11" CACHE STRING "Target AUTOSAR Spec Version (ar-21-11)")
set(CONFIGURATION_FILES_DIR "opt/vrte/etc/config_test")

set(MACHINE_DSL_VERSION_MAJOR 1 CACHE STRING "Major version of MACHINE DSL")
set(MACHINE_DSL_VERSION_MINOR 0 CACHE STRING "Minor version of MACHINE DSL")
set(SWCL_DSL_VERSION_MAJOR 3 CACHE STRING "Major version of SWCL DSL")
set(SWCL_DSL_VERSION_MINOR 0 CACHE STRING "Minor version of SWCL DSL")

option(LOGCFG_ADAPTOR_ENABLE_TESTS "Enable the Test Framework [default: ON]" ON)
option(DO_COVERAGE "Do code coverage with ctc [default: OFF]" OFF)
option(TREAT_WARNINGS_AS_ERRORS "Treat warnings as errors" ON)
option(LOGCFG_ENABLE_TESTS "Enable the Test Framework [default: ON]" ON)

# Internal options for debugging
option(DEBUG_CFG_ADAPTOR "Print extra log for debugging" OFF)

# Set Compiler Flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pedantic -Wall -Wextra -Wnon-virtual-dtor -Wvariadic-macros -Wold-style-cast -Wuseless-cast -Wconversion -Wuninitialized")

if(TREAT_WARNINGS_AS_ERRORS)
   set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Werror")
   set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror")
endif()

# Package dependencies
find_package(core-types REQUIRED)
find_package(flatbuffers REQUIRED)
find_package(flatcfg-lib REQUIRED)
find_package(VrteFsProcessorCli)

set(LIB_NAME rb-cfg-adaptor)
# load cfgs-generator cmake to generate config files
include(${PROJECT_SOURCE_DIR}/cmake/cfgs-generator.cmake)
configure_file(${CMAKE_SOURCE_DIR}/src/${ARA_VERSION}/log_cfg_dsl_version.h.in log_cfg_dsl_version.h @ONLY)

if(NOT DEFINED ENV{VRTEB_FS_PROCESSOR_CLI_HOME})
    message(STATUS "VRTEB_FS_PROCESSOR_CLI_HOME variable not set or unavailable, setting fallback.")
    set(ENV{VRTEB_FS_PROCESSOR_CLI_HOME} "${CMAKE_SOURCE_DIR}/_dep_source/vrte_fs_processor_cli")
    message(STATUS "ENV{VRTEB_FS_PROCESSOR_CLI_HOME}=$ENV{VRTEB_FS_PROCESSOR_CLI_HOME}")
endif()


############################## UT WORKAROUND PT1 ##############################
# Quick workaround to deploy UT dependent libraries to Cloudia image.
# Specifically do NOT use Conan exported CMake variables here, as it
# breaks the Native Linux Builds.
if(LOGCFG_ADAPTOR_ENABLE_TESTS OR LOGCFG_ENABLE_TESTS)
    set(UT_LIBPATH "${CMAKE_SOURCE_DIR}/ut_libs")
    file(MAKE_DIRECTORY ${UT_LIBPATH})

    find_library(UT_CORELIB core-types)
    find_library(UT_FCFGLIB flatcfg)
    file(COPY ${UT_CORELIB} ${UT_FCFGLIB} DESTINATION ${UT_LIBPATH})
endif()
# See src/CMakeLists for PT2
############################### UT WORKAROUND ENDS ################################

# Add special targets to only build/install certain parts.
# These can be called with:
# _build> cmake --build . --target <target>
add_custom_target(build_library)
add_custom_target(install_library
        COMMAND "${CMAKE_COMMAND}"
                --install .
                --component=library
        COMMENT "Install Library"
        DEPENDS build_library
    )

if(LOGCFG_ENABLE_TESTS)
# BTs
    add_custom_target(build_BT)
    add_custom_target(install_BT
            COMMAND "${CMAKE_COMMAND}"
                    --install .
                    --component=BT
            COMMENT "Install BT"
            DEPENDS build_BT
        )
# UTs
    add_custom_target(build_UT)
    add_custom_target(install_UT
            COMMAND "${CMAKE_COMMAND}"
                    --install .
                    --component=UT
            COMMENT "Install UT"
            DEPENDS build_UT
        )
endif()

add_subdirectory(src)

# TESTING switch
if (LOGCFG_ADAPTOR_ENABLE_TESTS OR LOGCFG_ENABLE_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

install(DIRECTORY include/bosch/vrte/${ARA_VERSION}/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/bosch/vrte
        COMPONENT library
    )

# process the cmake find_package template files
configure_file(${CMAKE_SOURCE_DIR}/cmake/${PROJECT_NAME}Config.cmake.in ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}Config.cmake @ONLY)
configure_file(${CMAKE_SOURCE_DIR}/cmake/${PROJECT_NAME}ConfigVersion.cmake.in ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}ConfigVersion.cmake @ONLY)

# install the cmake find_package template files
install(FILES ${PROJECT_BINARY_DIR}/find_package/log-cfg-adaptorConfig.cmake DESTINATION lib/cmake/log-cfg-adaptor COMPONENT library)
install(FILES ${PROJECT_BINARY_DIR}/find_package/log-cfg-adaptorConfigVersion.cmake DESTINATION lib/cmake/log-cfg-adaptor COMPONENT library)

message(STATUS)
message(STATUS "-------------------------------------------------------------------------------")
message(STATUS "Project Name = ${PROJECT_NAME}, build for Version = ${PROJECT_VERSION}")
message(STATUS "LOGCFG_ADAPTOR_ENABLE_TESTS = ${LOGCFG_ADAPTOR_ENABLE_TESTS}")
message(STATUS "LOGCFG_ENABLE_TESTS = ${LOGCFG_ENABLE_TESTS}")
message(STATUS "DO_COVERAGE = ${DO_COVERAGE}")
message(STATUS "ARA_VERSION = ${ARA_VERSION}")
message(STATUS "TREAT_WARNINGS_AS_ERRORS = ${TREAT_WARNINGS_AS_ERRORS}" )
message(STATUS "-------------------------------------------------------------------------------")
message(STATUS)
