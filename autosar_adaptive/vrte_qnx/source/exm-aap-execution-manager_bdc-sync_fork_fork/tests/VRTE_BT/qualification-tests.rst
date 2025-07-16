Qualification Tests
===================

Test strategy
*************

- The artifacts to be tested are:
   - Execution Management daemon
   - Execution Management ExecClient library
   - Execution Management StateClient library
   - (as long as it still exists) ExMConfig library

- The Execution Management QTs shall test the implemented AUTOSAR SWS requirements and the xAAP internal requirements.

.. toctree::
   :maxdepth: 1

   docs/qt_deployment.rst
   docs/running_bt_qt.rst

Common models and configuration
*******************************

.. toctree::
   :maxdepth: 1

   common_models/generic_platform/generic_platform_case.rst
   common_models/minimal_platform/minimal_platform_case.rst
   ExMConfigs/default_config/docs/default_ExMConfig.rst
   ExMConfigs/qnx_security_policy/docs/ExMConfig_qnx_security_policy.rst
   ExMConfigs/qnx_security_policy_dummy/docs/ExMConfig_qnx_security_policy_dummy.rst
   ExMConfigs/round_robin_sched/docs/ExMConfig_round_robin_sched.rst
   ExMConfigs/fifo_sched/docs/ExMConfig_fifo_sched.rst
   ExMConfigs/other_sched/docs/ExMConfig_other_sched.rst


Execution Management Responsibilities
*************************************

.. toctree::
   :maxdepth: 1

   070010_ExM_process_restrictions_QT/docs/SWS_EM_01030_QT.rst


Process Lifecycle Management
*************************************

.. toctree::
   :maxdepth: 1

   070020_ExM_execution_states_QT/docs/SIGTERM_handling_QT.rst
   070021_ExM_exec_states_QT/docs/ExecutionState_ErrorCases_QT.rst
   070030_ExM_process_states_QT/docs/ProcessStates_QT.rst
   070031_ExM_process_state_transitions_behavior_QT/docs/process_state_transitions_behavior_QT.rst
   070032_ExM_termination_timeout_QT/docs/termination_timeout_QT.rst
   070033_ExM_process_startup_timeout_QT/docs/process_startup_timeout_QT.rst
   070034_ExM_process_startup_timeout_restart_QT/docs/process_startup_timeout_restart_QT.rst
   070035_ExM_unexpectedly_terminated_process_QT/docs/unexpectedly_terminated_process_QT.rst

Environment Variables
*************************************

.. toctree::
   :maxdepth: 1

   070040_ExM_env_var_QT/docs/ExM_env_var_QT.rst


Resource Configuration
*************************************

.. toctree::
   :maxdepth: 1

   070050_ExM_limits_control_QT/docs/Limits_Control_QT.rst

State management
*************************************
.. toctree::
   :maxdepth: 1

   070060_ExM_state_management_more_than_one_fg_QT/docs/state_management_more_than_one_fg_QT.rst
   070061_ExM_state_management_unexpected_termination_QT/docs/state_management_unexpected_termination_QT.rst
   070062_ExM_state_management_machinefg_off_QT/docs/state_management_machinefg_off_QT.rst
   070063_ExM_stateclient_usage_restriction_QT/docs/stateclient_usage_restriction_QT.rst
   070064_ExM_stm_SWS_EM_02314_QT/docs/070064_ExM_stm_SWS_EM_02314_QT.rst
   070065_ExM_machine_configuration_QT/docs/MachineConfiguration_QT.rst
   070066_ExM_startup_machine_state_QT/docs/startup_machine_state.rst
   070067_ExM_startup_machine_state_error_QT/docs/startup_machine_state_error.rst
   070068_ExM_state_management_parallel_set_state_QT/docs/state_management_parllel_set_state.rst
   070069_ExM_state_management_parallel_GetExecutionError_QT/docs/state_management_parallel_GetExecutionError.rst
   070071_ExM_state_management_parallel_frequently_set_state_QT/docs/state_management_parallel_frequently_set_state_QT.rst
   080009_ExM_state_client_header_mp_QT/docs/state_client_header_mp_QT.rst

