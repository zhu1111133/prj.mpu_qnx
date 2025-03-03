#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Use an own platform types file, so we don't have an external dependency
# TODO: Platform types are auto-applied by vrte_fs, remove all occurences of this var in project
# set(PLATFORM_TYPES_ARXML ${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/Adaptive_PlatformTypes.arxml PARENT_SCOPE)

# Dummy SW Cluster ARXML, because we have only a single cluster in the tests
set(SW_CLUSTER_DUMMY_ARXML ${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/AP_SWCL.arxml PARENT_SCOPE)

# Target path for ecucfg, required in here for common files and also in the parent scope to be available for test-specific files
set(FLAT_CFG_PATH "/opt/vrte/rb-com/etc/flat-cfg/")
set(FLAT_CFG_PATH "/opt/vrte/rb-com/etc/flat-cfg/" PARENT_SCOPE)
set(FLAT_CFG_NAME "com__SWCL_1_flatcfg.bin")
set(FLAT_CFG_NAME "com__SWCL_1_flatcfg.bin" PARENT_SCOPE)

# Common files (libs and binaries) required for executing the tests
configure_file(cfg/bt_common_files.json.in bt_common_files.json @ONLY)
set(BT_COMMON_FILE ${CMAKE_BINARY_DIR}/tests/common/bt_common_files.json PARENT_SCOPE)

if("${testing_mode}" STREQUAL "vvc")
    set(MACHINE_CFG ${CMAKE_SOURCE_DIR}/tests/common/cfg/machines_qemu_qnx_vvc.json PARENT_SCOPE)
else()
    set(MACHINE_CFG ${CMAKE_SOURCE_DIR}/tests/common/cfg/machines_qemu_qnx_standalone.json PARENT_SCOPE)
endif()

# Library with test-related components, that can be shared throughout different tests (e.g. mock classes)
add_library(com_test_common INTERFACE)

# Include directories
target_include_directories(com_test_common
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

# Dependent libraries & lib includes, needed for the mocks
target_link_libraries(com_test_common
    INTERFACE
        serializer
)

# Declare target to generate generic log ecucfg used by all binaries using aralog
# In detail, we do the following:
# - Collect some default arxml files which contain the logger settings
# - Create a CMake target which is linked to these arxmls via add_vrte_ecucfg_config
# - Add a custom command to copy and rename this file depending on the actual target.
# - The target (common_log_flatcfg) is added as depenedency to all INT tests

list(APPEND ARXML_LOG_CFG_FILES
       "${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/arxmlForLogCfg/generic_process_ExecutionManifest.arxml"
       "${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/arxmlForLogCfg/Machine_FS1.arxml"
       "${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/arxmlForLogCfg/Example_SWCL.arxml")

add_vrte_flatcfg_config(common_log_flatcfg
    ARXMLS
        ${ARXML_LOG_CFG_FILES}
    GEN_DIR
        ${CMAKE_BINARY_DIR}/tests/common/flatcfg
    FC
        log_swcl
)
