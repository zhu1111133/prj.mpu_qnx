.. _ECU State Machine On_Running State:

`ECU State Machine On_Running State`
------------------------------------
The following chapter describes all requirements for `ECU State Machine On_Running state`.

.. req-sw:: State Machine
   :id: REQ_SW_BSW_STM_ON_RUNNING_01
   :da_feature_name: FEATURE_SYSTEM_STM
   :da_safety_integrity: QM
   :derives: CB_721438
   :da_general_comment:
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Enter into running state and trigger sleep state then verify STM state.
   :da_cfr_index: Low
   :da_test_platform:
   :da_req_category: REQ

   STM component shall transition to SLEEP state when sleep is triggered in ON_RUNNING state in KL30 system.


.. req-sw:: State Machine
   :id: REQ_SW_BSW_STM_ON_RUNNING_02
   :da_feature_name: FEATURE_SYSTEM_STM
   :da_safety_integrity: QM
   :derives: CB_721449
   :da_general_comment:
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Enter into running state and verify download of new software over OTA is allowed.
   :da_cfr_index: Low
   :da_test_platform:
   :da_req_category: REQ

   STM component shall allow the download of new software over-the-air(OTA) in ON_RUNNING state.

.. req-sw:: State Machine
   :id: REQ_SW_BSW_STM_ON_RUNNING_03
   :da_feature_name: FEATURE_SYSTEM_STM
   :da_safety_integrity: QM
   :derives: CB_721379, CB_721381
   :da_general_comment:
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Enter into running state and verify QNX BSW applications are running as expected.
   :da_cfr_index: Low
   :da_test_platform:
   :da_req_category: REQ

   BSW STM component shall run QNX BSW Applications in ON_RUNNING state.
