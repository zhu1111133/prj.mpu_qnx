# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

# Set install folder for unit test
set(INSTALL_FOLDER_BASE "tests/VRTE_BT")

# Add a custom target for all QTs
set(CURRENT_TEST_TYPE VRTE_BT)

add_custom_target(${CURRENT_TEST_TYPE})

if(NOT DEFINED ucms-platform-if_FOUND)
  find_package(ucms-platform-if CONFIG REQUIRED)
endif(NOT DEFINED ucms-platform-if_FOUND)

# gather all DSL files in one place before generating the configurations
make_directory(${CMAKE_CURRENT_SOURCE_DIR}/DSLs)
file(COPY ${CMAKE_SOURCE_DIR}/studioartifacts/dsls/EXM.ecucfgdsl DESTINATION ${CMAKE_CURRENT_SOURCE_DIR}/DSLs)
file(COPY ${LOG_CFG_ADAPTOR_SWCL_DSL} DESTINATION ${CMAKE_CURRENT_SOURCE_DIR}/DSLs)
file(COPY ${LOG_CFG_ADAPTOR_MACHINE_DSL} DESTINATION ${CMAKE_CURRENT_SOURCE_DIR}/DSLs)
file(COPY ${ARA_PHM_DSL_DIRS}/PHM.ecucfgdsl DESTINATION ${CMAKE_CURRENT_SOURCE_DIR}/DSLs)
file(COPY ${UCMS_PLATFORM_IF_DSL_UCMS_IPC} DESTINATION ${CMAKE_CURRENT_SOURCE_DIR}/DSLs)

# compile all the QTs
add_subdirectory("common_models")

add_subdirectory("070010_ExM_process_restrictions_QT")
add_subdirectory("070020_ExM_execution_states_QT")

add_subdirectory("070021_ExM_exec_states_QT")
add_subdirectory("070030_ExM_process_states_QT")
add_subdirectory("070031_ExM_process_state_transitions_behavior_QT")
add_subdirectory("070032_ExM_termination_timeout_QT")

add_subdirectory("070033_ExM_process_startup_timeout_QT")
add_subdirectory("070034_ExM_process_startup_timeout_restart_QT")
add_subdirectory("070035_ExM_unexpectedly_terminated_process_QT")
add_subdirectory("070040_ExM_env_var_QT")

add_subdirectory("070050_ExM_limits_control_QT")
add_subdirectory("070060_ExM_state_management_more_than_one_fg_QT")
add_subdirectory("070061_ExM_state_management_unexpected_termination_QT")
add_subdirectory("070062_ExM_state_management_machinefg_off_QT")
add_subdirectory("070063_ExM_stateclient_usage_restriction_QT")
add_subdirectory("070064_ExM_stm_SWS_EM_02314_QT")
add_subdirectory("070065_ExM_machine_configuration_QT")
add_subdirectory("070066_ExM_startup_machine_state_QT")
add_subdirectory("070067_ExM_startup_machine_state_error_QT")
add_subdirectory("070068_ExM_state_management_parallel_set_state_QT")
add_subdirectory("070069_ExM_state_management_parallel_GetExecutionError_QT")
add_subdirectory("070070_ExM_process_argument_QT")
add_subdirectory("070071_ExM_state_management_parallel_frequently_set_state_QT")
add_subdirectory("070080_ExM_scheduling_policy_QT")

add_subdirectory("070081_ExM_scheduling_priority_QT")
add_subdirectory("070082_ExM_maximum_system_memory_usage_QT")
add_subdirectory("070083_ExM_maximum_heap_QT")
add_subdirectory("070084_ExM_cpu_memory_usage_QT")
add_subdirectory("070085_ExM_core_affinity_shall_run_on_QT")
add_subdirectory("071001_ExM_process_dependency_error_QT")
add_subdirectory("071002_ExM_startup_terminating_sequence_QT")
add_subdirectory("080001_ExM_exec_client_header_mp_QT")
add_subdirectory("080002_ExM_Mgmt_error_codes_mp_QT")
add_subdirectory("080003_ExM_state_client_header_mp_QT")

