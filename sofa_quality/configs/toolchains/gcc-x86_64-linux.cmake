#]=======================================================================]
cmake_minimum_required(VERSION 3.24)
include_guard()
message(VERBOSE "Toolchain File: ${CMAKE_CURRENT_LIST_FILE}")

if(NOT DEFINED GCC_BIN_PATH)
    if(DEFINED ENV{GCC_BIN_PATH})
        set(GCC_BIN_PATH $ENV{GCC_BIN_PATH})
    else()
        message(FATAL_ERROR "GCC_BIN_PATH variable not set! Please set this variable!")
    endif()
endif()

if(NOT DEFINED GCC_VERSION)
    if(DEFINED ENV{GCC_VERSION})
        set(GCC_VERSION $ENV{GCC_VERSION})
        set(GCC_COMPILER_VERSION "-${GCC_VERSION}")
    else()
        set(GCC_COMPILER_VERSION)
    endif()
endif()

# Setting up the cross compiler
set(CMAKE_C_COMPILER "${GCC_BIN_PATH}/gcc${GCC_COMPILER_VERSION}")
set(CMAKE_CXX_COMPILER "${GCC_BIN_PATH}/g++${GCC_COMPILER_VERSION}")

## search for programs in the build host directories
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)

## find libraries, headers, and packages only in the target directories
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE NEVER)
#-----------------------------------------------------------------------------