Arguments
*************************************

.. toctree::
   :maxdepth: 1

   070070_ExM_process_argument_QT/docs/070070_ExM_process_argument_QT.rst

Resource Configuration
*************************************

.. toctree::
   :maxdepth: 1

   070080_ExM_scheduling_policy_QT/docs/scheduling_policy.rst
   070081_ExM_scheduling_priority_QT/docs/scheduling_priority.rst
   070082_ExM_maximum_system_memory_usage_QT/docs/maximum_system_memory_usage_QT.rst
   070083_ExM_maximum_heap_QT/docs/maximum_heap_QT.rst
   070084_ExM_cpu_memory_usage_QT/docs/cpu_memory_usage_QT.rst
   070085_ExM_core_affinity_shall_run_on_QT/docs/core_affinity_shall_run_on_QT.rst

Execution dependency
*************************************

.. toctree::
   :maxdepth: 1

   071001_ExM_process_dependency_error_QT/docs/ExM_process_dependency_error.rst
   071002_ExM_startup_terminating_sequence_QT/docs/startup_terminating_sequence_QT.rst

ExecutionClient header
*************************************

.. toctree::
   :maxdepth: 1

   080001_ExM_exec_client_header_mp_QT/docs/execution_client_header_mp_QT.rst
   080002_ExM_Mgmt_error_codes_mp_QT/docs/execution_client_header_mp_QT.rst
   080003_ExM_state_client_header_mp_QT/docs/state_client_header_mp_QT.rst
   080007_ExM_execution_error_event_header_mp_QT/docs/execution_error_event_header_mp_QT.rst
   080010_ExM_GetInitialMachineState_kGeneralError_QT/docs/GetInitialMachineState_kGeneralError_QT.rst
   080011_ExM_GetInitialMachineState_kCancelled_QT/docs/GetInitialMachineState_kCancelled_QT.rst
   080013_ExM_GetInitialMachineState_kFailed_QT/docs/GetInitialMachineState_kFailed_QT.rst

Execution State Error Handling
******************************************

.. toctree::
   :maxdepth: 1

   080004_ExM_ch8_error_codes_QT/docs/ExM_ch8_error_codes_QT.rst
   080008_ExM_exec_error_domain_header_mp_QT/docs/exec_error_domain_header_mp_QT.rst
   080012_ExM_error_handling_QT/docs/ExM_error_handling_QT.rst

FunctionGroup header
*************************************

.. toctree::
   :maxdepth: 1

   080005_ExM_function_group_header_mp_QT/docs/function_group_header_mp_QT.rst
   080006_ExM_function_group_state_header_mp_QT/docs/function_group_state_header_mp_QT.rst

Alive Supervision API
*************************************

.. toctree::
   :maxdepth: 1

   080014_ExM_PSCErrorCodes_header_QT/docs/ProcessStateClientErrorCodes_header_mp_QT.rst
   090001_ExM_PHM_API_QT/docs/PHM_API_QT.rst
   090002_ExM_PHM_API_overflow_QT/docs/PHM_API_overflow_QT.rst
   090003_ExM_IProcStateCl_mp_QT/docs/IProcStateCl_QT.rst
   090004_ExM_IProcDataBaseCl_mp_QT/docs/IProcDataBaseCl_QT.rst
   090005_ExM_POSIXStruct_mp_QT/docs/POSIXStruct_QT.rst
   090006_ExM_CleanProcessDatabase_QT/docs/CleanProcessDatabase_QT.rst
   090007_ExM_alive_supervision_QT/docs/alive_supervision_QT.rst
   090008_ExM_default_max_polling_time_QT/docs/default_max_polling_time_QT.rst
   090009_ExM_OS_Interactions_QT/docs/OS_Interactions_QT.rst
   090013_EXM_UCM_rollback_fail_QT/docs/UCM_rollback_fail_QT.rst
   090014_ExM_stm_no_comm_QT/docs/STM_No_Comm_QT.rst
   090015_ExM_stm_no_startup_QT/docs/STM_No_Startup_QT.rst
   090016_ExM_stm_startup_timeout_QT/docs/STM_Startup_Timeout_QT.rst

