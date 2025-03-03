# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

# Set install folder for unit test
set(INSTALL_FOLDER_BASE "tests/VRTE_QT")

# Add a custom target for all QTs
set(CURRENT_TEST_TYPE VRTE_QT)

add_custom_target(${CURRENT_TEST_TYPE})

# Pilot QT 2.0
if(${QTs20} MATCHES "TRUE")
    add_subdirectory("common_models")

    # add_subdirectory("070010_ExM_process_restrictions_QT") # Not implemented yet...
    add_subdirectory("070020_ExM_execution_states_QT")
    add_subdirectory("070021_ExM_exec_states_QT")
    add_subdirectory("070030_ExM_process_states_QT")
    add_subdirectory("070031_ExM_process_state_transitions_behavior_QT")
    add_subdirectory("070032_ExM_termination_timeout_QT")

    add_subdirectory("070033_ExM_process_startup_timeout_QT")
    add_subdirectory("070034_ExM_process_startup_timeout_restart_QT")
    add_subdirectory("070040_ExM_env_var_QT")

    # (converted to ARALOG) add_subdirectory("070050_ExM_limits_control_QT") # -> commented until the feature 28900 will be implemented
    # add_subdirectory("070060_ExM_state_management_more_than_one_fg_QT") # implementation done, but blocked by PWI 37409
    add_subdirectory("070061_ExM_state_management_unexpected_termination_QT")
    add_subdirectory("070062_ExM_state_management_machinefg_off_QT")
    add_subdirectory("070063_ExM_stateclient_usage_restriction_QT") # QT ready. PWI 41390 will fix the commented part (SetState and GetExecutionError)
    add_subdirectory("070064_ExM_stm_SWS_EM_02314_QT") # QT ready. Extension planned with process-dependency once PWI 38835 is fixed".
    add_subdirectory("070065_ExM_machine_configuration_QT")
    add_subdirectory("070066_ExM_startup_machine_state_QT")
    add_subdirectory("070067_ExM_startup_machine_state_error_QT")
    add_subdirectory("070070_ExM_process_argument_QT")
    add_subdirectory("070080_ExM_scheduling_policy_QT")

    # add_subdirectory("070081_ExM_scheduling_priority_QT") # QT ready, but blocked by PWI 42678
    add_subdirectory("070082_ExM_maximum_system_memory_usage_QT")
    add_subdirectory("070083_ExM_maximum_heap_QT")
    add_subdirectory("070084_ExM_cpu_memory_usage_QT")
    add_subdirectory("071001_ExM_process_dependency_error_QT")
    add_subdirectory("071002_ExM_startup_terminating_sequence_QT")
    add_subdirectory("080001_ExM_exec_client_header_mp_QT")
    add_subdirectory("080002_ExM_Mgmt_error_codes_mp_QT")
    add_subdirectory("080003_ExM_state_client_header_mp_QT")
    add_subdirectory("080004_ExM_ch8_error_codes_QT") # QT ready, but SWS 02323 and SWS 02326 are commented until PWI 36372 is solved
    add_subdirectory("080005_ExM_function_group_header_mp_QT")
    add_subdirectory("080006_ExM_function_group_state_header_mp_QT")
    add_subdirectory("080007_ExM_execution_error_event_header_mp_QT")
    add_subdirectory("080008_ExM_exec_error_domain_header_mp_QT")
    add_subdirectory("080009_ExM_state_client_header_mp_QT")
    add_subdirectory("080010_ExM_GetInitialMachineState_kGeneralError_QT")

    add_subdirectory("080011_ExM_GetInitialMachineState_kCancelled_QT")
    add_subdirectory("080012_ExM_error_handling_QT")

    # add_subdirectory("080013_ExM_GetInitialMachineState_kFailed_QT") # QT ready. The return value of GetInitialMachineState is different. PWI 42678 will fix it.
    add_subdirectory("090001_ExM_PHM_API_QT") # QT fails and is investigated in 45836 PWI
    add_subdirectory("090002_ExM_PHM_API_overflow_QT")
    add_subdirectory("090003_ExM_IProcStateCl_mp_QT")
    add_subdirectory("090004_ExM_IProcDataBaseCl_mp_QT")
    add_subdirectory("090005_ExM_POSIXStruct_mp_QT")

    # add_subdirectory("090006_ExM_CleanProcessDatabase_QT")
    add_subdirectory("090010_ExM_executable_path_configuration_QT")
    add_subdirectory("090020_ExM_internal_logging_QT")
    add_subdirectory("ExMConfigs")
endif()

if(${OLD_QTs} MATCHES "TRUE")
    # Do not build if code coverage is enabled
    if(NOT "${OPT_LEVEL}" STREQUAL "OPT_LEVEL_COVERAGE")
        if(${TARGET} STREQUAL "QNX")
            # add_subdirectory("ExM_abilities_QT")
            add_subdirectory("ExM_fd_inheritance_QT")
            add_subdirectory("ExM_supplementary_groups_QT")
            add_subdirectory("ExM_resourcegroup_mgmt_QT")
            add_subdirectory("ExM_library_check_QT")
        endif()

        add_subdirectory("ExM_basic_state_manager_QT")

        # add_subdirectory("ExM_check_processdependency_error_QT")
        add_subdirectory("ExM_config_plausibility_check_QT")
        add_subdirectory("ExM_cpu_runmask_qnx_QT")
        add_subdirectory("ExM_cwd_QT")

        # add_subdirectory("ExM_ecucfg_no_codegen_QT")
        add_subdirectory("ExM_em_NO_scheduling_QT")
        add_subdirectory("ExM_em_scheduling_QT")

        # add_subdirectory("ExM_exec_client_ext_QT")
        add_subdirectory("ExM_exec_client_r2011_QT")
        add_subdirectory("ExM_fd_lock_QT")

        # add_subdirectory("ExM_fg_limits_QT") # fails because of PWI 41322
        # add_subdirectory("ExM_fg_transition_QT") # fails because of PWI 41322
        # add_subdirectory("ExM_func_group_QT") # fails because of PWI 41322

        # add_subdirectory("ExM_int_arg_env_QT")
        # add_subdirectory("ExM_internal_error_reporting_QT") # fails because of PWI 41322
        add_subdirectory("ExM_no_sm_QT")
        add_subdirectory("ExM_non_reporting_dependency_QT")
        add_subdirectory("ExM_on_utility_QT")

        # add_subdirectory("ExM_process_dependencies_QT")
        # add_subdirectory("ExM_process_limits_QT")
        # add_subdirectory("ExM_process_scheduling_QT")
        # add_subdirectory("ExM_process_termination_QT") # fails because of PWI 41322
        add_subdirectory("ExM_sig_stop_cont_QT")

        # add_subdirectory("ExM_standalone_QT") # fails because of PWI 41322
        # add_subdirectory("ExM_state_client_vrte_QT") # fails because of PWI 41322
        add_subdirectory("ExM_threadclient_QT")
        add_subdirectory("ExM_uid_gid_QT")

        # add_subdirectory("ExM_state_client_r2011_QT")
        # add_subdirectory("ExM_process_timeout_QT") //This QT is not properly designed need to revisit. Pre-requiste following implementation need to be done first (https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/23483).
        if(${AR_VERSION} STREQUAL "R2111")
            # add_subdirectory("ExM_exec_client_r2111_QT")
            # add_subdirectory("ExM_state_client_r2111_QT")
            # add_subdirectory("ExM_ucm_trigger_QT")
        endif()

        # install ExMConfig libraries needed by the AUTOSAR QTs
        add_subdirectory("ExMConfigs")
    endif()
endif()
