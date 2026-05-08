.. _ECU State Machine On_Sleep State:

`ECU State Machine On_Sleep State`
------------------------------------
The following chapter describes all requirements for `ECU State Machine On_Sleep state`.

.. req-sw:: State Machine
   :id: REQ_SW_BSW_STM_ON_SLEEP_01
   :da_feature_name: FEATURE_SYSTEM_STM
   :da_safety_integrity: QM
   :derives: CB_721438
   :da_general_comment:
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Enter into running state and trigger sleep state then verify QNX BSW Applications are Terminated.
   :da_cfr_index: Low
   :da_test_platform:
   :da_req_category: REQ

   MCU STM component shall trigger shutdown preparation on MPU BSW via provided interface when sleep is triggered in ON_RUNNING state in KL30 system.

.. req-sw:: State Machine
   :id: REQ_SW_BSW_STM_ON_SLEEP_02
   :da_feature_name: FEATURE_SYSTEM_STM
   :da_safety_integrity: QM
   :derives: CB_721438
   :da_general_comment:
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Enter into sleep state and verify all non-volatile data is stored as expected.
   :da_cfr_index: Low
   :da_test_platform:
   :da_req_category: REQ

   BSW STM component shall trigger the storage of all non-volatile data during shutdown trigger.