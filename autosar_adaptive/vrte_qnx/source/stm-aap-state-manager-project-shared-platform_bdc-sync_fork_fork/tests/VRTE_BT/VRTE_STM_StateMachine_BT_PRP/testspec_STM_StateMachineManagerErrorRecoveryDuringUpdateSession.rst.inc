.. test_spec:: error_recovery_skips_for_prepare_update
   :id: TS_BINARY_STATEMACHINE_PREPARE_UPDATE_FAILURE_ERROR_RECOVERY
   :status: accepted
   :tags: test_req_based
   :tests: SB_EXE_STM, 
           SWS_SM_00635, 
           PUB_ARA_STM_PREPAREUPDATE

   **Test Design**
      
      This test verifies that when there is a request from UCM for PrepareUpdate and it fails, the SMM will react by skipping 
      the recovery actions and sending the error to UCM.
      

   **Test Details**

      - Test setup

      .. literalinclude:: /tests/Readme.md

      .. uml:: diagrams/sequence/ucm_prepareupdate_preparerollback_part1.puml

      .. uml:: diagrams/sequence/ucm_prepareupdate_preparerollback_part2.puml

.. test_spec:: error_recovery_skips_for_verify_update
   :id: TS_BINARY_STATEMACHINE_VERIFY_UPDATE_FAILURE_ERROR_RECOVERY
   :status: accepted
   :tags: test_req_based
   :tests: SB_EXE_STM,  SWS_SM_00639
      
   **Test Design**
      
      This test verifies that when there is a request from UCM for VerifyUpdate and it fails, the SMM will react by skipping 
      the recovery actions and sending the error to UCM.
      

   **Test Details**

      - Test setup

      .. literalinclude:: /tests/Readme.md

      .. uml:: diagrams/sequence/ucm_verifyupdate_part1.puml

      .. uml:: diagrams/sequence/ucm_verifyupdate_part2.puml


.. test_spec:: error_recovery_skips_for_prepare_rollback
   :id: TS_BINARY_STATEMACHINE_PREPARE_ROLLBACK_FAILURE_ERROR_RECOVERY
   :status: accepted
   :tags: test_req_based
   :tests: SB_EXE_STM, SWS_SM_00644
      
   **Test Design**
      This test verifies that when there is a request from UCM for PrepareRollback and it fails, the SMM will react by skipping 
      the recovery actions and sending the error to UCM.
      

   **Test Details**

      - Test setup

      .. literalinclude:: /tests/Readme.md

      .. uml:: diagrams/sequence/ucm_prepareupdate_preparerollback_part1.puml

      .. uml:: diagrams/sequence/ucm_prepareupdate_preparerollback_part2.puml
