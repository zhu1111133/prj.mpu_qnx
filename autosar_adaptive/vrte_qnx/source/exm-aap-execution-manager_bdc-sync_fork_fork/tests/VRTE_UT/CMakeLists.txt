# Set install folder for unit test
set(INSTALL_FOLDER_BASE "share/tests/ut")

# Add a custom target for all UTs
set(CURRENT_TEST_TYPE VRTE_UT)
add_custom_target(${CURRENT_TEST_TYPE})

# workaround for error inside of find_package(ctchota) can't handle more than one usage call
# maybe find_package(ctchota) should be movied from /someip/tests/VRTE_UT/CMakeLists.txt to toplevel CMakeList.txt
# and include ctchota for every UT like for example in /ara_UT/tests/VRTE_UT/Method_UT/CMakeLists.txt
if(${DO_COVERAGE} MATCHES "ON")
    find_package(Coverage REQUIRED)
endif(${DO_COVERAGE} MATCHES "ON")

# Using -Og keeps the debug symbols and removes the "_FORTIFY_SOURCE" warnings
add_compile_options(-Og)

add_subdirectory("apl_apw_fgm_UT")
add_subdirectory("apl_UT")
add_subdirectory("apw_UT")
add_subdirectory("ara_exec_r2111_UT") # Test FAILS when executed
add_subdirectory("cfgldr_UT")

# add_subdirectory("config_loader_comp_UT") # deployment of arxml
add_subdirectory("configDriver_UT")
add_subdirectory("em_base_UT")
if(UCM_TRIGGER)
add_subdirectory("em_full_UT")
endif()
add_subdirectory("fds_UT")
add_subdirectory("fgclt_UT")
add_subdirectory("fgctrl_UT")
add_subdirectory("fgm_socket_UT")
add_subdirectory("fgm_UT")
add_subdirectory("flatbuffer_parser_UT")
add_subdirectory("functiongroupchecker_UT")
add_subdirectory("ldr_UT")
add_subdirectory("log_UT")
add_subdirectory("mfe_fgm_UT")
add_subdirectory("mfe_mockCfgLdr_UT")
add_subdirectory("mfe_UT")
add_subdirectory("msm_UT")
add_subdirectory("prd_base_UT")
add_subdirectory("psc_UT")
add_subdirectory("psn_UT")
add_subdirectory("rep_UT")
add_subdirectory("state_client_UT")
add_subdirectory("stclt_mock_promise_UT")
add_subdirectory("utils_numcores_UT")
add_subdirectory("utils_schedulingparameters_UT")
add_subdirectory("utils_pipcchannel_UT")
add_subdirectory("utils_UT")
add_subdirectory("ses_reporter_UT")
add_subdirectory("memory_pool_UT")

if(${TARGET} STREQUAL "Linux")
    add_subdirectory("prd_linux_UT")
endif()

if(${TARGET} STREQUAL "QNX")
    add_subdirectory("prd_qnx_UT")
    add_subdirectory("thclt_UT")
endif()

if(${DO_COVERAGE} MATCHES "ON")
    set(CTC_TARGETS_QNX_AND_COMMON)

    list(APPEND CTC_TARGETS_QNX_AND_COMMON "apl_apw_fgm_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "apl_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "apw_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "ara_exec_r2111_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "cfgldr_UT")

    list(APPEND CTC_TARGETS_QNX_AND_COMMON "configDriver_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "em_base_UT")
    if(UCM_TRIGGER)
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "em_full_UT")
    endif()
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "fds_UT")

    list(APPEND CTC_TARGETS_QNX_AND_COMMON "fgclt_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "fgctrl_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "fgm_socket_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "fgm_UT")

    list(APPEND CTC_TARGETS_QNX_AND_COMMON "flatbuffer_parser_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "functiongroupchecker_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "ldr_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "log_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "mfe_fgm_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "mfe_mockCfgLdr_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "mfe_UT")

    list(APPEND CTC_TARGETS_QNX_AND_COMMON "msm_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "prd_base_UT")

    # list(APPEND CTC_TARGETS_QNX_AND_COMMON "prd_linux_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "prd_qnx_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "psc_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "psn_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "rep_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "rep_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "state_client_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "stclt_mock_promise_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "ses_reporter_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "thclt_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "utils_numcores_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "utils_schedulingparameters_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "utils_pipcchannel_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "utils_UT")
    list(APPEND CTC_TARGETS_QNX_AND_COMMON "memory_pool_UT")

    coverage_instrument_targets(VERBOSE TARGETS "${CTC_TARGETS_QNX_AND_COMMON}")
endif(${DO_COVERAGE} MATCHES "ON")
