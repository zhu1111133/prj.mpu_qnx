#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Components in the subdirectory define OBJECT libraries which are aggregated to
# a single stm-generic STATIC library.

add_subdirectory(cm)
add_subdirectory(common)
add_subdirectory(eh)
add_subdirectory(fgm)
add_subdirectory(nm)
add_subdirectory(osm)
add_subdirectory(sm)
add_subdirectory(sh)

# Since CMake does not allow inheriting objects and include directories by
# target_link_libraries() calls on OBJECT libraries we have to explicitly add
# TARGET_OBJECTS and INTERFAC_INCLUDE_DIRECTORIES to
# stm-generic.

add_library(stm-generic STATIC
    $<TARGET_OBJECTS:stm-cm>
    $<TARGET_OBJECTS:stm-common>
    $<TARGET_OBJECTS:stm-eh>
    $<TARGET_OBJECTS:stm-fgm>
    $<TARGET_OBJECTS:stm-nm>
    $<TARGET_OBJECTS:stm-osm>
    $<TARGET_OBJECTS:stm-sm>
    $<TARGET_OBJECTS:stm-sh>)

target_include_directories(stm-generic
    PUBLIC
    $<INSTALL_INTERFACE:include/stm-generic>
    $<INSTALL_INTERFACE:include/stm-generic/include>
    PRIVATE
    $<$<BOOL:${USE_EXM_THREADS}>:${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS}>)

# We add STM_USE_EXM_THREAD as a public compile definition so that
# the project binary (rb-stm), that links this library will inherit
# this property and use exm::Thread as well.
target_compile_definitions(stm-generic PUBLIC $<$<BOOL:${USE_EXM_THREADS}>:STM_USE_EXM_THREAD>)

# Install and export the target config
install(TARGETS stm-generic
        EXPORT stm-generic-exportTarget
        LIBRARY DESTINATION stm-generic/lib
        ARCHIVE DESTINATION stm-generic/lib
        PERMISSIONS
            OWNER_EXECUTE OWNER_WRITE OWNER_READ
            GROUP_EXECUTE GROUP_READ
            WORLD_EXECUTE WORLD_READ)

# Install the public headers
include(installPublicHeaders)
install_public_headers(
    DESTINATION include/stm-generic
    TARGETS
        stm-cm
        stm-common
        stm-eh
        stm-fgm
        stm-nm
        stm-osm
        stm-sm
        stm-sh)

# Process the cmake find_package template files.
configure_file(
    ${PROJECT_SOURCE_DIR}/cmake/stm-genericConfig.cmake.in
    ${PROJECT_BINARY_DIR}/find_package/stm-genericConfig.cmake @ONLY)
configure_file(
    ${PROJECT_SOURCE_DIR}/cmake/stm-genericConfigVersion.cmake.in
    ${PROJECT_BINARY_DIR}/find_package/stm-genericConfigVersion.cmake @ONLY)

# For Linux PiNTeam infrastructure, all cmake files are located inside the defined toolchain directory and not in root
if(DEFINED PINTEAM_LINUX)
    set (LIB_DESTINATION lib/cmake/stm-generic)
else()
    set (LIB_DESTINATION lib/cmake/stm-generic)
endif()

# Install the cmake find_package template files.
install(
    FILES
        ${PROJECT_BINARY_DIR}/find_package/stm-genericConfig.cmake
        ${PROJECT_BINARY_DIR}/find_package/stm-genericConfigVersion.cmake
    DESTINATION ${LIB_DESTINATION}
    COMPONENT dev)

# Install the cmake target files
install(EXPORT stm-generic-exportTarget
    DESTINATION lib/cmake/stm-generic
    FILE stm-genericTarget.cmake)

# install generated event header and the related generator scripts (cmake and python)
install(FILES ${EVENT_GENERATION_DIR}/bosch/vrte/stm/eventconstants.hpp  DESTINATION include/stm-generic/include/bosch/vrte/stm)
install(FILES ${CMAKE_SOURCE_DIR}/cmake/eventNameGenerator.cmake         DESTINATION cmake)
install(FILES ${CMAKE_SOURCE_DIR}/scripts/eventparser.py                 DESTINATION tools)

install(DIRECTORY "${CMAKE_SOURCE_DIR}/tests/VRTE_UT/mocks/include/bosch"
        DESTINATION "include/stm-generic/mocks")
