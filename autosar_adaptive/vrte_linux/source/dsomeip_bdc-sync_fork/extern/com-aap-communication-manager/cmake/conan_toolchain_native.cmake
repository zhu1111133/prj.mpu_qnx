# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2017. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# **********************************************************************************************************************

# MANUAL TAKE-OVER OF REQUIRED ENV VARIABLES #

file(STRINGS "${CMAKE_CURRENT_LIST_DIR}/../environment.sh.env" env_vars)

foreach(env_var ${env_vars})
    string(REGEX MATCH "(.*)=\"(.*)\"" tmp ${env_var})
    # message(STATUS "MATCH: ${CMAKE_MATCH_1}" )
    set(key ${CMAKE_MATCH_1})
    set(value ${CMAKE_MATCH_2})
    # message(STATUS "key/value: ${key}/${value}")
    if ("${key}" STREQUAL "VRTEB_CMAKE_MODULE_PATH" OR
        "${key}" STREQUAL "VRTEB_FS_PROCESSOR_CLI_HOME")
        set(ENV{${key}} ${value})
        message(STATUS "ENV VRTEB_CMAKE_MODULE_PATH: $ENV{VRTEB_CMAKE_MODULE_PATH}")
    endif()
endforeach()

# MANUAL TAKE-OVER OF REQUIRED ENV VARIABLES #


if(EXISTS ${CMAKE_SOURCE_DIR}/conanbuildinfo.cmake)
    # Not set yet, set to avoid warning when including the cmake file
    cmake_policy(SET CMP0011 NEW) 
    cmake_policy(SET CMP0054 NEW)
    include(${CMAKE_SOURCE_DIR}/conanbuildinfo.cmake)
    set(CMAKE_FIND_ROOT_PATH ${CONAN_CMAKE_MODULE_PATH} ${CMAKE_FIND_ROOT_PATH})
    if(DEFINED CONAN_INCLUDE_DIRS)
        include_directories("${CONAN_INCLUDE_DIRS}")
    endif(DEFINED CONAN_INCLUDE_DIRS)
endif()

#conan specific
set(CMAKE_INSTALL_PREFIX "${CMAKE_SOURCE_DIR}/_bin")
list(APPEND CMAKE_MODULE_PATH "$ENV{VRTEB_CMAKE_MODULE_PATH}")

message(STATUS "CMAKE MODULE PATHS: ${CMAKE_MODULE_PATH}")

# include variant specific values
if(EXISTS "${CMAKE_SOURCE_DIR}/variant-options.cmake")
    # Not set yet, set to avoid warning when including the cmake file
    cmake_policy(SET CMP0011 NEW) 
    cmake_policy(SET CMP0054 NEW)
    include("${CMAKE_SOURCE_DIR}/variant-options.cmake")
endif()
