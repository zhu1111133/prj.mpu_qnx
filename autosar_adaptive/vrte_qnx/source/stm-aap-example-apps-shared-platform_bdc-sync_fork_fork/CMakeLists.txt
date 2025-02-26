# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

cmake_minimum_required(VERSION 3.13.0)

set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/cmake/")
set(TOOLS_ROOT_DIR ${CMAKE_SOURCE_DIR}/_tools)
set(MISC_ROOT_DIR ${CMAKE_SOURCE_DIR}/_misc)

# Do not allow in-source builds.
if("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
  message(FATAL_ERROR "In-source builds are not allowed.")
endif()

message(STATUS "ARA_VERSION: ${ARA_VERSION}")
message(STATUS "CM_ACTIVATED: ${CM_ACTIVATED}")

if("${CM_ACTIVATED}" STREQUAL "true")
    add_definitions(-DCM_ACTIVATED)
endif()

project(
  stm-aap-example-apps
  VERSION 14.1.4
  DESCRIPTION "Dummy Apps for STM binary tests.")

find_package(Git)
if(GIT_FOUND)
    execute_process(
        COMMAND ${GIT_EXECUTABLE} describe --long --all
        WORKING_DIRECTORY "${local_dir}"
        OUTPUT_VARIABLE GIT_HASH
        ERROR_QUIET
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    message( STATUS "GIT hash: ${GIT_HASH}")
    add_definitions("-D_GIT_HASH_=\"${GIT_HASH}\"")
else()
    message(STATUS "GIT not found")
endif()

# Try to find all external libraries.
include(externalLibraries)

add_subdirectory(libs)
add_subdirectory(extras)
