#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Dummy SW Cluster ARXML, because we have only a single cluster in the tests
set(SW_CLUSTER_DUMMY_ARXML ${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/AP_SWCL.arxml PARENT_SCOPE)

# Legacy code for pete (keep until pytatoo supports developer use cases more efficiently)
set(TESTING_RUNNER_CMD python3 "${CMAKE_SOURCE_DIR}/tools/pete/pete_com/main.py" -m ${CMAKE_SOURCE_DIR}/tests/common/cfg/machines_qemu_qnx_standalone.json CACHE INTERNAL "")
configure_file(cfg/bt_common_files.json.in bt_common_files.json @ONLY)
set(BT_COMMON_FILE ${CMAKE_BINARY_DIR}/tests/common/bt_common_files.json CACHE INTERNAL "")
set(FLAT_CFG_PATH "/opt/vrte/rb-com/etc/flat-cfg/" CACHE INTERNAL "")
set(FLAT_CFG_NAME "com__SWCL_1_flatcfg.bin" CACHE INTERNAL "")

add_subdirectory(iox_ac3log_adapter)
add_subdirectory(fake_ut)
add_subdirectory(test_controller)

# Library with test-related components, that can be shared throughout different tests (e.g. mock classes)
add_library(com_test_common OBJECT
    Globals.cpp
)

# Include directories
target_include_directories(com_test_common
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

target_link_libraries(com_test_common PUBLIC
    GTest::gmock_main
)

# Dependent libraries & lib includes, needed for the mocks
target_include_directories(com_test_common INTERFACE
    $<TARGET_PROPERTY:serializer,INTERFACE_INCLUDE_DIRECTORIES>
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
        log
)
