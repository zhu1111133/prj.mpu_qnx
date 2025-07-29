#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

#Define the minimum version required for CMake as per VRTE requirement
cmake_minimum_required(VERSION 3.8.2)

#Define the name of the project to "saf-psx-watchdog"
project(saf-psx-watchdog C)

include(${CMAKE_SOURCE_DIR}/internal-options.cmake)

message(STATUS "SW build parameters provided: " ${SWBUILD_MODE})

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#Check if unit testing mode is OFF
string(COMPARE EQUAL "${SWBUILD_MODE}" "" result)
if(NOT result)
#Check if only debug mode is ON
if("${SWBUILD_MODE}" STREQUAL "-nut" OR "${SWBUILD_MODE}" STREQUAL "-NUT")
set(BUILD_TESTS OFF)
endif()
endif()

#Create a folder named 'bin' in the source directory, where the final rb-watchdog executable will be stored
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

#Set the CMake standard to C11
set(CMAKE_C_STANDARD 11)


if(BUILD_TESTS)
    add_subdirectory(tests)
endif(BUILD_TESTS)

add_executable(rb-watchdog 
               source/WatchdogVirtualDevice.c
               source/WatchdogResourceManager.c)
#Provide the path for header files relative to the root folder of watchdog
target_include_directories(rb-watchdog PUBLIC ./include/ ./source/)

install(TARGETS rb-watchdog DESTINATION saf-psx-watchdog/bin)





