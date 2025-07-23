#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

cmake_minimum_required(VERSION 3.13.0)

set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/cmake/")
set(CMAKE_SKIP_INSTALL_ALL_DEPENDENCY true)

# Do not allow in-source builds.
if("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
    message(FATAL_ERROR "In-source builds are not allowed.")
endif()

project(stm-aap-state-manager
    VERSION 9.0.0
    DESCRIPTION "Generic parts of the VRTE STM component")

option(CPPCHECK             "Run cppcheck for static code analysis."             OFF)
option(CPPLINT              "Run cpplint for static code analysis."              OFF)
option(CLANG_TIDY           "Run clang-tidy for static code analysis."           OFF)
option(DO_COVERAGE          "Enable ctc code coverage analysis in unit tests."   OFF)
option(USE_EXM_THREADS      "Use Exm Threads instead of std threads"             ON)
option(DO_STRIP             "Strip binaries after the build [default: OFF]"      OFF)

if(CPPCHECK OR CPPLINT OR CLANG_TIDY)
    include(staticAnalysis)
endif()

message(STATUS "VRTE State Manager")
message(STATUS ">>>> -----------------------------------------")
message(STATUS ">>>> PROJECT: ${PROJECT_NAME}")
message(STATUS ">>>> VERSION: ${PROJECT_VERSION}")
message(STATUS ">>>> -----")
message(STATUS ">>>> CMAKE_C_COMPILER:   ${CMAKE_C_COMPILER}")
message(STATUS ">>>> CMAKE_CXX_COMPILER: ${CMAKE_CXX_COMPILER}")
message(STATUS ">>>> CMAKE_AR:           ${CMAKE_AR}")
message(STATUS ">>>> CMAKE_RANLIB:       ${CMAKE_RANLIB}")
message(STATUS ">>>> CMAKE_LINKER:       ${CMAKE_LINKER}")

message(STATUS ">>>> CPPCHECK:           ${CPPCHECK}")
message(STATUS ">>>> CPPLINT:            ${CPPLINT}")
message(STATUS ">>>> CLANG_TIDY:         ${CLANG_TIDY}")
message(STATUS ">>>> DO_COVERAGE:        ${DO_COVERAGE}")
message(STATUS ">>>> USE_EXM_THREADS:    ${USE_EXM_THREADS}")

set(EVENT_GENERATION_DIR  "${PROJECT_BINARY_DIR}/_gen/events")

#to generate compile_comands.json needed in SCA analysis
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Trigger event generation
include(eventNameGenerator)
generate_event_names(
    STM_TYPE
        GENERIC
    PARSER_DIRECTORY
        ${CMAKE_SOURCE_DIR}/scripts
    EVENT_CONFIG_FILES
        ${CMAKE_SOURCE_DIR}/libs/eh/include/bosch/vrte/stm/eh.events
        ${CMAKE_SOURCE_DIR}/libs/osm/include/bosch/vrte/stm/osm/osm.events
        ${CMAKE_SOURCE_DIR}/libs/fgm/include/bosch/vrte/stm/fgm/fgm.events
        ${CMAKE_SOURCE_DIR}/libs/nm/include/bosch/vrte/stm/nm/nm.events
        ${CMAKE_SOURCE_DIR}/libs/sm/include/bosch/vrte/stm/sm/sm.events
        ${CMAKE_SOURCE_DIR}/libs/cm/include/bosch/vrte/stm/cm/cm.events
        ${CMAKE_SOURCE_DIR}/libs/sh/include/bosch/vrte/stm/sh/sh.events
    OUTPUT_DIR
        ${EVENT_GENERATION_DIR}
)

include(externalLibraries)
add_subdirectory(libs)
add_subdirectory(tests)