Process Management
*************************************

.. toctree::
   :maxdepth: 1

   090010_ExM_executable_path_configuration_QT/docs/executable_path_configuration.rst
   090011_EXM_reload_process_config_QT/docs/reload_process_config_QT.rst
   090012_EXM_reload_fg_config_QT/docs/reload_fg_config_QT.rst

Logging
*************************************

.. toctree::
   :maxdepth: 1

   090020_ExM_internal_logging_QT/docs/internal_logging_QT.rst

Secure process start
*************************************

.. toctree::
   :maxdepth: 1

   090030_EXM_QNX_security_policy_QT/docs/QNX_security_policy_QT.rst
   090031_ExM_uid_gid_configuration_QT/docs/uid_gid_configuration.rst  
   090033_ExM_sgid_configuration_QT/docs/sgid_configuration.rst 

Thread Client
*************************************

.. toctree::
   :maxdepth: 1

   090040_ExM_thread_client_QT/docs/thread_client.rst

Process scheduling
*************************************

.. toctree::
   :maxdepth: 1

   090050_ExM_default_scheduling_config_QT/docs/default_scheduling_config_QT.rst

Execution manager scheduling configuration
******************************************

.. toctree::
   :maxdepth: 1

   090051_ExM_exm_daemon_scheduling_rr_QT/docs/exm_daemon_scheduling_rr.rst
   090052_ExM_exm_daemon_scheduling_fifo_QT/docs/exm_daemon_scheduling_fifo.rst
   090053_ExM_exm_daemon_scheduling_other_QT/docs/exm_daemon_scheduling_other.rst

Execution manager availability
*************************************

.. toctree::
   :maxdepth: 1

   090060_ExM_signal_handling_QT/docs/signal_handling.rst

Non functional specification
*************************************

.. toctree::
   :maxdepth: 1

   090070_EXM_limit_max_processes_QT/docs/limit_max_processes.rst
   090071_ExM_max_parallel_setState_QT/docs/max_parallel_setState.rst
   090072_EXM_max_arg_env_fgs_QT/docs/max_arg_env_fgs.rst
   090073_EXM_max_dependency_resolver_QT/docs/max_dependency_resolver.rst
   090074_EXM_QNX_max_security_policy_QT/docs/QNX_max_security_policy_QT.rst
   090075_EXM_max_arg_env_size_QT/docs/max_arg_env_size.rst
   090090_ExM_maximum_length_arpath_QT/docs/maximum_length_arpath_QT.rst

Configuration for Exceed max limit
*************************************

.. toctree::
   :maxdepth: 1

   090080_EXM_exceed_max_dependency_QT/docs/exceed_max_dependency.rst
   090081_EXM_exceed_max_arg_QT/docs/exceed_max_arg.rst
   090082_EXM_exceed_max_env_QT/docs/exceed_max_env.rst
   090083_EXM_exceed_max_functiongroup_state_QT/docs/exceed_max_fgs.rst
   090084_ExM_exceed_max_functiongroup_QT/docs/exceed_max_fgs.rst
   090085_ExM_exceed_max_process_QT/docs/exceed_max_process.rst
   090086_EXM_exceed_max_sgid_QT/docs/exceed_max_sgid.rst
   090087_EXM_exceed_max_secpolname_QT/docs/exceed_max_seqpol.rst
   090088_ExM_exceed_max_argenvlength_QT/docs/exceed_max_arg.rst
   090089_EXM_exceed_max_resolver_QT/docs/exceed_max_resolver.rst
   090091_ExM_exceed_max_startup_config_QT/docs/exceed_max_startup_config_QT.rst
   090092_ExM_exceed_max_modeDeclarations_arpath_QT/docs/exceed_max_modeDeclarations_arpath.rst
   090093_ExM_exceed_max_process_arpath_QT/docs/exceed_max_process_arpath_QT.rst
