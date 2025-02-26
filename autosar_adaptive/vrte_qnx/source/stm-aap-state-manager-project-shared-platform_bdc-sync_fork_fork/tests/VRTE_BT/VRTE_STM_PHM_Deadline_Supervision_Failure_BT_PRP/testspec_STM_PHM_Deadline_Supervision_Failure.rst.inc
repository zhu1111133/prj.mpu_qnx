.. test_spec:: deadline_supervision_failure
   :id: TS_BINARY_DEADLINE_SUPERVISION_FAILURE
   :status: accepted
   :tags: test_req_based
   :tests: SWS_SM_EXT_00055,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHM_REPORTER,
           SB_EXE_STM

**Test Design**

      | This test checks if startup of StateManagement is covered by Deadline monitoring
      | StateManagement starts and registers FunctionGroups to DiagnosticMonitor
      | Expected result: DiagnosticMonitor receives and accepts all registered FunctionGroups

   **Test Details**

   .. uml::

      box StateManagement #LightBlue
      participant STM order 1
      participant PHM_ReportCheckpoint_IF order 2
      end box
      participant PHMMock order 3

      group Test execution
      PHM_ReportCheckpoint_IF -[#Black]> STM : registeratEH
      STM -[#Black]> PHM_ReportCheckpoint_IF:  se0_stm_main::Checkpoints::se0_stm_main_start
      PHM_ReportCheckpoint_IF -[#Black]> PHMMock :  se0_stm_main::Checkpoints::se0_stm_main_start
      STM -[#Black]> PHM_ReportCheckpoint_IF:  se0_stm_main::Checkpoints::se0_stm_main_final
      PHM_ReportCheckpoint_IF -[#Black]> PHMMock :  se0_stm_main::Checkpoints::se0_stm_main_final
      PHMMock -[#Black]> PHMMock : measure time between Checkpoints
      STM -[#Black]> STM: 'StartupFinished Reached'
      end group