add_subdirectory("080004_ExM_ch8_error_codes_QT")
add_subdirectory("080005_ExM_function_group_header_mp_QT")
add_subdirectory("080006_ExM_function_group_state_header_mp_QT")
add_subdirectory("080007_ExM_execution_error_event_header_mp_QT")
add_subdirectory("080008_ExM_exec_error_domain_header_mp_QT")
add_subdirectory("080009_ExM_state_client_header_mp_QT")
add_subdirectory("080010_ExM_GetInitialMachineState_kGeneralError_QT")

add_subdirectory("080011_ExM_GetInitialMachineState_kCancelled_QT")
add_subdirectory("080012_ExM_error_handling_QT")

add_subdirectory("080013_ExM_GetInitialMachineState_kFailed_QT")
add_subdirectory("080014_ExM_PSCErrorCodes_header_QT")
add_subdirectory("090001_ExM_PHM_API_QT")
add_subdirectory("090002_ExM_PHM_API_overflow_QT")
add_subdirectory("090003_ExM_IProcStateCl_mp_QT")
add_subdirectory("090004_ExM_IProcDataBaseCl_mp_QT")
add_subdirectory("090005_ExM_POSIXStruct_mp_QT")

add_subdirectory("090007_ExM_alive_supervision_QT")
add_subdirectory("090008_ExM_default_max_polling_time_QT")
add_subdirectory("090009_ExM_OS_Interactions_QT")
add_subdirectory("090010_ExM_executable_path_configuration_QT")
add_subdirectory("090014_ExM_stm_no_comm_QT")
add_subdirectory("090015_ExM_stm_no_startup_QT")
add_subdirectory("090016_ExM_stm_startup_timeout_QT")
add_subdirectory("090020_ExM_internal_logging_QT")
add_subdirectory("090031_ExM_uid_gid_configuration_QT")
add_subdirectory("090033_ExM_sgid_configuration_QT")
add_subdirectory("090040_ExM_thread_client_QT") # QT ready. If CPU affinity and Stack size are not specified, the return values of getThreadStackSize() and getThreadRunmask() are unexpected. PWI 52748 will fix it.
add_subdirectory("090050_ExM_default_scheduling_config_QT")
add_subdirectory("090051_ExM_exm_daemon_scheduling_rr_QT")
add_subdirectory("090052_ExM_exm_daemon_scheduling_fifo_QT")
add_subdirectory("090053_ExM_exm_daemon_scheduling_other_QT")
add_subdirectory("090060_ExM_signal_handling_QT")
add_subdirectory("090070_EXM_limit_max_processes_QT")

add_subdirectory("090071_ExM_max_parallel_setState_QT")
add_subdirectory("090072_EXM_max_arg_env_fgs_QT")
add_subdirectory("090073_EXM_max_dependency_resolver_QT")
add_subdirectory("090075_EXM_max_arg_env_size_QT")
add_subdirectory("090090_ExM_maximum_length_arpath_QT")

add_subdirectory("090080_EXM_exceed_max_dependency_QT")
add_subdirectory("090081_EXM_exceed_max_arg_QT")
add_subdirectory("090082_EXM_exceed_max_env_QT")
add_subdirectory("090083_EXM_exceed_max_functiongroup_state_QT")
add_subdirectory("090084_ExM_exceed_max_functiongroup_QT")
add_subdirectory("090085_ExM_exceed_max_process_QT")
add_subdirectory("090086_EXM_exceed_max_sgid_QT")
add_subdirectory("090088_ExM_exceed_max_argenvlength_QT")
add_subdirectory("090089_EXM_exceed_max_resolver_QT")
add_subdirectory("090091_ExM_exceed_max_startup_config_QT")
add_subdirectory("090092_ExM_exceed_max_modeDeclarations_arpath_QT")
add_subdirectory("090093_ExM_exceed_max_process_arpath_QT")

if(UCM_TRIGGER)
add_subdirectory("090006_ExM_CleanProcessDatabase_QT")
add_subdirectory("090011_EXM_reload_process_config_QT")
add_subdirectory("090012_EXM_reload_fg_config_QT")
add_subdirectory("090013_EXM_UCM_rollback_fail_QT")
endif()

if(${TARGET} STREQUAL "QNX")
  add_subdirectory("090030_EXM_QNX_security_policy_QT")
  add_subdirectory("090074_EXM_QNX_max_security_policy_QT")
  add_subdirectory("090087_EXM_exceed_max_secpolname_QT")
endif()

add_subdirectory("ExMConfigs")
add_subdirectory("dummy_libraries")
