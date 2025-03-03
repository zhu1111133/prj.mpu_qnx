.. test_spec:: validates_that_state_machine_manager_handles_errors
   :id: TS_BINARY_STATEMACHINE_ERROR_RECOVERY_PHM
   :status: accepted
   :tags: test_req_based
   :tests: SB_EXE_STM, SWS_SM_00601, SWS_SM_00602,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHMRECOVERYACTION

   **Test Design**
      
      This test verifies that when PHM sends an error to the STM, the SMM will react by identifying the error code and starting the transition
      to the selected state for the error 
      

   **Test Details**

      - Test setup

      .. literalinclude:: /tests/Readme.md

      .. uml:: diagrams/sequence/smm_recoveryaction.puml

.. test_spec:: validates_that_state_machine_manager_handles_errors_for_any_case
   :id: TS_BINARY_STATEMACHINE_ERROR_RECOVERY_ANY
   :status: accepted
   :tags: test_req_based
   :tests: SB_EXE_STM, SWS_SM_00601, SWS_SM_00602,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHMRECOVERYACTION
      
   **Test Design**
      
      This test verifies that when PHM sends an error to the STM, the SMM will react by going into the ANY case since the error is not defined in the lookup table
      for the state machine which contains the impacted FG. Thus the next state will be taken from the ANY case.
      

   **Test Details**

      - Test setup

      .. literalinclude:: /tests/Readme.md

      .. uml:: diagrams/sequence/smm_recoveryaction.puml


.. test_spec:: validates_that_state_machine_manager_handles_errors_from_request
   :id: TS_BINARY_STATEMACHINE_ERROR_RECOVERY_EXM
   :status: accepted
   :tags: test_req_based
   :tests: SB_EXE_STM, SWS_SM_00601, SWS_SM_00602, SWS_SM_00650,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_PHMRECOVERYACTION
      
   **Test Design**
      
      This test verifies that when EXM sends an error to the STM, the SMM will react by identifying which FG is affected 
      and taking the next state from the error table of the state machine that contains this FG.
      The requester will get the kTransitionFailed status from the request that they did. Then recovery is undergoing.
      

   **Test Details**

      - Test setup

      .. literalinclude:: /tests/Readme.md

      .. uml:: diagrams/sequence/smm_exm_errorcode.puml


.. test_spec:: validates_that_state_machine_manager_handles_new_requests_during_error_recovery
   :id: TS_BINARY_STATEMACHINE_ERROR_RECOVERY_NEW_TRANSITION
   :status: accepted
   :tags: test_req_based
   :tests: SB_EXE_STM, SWS_SM_00605, SWS_SM_00650

   **Test Design**
      
      This test verifies that during an error recovery, if another request comes for the state machine that request will be canceled with 
      the kRecoveryTransitionOngoing error. 
      

   **Test Details**

      - Test setup

      .. literalinclude:: /tests/Readme.md

      .. uml:: diagrams/sequence/smm_recoveryaction.puml