# @copyright 2022 Robert Bosch GmbH. All rights reserved.

cmake_minimum_required(VERSION 3.15)
project(flatcfg_demo VERSION 0.9.4)

# Demo shall compile in debug mode to make debugging easier
option(ENABLE_DEBUGGING "Enable Debugging flags in vrteb [default: OFF]" ON)

# load vrte_fs cmake library for ecucfg gen
include(vrteb_fs_cli)

# ara-core
find_package(core-types)

# flatcfg
find_package(flatcfg-lib REQUIRED)


# Definition of the flatcfg_demo binary and how to build it follows now
add_executable(flatcfg_demo)

target_sources(
    flatcfg_demo 
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/src/flatcfg_demo.cpp
)

# Include files needed for the target
target_include_directories(
    flatcfg_demo
    INTERFACE
        ${core-types_INCLUDE_DIRS}
        ${FLATBUFFERS_INCLUDE_DIR}
    PRIVATE
        ${flatcfg-lib_INCLUDE_DIRS}
)

# Libraries needed for the target
target_link_libraries(
    flatcfg_demo # Name of the target binary (added by add_executable/add_library)
    ${flatcfg-lib_LIBRARIES}
)

vrteb_generate_ecucfg(
    VERBOSE
    OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/gen/
    ECUCFG_LIB flatcfg_demo_config
    ECUCFG_COMMAND flatbuffers
    ARXML
        ${CMAKE_CURRENT_SOURCE_DIR}/input/PersistencyApplicationDesign.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/input/PersistencyDeployment.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/input/PersistencyExecutionManifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/input/software_cluster_install.arxml
    FC_NAME "STR"
    HEADER_SCHEMA ${CMAKE_CURRENT_BINARY_DIR}/gen/str_flatcfg.fbs
    BINARY_SCHEMA ${CMAKE_CURRENT_BINARY_DIR}/gen/str_flatcfg.fbs
    BINARY_JSON_DATA ${CMAKE_CURRENT_BINARY_DIR}/gen/swcl_1/str_persistency_demo__SWCL_1_flatcfg.json
)

# this way everything is build in the right order
target_link_libraries(flatcfg_demo
    flatcfg_demo_config
)

# Install the binary
install(
    TARGETS flatcfg_demo
    ARCHIVE DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Install the configuration
install(
    DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatcfg/flatcfg_demo_config/
    DESTINATION etc/config/flatcfg_demo
    FILES_MATCHING PATTERN "*_flatcfg.fb*" # .bin in future
)

add_subdirectory(tests)
