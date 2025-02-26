Qualification Tests
===================

Test strategy
*************

- The artifacts to be tested are:
   - Execution Management daemon
   - Execution Management ExecClient library
   - Execution Management StateClient library
   - (as long as it still exists) ExMConfig library -> lowest prio (PI-4).

- The Execution Management QTs shall test the implemented AUTOSAR SWS requirements and the XAAP internal requirements.

- General idea for testing:
   - For each QT:
      1. The Execution Management configuration location for the current QT has to be passed to the Execution Management via the ECUCFG_ENV_VAR_ROOTFOLDER.
      2. The Execution Management daemon shall be started (e.g. external script).
      3. The QT logic shall be performed

         - e.g.
            - processes are started/stopped by the Execution Management
            - the process itself performs some tests or
            - a control process monitors/verifies the behaviour of the other processes and performs the tests
            - for each required FunctionGroup state transition, the StateClient API has to be used
      4. At the end, the state transitions to FunctionGroup_X::Off and MachineFG::Shutdown have to be called
         - this is mandatory in order to stop all processes.
      5. The script that started the Execution Management daemon, shall kill it.
         - all processes are stopped now.

- For performance reasons in the pipeline:
   - all QTs which can be run together (current assumption: all), shall run sequentially without restarting the Qemu.

   1. start Qemu (Linux or QNX)
   2.  run all QTs
        - all reports, files and configuration are located in QT specific directories
        - at the end of each QT, all processes started by the QT are stopped.
   3. stop Qemu

Common models and configuration
*******************************

.. toctree::
   :maxdepth: 1

   common_models/generic_platform/generic_platform_case.rst
   common_models/minimal_platform/minimal_platform_case.rst
   common_models/qt_deployment.rst
   common_models/dummy_ExMConfig.rst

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

   090001_ExM_PHM_API_QT/docs/PHM_API_QT.rst
   090002_ExM_PHM_API_overflow_QT/docs/PHM_API_overflow_QT.rst
   090003_ExM_IProcStateCl_mp_QT/docs/IProcStateCl_QT.rst
   090004_ExM_IProcDataBaseCl_mp_QT/docs/IProcDataBaseCl_QT.rst
   090005_ExM_POSIXStruct_mp_QT/docs/POSIXStruct_QT.rst
   090006_ExM_CleanProcessDatabase_QT/docs/CleanProcessDatabase_QT.rst

Process Management
*************************************

.. toctree::
   :maxdepth: 1

   090010_ExM_executable_path_configuration_QT/docs/executable_path_configuration.rst

Logging
*************************************

.. toctree::
   :maxdepth: 1

   090020_ExM_internal_logging_QT/docs/internal_logging_QT.rst

Binary Tests
============

.. toctree::
   :maxdepth: 1

   ExM_process_scheduling_QT/docs/ExM_process_scheduling_QT.rst
   ExM_supplementary_groups_QT/docs/ExM_supplementary_groups_QT.rst
   ExM_abilities_QT/docs/ExM_abilities_QT.rst
   ExM_config_plausibility_check_QT/docs/ExM_config_plausibility_check_QT.rst
   ExM_cpu_runmask_qnx_QT/docs/ExM_cpu_runmask_qnx_QT.rst
   ExM_cwd_QT/docs/ExM_cwd_QT.rst
   ExM_ecucfg_no_codegen_QT/docs/ExM_ecucfg_no_codegen_QT.rst
   ExM_em_NO_scheduling_QT/docs/ExM_em_NO_scheduling_QT.rst
   ExM_exec_client_ext_QT/docs/ExM_exec_client_ext_QT.rst
   ExM_exec_client_r2011_QT/docs/ExM_exec_client_r2011_QT.rst
   ExM_fd_inheritance_QT/docs/ExM_fd_inheritance_QT.rst
   ExM_fd_lock_QT/docs/ExM_fd_lock_QT.rst
   ExM_fg_limits_QT/docs/ExM_fg_limits_QT.rst
   ExM_fg_transition_QT/docs/ExM_fg_transition_QT.rst
   ExM_int_arg_env_QT/docs/ExM_int_arg_env_QT.rst
   ExM_internal_error_reporting_QT/docs/ExM_internal_error_reporting_QT.rst
   ExM_library_check_QT/docs/ExM_library_check_QT.rst
   ExM_no_sm_QT/docs/ExM_no_sm_QT.rst
   ExM_non_reporting_dependency_QT/docs/ExM_non_reporting_dependency_QT.rst
   ExM_process_dependencies_QT/docs/ExM_process_dependencies_QT.rst
   ExM_process_limits_QT/docs/ExM_process_limits_QT.rst
   ExM_process_termination_QT/docs/ExM_process_termination_QT.rst
   ExM_process_timeout_QT/docs/ExM_process_timeout_QT.rst
   ExM_resourcegroup_mgmt_QT/docs/ExM_resourcegroup_mgmt_QT.rst
   ExM_sig_stop_cont_QT/docs/ExM_sig_stop_cont_QT.rst
   ExM_standalone_QT/docs/ExM_standalone_QT.rst
   ExM_state_client_r2011_QT/docs/ExM_state_client_r2011_QT.rst
   ExM_state_client_vrte_QT/docs/ExM_state_client_vrte_QT.rst
   ExM_threadclient_QT/docs/ExM_threadclient_QT.rst
   ExM_uid_gid_QT/docs/ExM_uid_gid_QT.rst


   ExM_basic_state_manager_QT/docs/ExM_basic_state_manager_QT.rst
   ExM_em_scheduling_QT/docs/ExM_em_scheduling_QT.rst
   ExM_func_group_QT/docs/ExM_func_group_QT.rst
   ExM_on_utility_QT/docs/ExM_on_utility_QT.rst
   ExM_ucm_trigger_QT/docs/ExM_ucm_trigger_QT.rst
   ExM_check_processdependency_error_QT/docs/ExM_check_processdependencies_QT.rst
