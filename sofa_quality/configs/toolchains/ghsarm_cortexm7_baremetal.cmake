
#=============================================================================
#  C O P Y R I G H T
#-----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
#=============================================================================
cmake_minimum_required(VERSION 3.24)
include_guard()

# -------------------------------------------------------------------------------
# CMAKE_MODULE_PATH
# -------------------------------------------------------------------------------
# This is needed because conan overwrites the Module path from command line
set(tmp_module_path "${CMAKE_CURRENT_LIST_DIR}/..")
cmake_path(NORMAL_PATH tmp_module_path)

list(PREPEND CMAKE_MODULE_PATH
    "${tmp_module_path}"   # FindArmGHS from within toolchain
)
unset(tmp_module_path)
list(REMOVE_DUPLICATES CMAKE_MODULE_PATH)

#set up the compiler ID
set(RB_COMPILER_ID "ghsarm")

## loads Platform/${CMAKE_SYSTEM_NAME}-${COMPILER_ID}-${CMAKE_SYSTEM_PROCESSOR}.cmake
## which sets target specific compiler/linker flags, etc
set(CMAKE_SYSTEM_NAME "baremetal")
set(CMAKE_SYSTEM_PROCESSOR "cortexm7")

find_package(GhsArm REQUIRED)

set(CMAKE_C_COMPILER_TARGET arm-arm-none-eabi)
set(CMAKE_CXX_COMPILER_TARGET arm-arm-none-eabi)
set(CMAKE_ASM_COMPILER_TARGET arm-arm-none-eabi)

# Setting up the cross compiler
set(CMAKE_CXX_COMPILER "${GhsArm_CXX_EXECUTABLE}")
set(CMAKE_CXX_COMPILER_ID_RUN TRUE)
set(CMAKE_CXX_COMPILER_ID ${RB_COMPILER_ID})
set(CMAKE_CXX_COMPILER_VERSION ${GhsArm_VERSION})

set(CMAKE_C_COMPILER "${GhsArm_C_EXECUTABLE}")
set(CMAKE_C_COMPILER_ID_RUN TRUE)
set(CMAKE_C_COMPILER_ID ${RB_COMPILER_ID})
set(CMAKE_C_COMPILER_VERSION ${GhsArm_VERSION})

set(CMAKE_ASM_COMPILER "${GhsArm_ASM_EXECUTABLE}")
set(CMAKE_ASM_COMPILER_ID_RUN TRUE)
set(CMAKE_ASM_COMPILER_ID ${RB_COMPILER_ID})
set(CMAKE_ASM_COMPILER_VERSION ${GhsArm_VERSION})

# Setting up cross compiler tools
set(CMAKE_AR ${GhsArm_AX_EXECUTABLE})
set(CMAKE_NM ${GhsArm_NM})
set(CMAKE_C_LINKER ${GhsArm_C_EXECUTABLE})
set(CMAKE_CXX_LINKER ${GhsArm_CXX_EXECUTABLE})
set(CMAKE_LINKER ${GhsArm_LINK_EXECUTABLE})

# Optional Variables to set if availabel for the compiler suite
# set(CMAKE_ADDR2LINE)
# set(CMAKE_MAKE_PROGRAM)
# set(CMAKE_RANLIB)
# set(CMAKE_READELF)
# set(CMAKE_STRIP)
# set(CMAKE_OBJDUMP)
# set(CMAKE_OBJCOPY)


# where is the target environment
#set(CMAKE_FIND_ROOT_PATH  ${RB_GHS_TOOLPATH})

## search for programs in the build host directories
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)

## find libraries, headers, and packages only in the target directories
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

## Do not try to link the files to a executable file on Host
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
#-----------------------------------------------------------------------------
