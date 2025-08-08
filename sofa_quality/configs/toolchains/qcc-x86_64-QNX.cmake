#]=======================================================================]

cmake_minimum_required(VERSION 3.21)
include_guard()
message(VERBOSE "Toolchain File: ${CMAKE_CURRENT_LIST_FILE}")

set(RB_COMPILER_ID "qcc")

set(PROCESSOR "x86_64")
set(CMAKE_SYSTEM_NAME "QNX")
set(CMAKE_SYSTEM_PROCESSOR "x86_64")
set(QNX_QCC_VERSION "8.3.0")
set(QNX_TOOL_PREFIX nto${PROCESSOR})
set(QNX_HOST   $ENV{QNX_HOST})
set(QNX_TARGET $ENV{QNX_TARGET})
set(QNX_LIBS ${QNX_TARGET}/x86_64/lib)
set(QNX_TARGET_INCLUDE ${QNX_TARGET}/usr/include)
set(QNX_HOST_INCLUDE ${QNX_HOST}/usr/lib/gcc/x86_64-pc-nto-qnx7.1.0/${QNX_QCC_VERSION}/include)
set(QNX_HOST_LIBS ${QNX_HOST}/usr/lib/gcc/x86_64-pc-nto-qnx7.1.0/${QNX_QCC_VERSION})

# Print QNX location
message(STATUS "Using QNX_HOST   - ${QNX_HOST}")
message(STATUS "Using QNX_TARGET - ${QNX_TARGET}")
message(STATUS "Using platform   - ${CMAKE_SYSTEM_NAME}")
message(STATUS "Using target     - ${CMAKE_SYSTEM_PROCESSOR}")
message(STATUS "QCC Version:     - ${QNX_QCC_VERSION}")

# Setting up the cross compiler
# Change CMAKE_C_COMPILER_ID from default 'QCC' to 'qcc', in order to modify CMake default
# behavior. Customerized definitions comes from Compiler/qcc-<lang>.cmake
set(CMAKE_C_COMPILER "${QNX_HOST}/usr/bin/qcc")
set(CMAKE_C_COMPILER_ID_RUN TRUE)
set(CMAKE_C_COMPILER_ID ${RB_COMPILER_ID})
set(CMAKE_C_COMPILER_VERSION ${QNX_QCC_VERSION})
message(STATUS "Set CMAKE_C_COMPILER_ID:   - ${CMAKE_C_COMPILER_ID}")

set(CMAKE_CXX_COMPILER "${QNX_HOST}/usr/bin/q++")
set(CMAKE_CXX_COMPILER_ID_RUN TRUE)
set(CMAKE_CXX_COMPILER_ID ${RB_COMPILER_ID})
set(CMAKE_CXX_COMPILER_VERSION ${QNX_QCC_VERSION})
message(STATUS "Set CMAKE_CXX_COMPILER_ID: - ${CMAKE_CXX_COMPILER_ID}")

# Avoid this relinking step before cmake install
set(CMAKE_BUILD_WITH_INSTALL_RPATH ON )

# Enable key word SYSTEM in target_include_directories
set(CMAKE_INCLUDE_SYSTEM_FLAG_C "-isystem ")
set(CMAKE_INCLUDE_SYSTEM_FLAG_CXX "-isystem ")

# Set other flags
option(BUILD_SAFETY "If enabled, activate safety relevant flags" ON)
option(ENABLE_VFC "If enabled, set -DVFC_ENABLE_FLOAT64" ON)

set(CMAKE_AR
    "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-ar" CACHE PATH "QNX ar Program" FORCE)
set(CMAKE_RANLIB
    "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-ranlib" CACHE PATH "QNX ranlib Program" FORCE)
set(CMAKE_NM
    "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-nm" CACHE PATH "QNX nm Program" FORCE)
set(CMAKE_OBJCOPY
    "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-objcopy" CACHE PATH "QNX objcopy Program" FORCE)
set(CMAKE_OBJDUMP
    "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-objdump" CACHE PATH "QNX objdump Program" FORCE)
set(CMAKE_STRIP
    "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-strip" CACHE PATH "QNX Strip Program" FORCE)
set(CMAKE_CUDA_HOST_COMPILER
    "${CMAKE_CXX_COMPILER}" CACHE PATH "CUDA Host Compiler Program" FORCE)

## search for programs in the build host directories
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)

## find libraries, headers, and packages only in the target directories
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE NEVER)
#-----------------------------------------------------------------------------