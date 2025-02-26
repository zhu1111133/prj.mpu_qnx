function (COMPONENT_TEST_SETTINGS EXE_NAME_ARG)
    add_dependencies(ct ${EXE_NAME_ARG})
    # Do standard linking and includes
    SET_STD_INCLUDES_AND_LINKING(${EXE_NAME_ARG})
endfunction()

# Set the "_CT" suffix for any executable
set(CMAKE_EXECUTABLE_SUFFIX "_CT") 

# Name of test-runner application
set(MAIN_TEST_EXE "_main_test_exe")

# Find log-ecucfg-adaptor to get LOG ecucfgdsl location path
find_package(log-cfg-adaptor REQUIRED)
if(LOG_CFG_ADAPTOR_FOUND)
   message(STATUS "log-cfg-adaptor found")
else()
   message(FATAL_ERROR "log-cfg-adaptor not found")
endif()

########################################################

if("${TEST_NAME}" STREQUAL "")
    add_subdirectory("CT_network_management")
    add_subdirectory("CT_states")
    add_subdirectory("CT_nm_message")
    add_subdirectory("CT_udp")
    add_subdirectory("CT_logging")
else()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${TEST_NAME}")
        add_subdirectory(${TEST_NAME})
    endif()
endif()
