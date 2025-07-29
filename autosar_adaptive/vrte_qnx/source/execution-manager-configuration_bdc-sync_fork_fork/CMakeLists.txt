#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
# 2016 Arnaud Riess

cmake_minimum_required (VERSION 2.8)

project (exmd CXX)

# Setting compiler flags.
set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -std=c++11 -Wold-style-cast -Wuseless-cast -Wshadow -Wextra -fno-exceptions -fno-rtti")

# Setting linker flags.
set (ExMConfig_LINKER_FLAGS "-nodefaultlibs -lc -lm")
# Please note that CMake have different set of flags for different types of targets:
# see: https://cmake.org/cmake/help/v3.14/search.html?q=LINKER_FLAGS
# We will set executables flags:
set (CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${ExMConfig_LINKER_FLAGS}")
# http://tldp.org/HOWTO/Program-Library-HOWTO/shared-libraries.html
# Shared libraries are created by linker so we setting them here:
set (CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} ${ExMConfig_LINKER_FLAGS}")
# https://cmake.org/cmake/help/v3.0/manual/cmake-buildsystem.7.html#binary-library-types
# In most use cases the Dynamically Loaded (DL) Libraries are shared libs so we will specify those flags to be on safe side.
# However according to: http://tldp.org/HOWTO/Program-Library-HOWTO/dl-libraries.html
# they can also be "standard object files", i.e. static libraries AFAIK.
# If in the future there will be some problems with creating libraries the following line should be revisited.
set (CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} ${ExMConfig_LINKER_FLAGS}")
# Static libraries are not created by the linker, so we can't have linker flags here.
# http://tldp.org/HOWTO/Program-Library-HOWTO/static-libraries.html
# CMAKE_STATIC_LINKER_FLAGS will not be set

message(STATUS ">>>> CMAKE_C_COMPILER:   ${CMAKE_C_COMPILER}")
message(STATUS ">>>> CMAKE_CXX_COMPILER: ${CMAKE_CXX_COMPILER}")
message(STATUS ">>>> CMAKE_AR:           ${CMAKE_AR}")
message(STATUS ">>>> CMAKE_RANLIB:       ${CMAKE_RANLIB}")
message(STATUS ">>>> CMAKE_LINKER:       ${CMAKE_LINKER}")
message(STATUS ">>>> CMAKE_EXE_LINKER_FLAGS:    ${CMAKE_EXE_LINKER_FLAGS}")
message(STATUS ">>>> CMAKE_SHARED_LINKER_FLAGS: ${CMAKE_SHARED_LINKER_FLAGS}")
message(STATUS ">>>> CMAKE_MODULE_LINKER_FLAGS: ${CMAKE_MODULE_LINKER_FLAGS}")
message(STATUS ">>>> CMAKE_CXX_FLAGS:           ${CMAKE_CXX_FLAGS}")

message( ">>>> CMAKE_FIND_ROOT_PATH is ${CMAKE_FIND_ROOT_PATH}" )

if ("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
 message (SEND_ERROR "In-source builds are not allowed.")
endif ()

add_library (ExMConfig SHARED
                src/ExMConfig.cpp
                src/ErrorHook.cpp
                src/SecurityPolicy.cpp
            )

add_library (EXM::CONFIG ALIAS ExMConfig)
if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
    target_link_libraries(ExMConfig secpol)
endif()
target_include_directories(ExMConfig PRIVATE ./src/)

install (TARGETS ExMConfig DESTINATION lib COMPONENT ExMConfig PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

if (STM_STARTFLEX_APP)
message("Build with STM_STARTFLEX_APP enable")
add_definitions(-DSTM_STARTFLEX_APP=${STM_STARTFLEX_APP})
#install(DIRECTORY ./stm_example/startup DESTINATION etc)
endif ()
