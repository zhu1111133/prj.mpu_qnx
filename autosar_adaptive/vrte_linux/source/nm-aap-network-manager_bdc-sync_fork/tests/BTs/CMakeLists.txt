# Set the "_BT" suffix for any executable
set(CMAKE_EXECUTABLE_SUFFIX "_BT") 

# Name of test-runner application
set(MAIN_TEST_EXE "_main_test_exe")

# Find log-ecucfg-adaptor to get LOG ecucfgdsl location path
find_package(log-cfg-adaptor REQUIRED)
if(LOG_CFG_ADAPTOR_FOUND)
   message(STATUS "log-cfg-adaptor found")
else()
   message(FATAL_ERROR "log-cfg-adaptor not found")
endif()

# Declare target to generate generic log ecucfg used by all binaries using aralog
# In detail, we do the following:
# - Collect some default arxml files which contain the logger settings
# - Create a CMake target which is linked to these arxmls via add_vrte_ecucfg_config
# - Add a custom command to copy and rename this file depending on the actual target.
# - The target (common_log_flatcfg) is added as depenedency to all BT tests

list(APPEND ARXML_LOG_CFG_FILES
    "${CMAKE_SOURCE_DIR}/tests/common/arxmls/${ARA_HEADER}/arxmlForLogCfg/generic_process_ExecutionManifest.arxml"
    "${CMAKE_SOURCE_DIR}/tests/common/arxmls/${ARA_HEADER}/arxmlForLogCfg/Machine_FS1.arxml"
    "${CMAKE_SOURCE_DIR}/tests/common/arxmls/${ARA_HEADER}/arxmlForLogCfg/Example_SWCL.arxml")

add_vrte_flatcfg_config(common_log_flatcfg
    #VERBOSE
    ARXMLS
        ${ARXML_LOG_CFG_FILES}
    GEN_DIR
        ${CMAKE_BINARY_DIR}/tests/common/flatcfg
    FC
        log
)

########################################################

if("${TEST_NAME}" STREQUAL "")
    add_subdirectory("BT_NmSm")
    add_subdirectory("BT_NmMsg")
    add_subdirectory("BT_NmStartStop")
    add_subdirectory("BT_NmCnState")
    add_subdirectory("BT_NmCnStateImmediate")
    add_subdirectory("BT_NmSet")
    add_subdirectory("BT_NmSetFatal")
    add_subdirectory("BT_NmUnusual")
    add_subdirectory("BT_NmPerformance")
    #Enable only for long-run(for an hour) test
    #add_subdirectory("BT_NmPerformance_long")
else()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${TEST_NAME}")
        add_subdirectory(${TEST_NAME})
    endif()
endif()
