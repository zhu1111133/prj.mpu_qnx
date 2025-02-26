#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Disable using exm thread for Linux, and enable for Qnx
if("${CMAKE_SYSTEM_NAME}" STREQUAL "Linux")
    set(USE_EXM_THREADS OFF)
else()
    set(USE_EXM_THREADS ON)
endif()

# Components in the subdirectory define OBJECT libraries which are aggregated to
# a single stm-generic STATIC library.

if(CM_ACTIVATED)
    add_subdirectory(cm)
endif()

add_subdirectory(common)
add_subdirectory(eh)
add_subdirectory(fgm)
add_subdirectory(sh)
add_subdirectory(smm)

# Since CMake does not allow inheriting objects and include directories by
# target_link_libraries() calls on OBJECT libraries we have to explicitly add
# TARGET_OBJECTS and INTERFAC_INCLUDE_DIRECTORIES to
# stm-generic.
set(CM_TARGET_OBJECT)
if(CM_ACTIVATED)
    list(APPEND CM_TARGET_OBJECT $<TARGET_OBJECTS:stm-cm>)
endif()

add_library(stm-generic STATIC
    ${CM_TARGET_OBJECT}
    $<TARGET_OBJECTS:stm-common>
    $<TARGET_OBJECTS:stm-eh>
    $<TARGET_OBJECTS:stm-fgm>
    $<TARGET_OBJECTS:stm-sh>
    $<TARGET_OBJECTS:stm-smm>)

set(CM_INCLUDE_DIR)
if(CM_ACTIVATED)
    list(APPEND CM_INCLUDE_DIR $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/cm/include>)
endif()

target_include_directories(stm-generic
    PUBLIC
    ${CM_INCLUDE_DIR}
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/common/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/eh/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/fgm/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/sh/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/smm/include>
    $<INSTALL_INTERFACE:stm-generic/include>
    PRIVATE
    $<$<BOOL:${USE_EXM_THREADS}>:${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS}>)

# We add STM_USE_EXM_THREAD as a public compile definition so that
# the project binary (rb-stm), that links this library will inherit
# this property and use exm::Thread as well.
target_compile_definitions(stm-generic PUBLIC $<$<BOOL:${USE_EXM_THREADS}>:STM_USE_EXM_THREAD>)

# Install and export the target config
install(TARGETS stm-generic
        EXPORT stm-generic-exportTarget
        LIBRARY DESTINATION src/stm-project/stm-generic/lib
        ARCHIVE DESTINATION src/stm-project/stm-generic/lib
        PERMISSIONS
            OWNER_EXECUTE OWNER_WRITE OWNER_READ
            GROUP_EXECUTE GROUP_READ
            WORLD_EXECUTE WORLD_READ
        OPTIONAL)

# Install the public headers
set(CM_PUBLIC_HEADER)
if(CM_ACTIVATED)
    list(APPEND CM_PUBLIC_HEADER stm-cm)
endif()

include(installPublicHeaders)
install_public_headers(
    DESTINATION src/stm-project/stm-generic
    TARGETS
        ${CM_PUBLIC_HEADER}
        stm-common
        stm-eh
        stm-fgm
        stm-sh
        stm-smm)
