.. _ECU State Machine Init State:

`ECU State Machine Init State`
-------------------------------
The following chapter describes all requirements for `ECU State Machine Init State`.

.. req-sw:: State Machine
   :id: REQ_SW_BSW_STM_ON_INIT_01
   :da_feature_name: FEATURE_SYSTEM_STM
   :da_safety_integrity: QM
   :derives: CB_721379, CB_721381
   :da_general_comment:
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: verify BSW STM sends ON_RUNNING state after QNX BSW is up.
   :da_cfr_index: Low
   :da_test_platform:
   :da_req_category: REQ

   BSW STM component shall transition to ON_RUNNING once below conditions are satisfied during startup.

   Conditions:
   1. QNX bootup on uP
   2. Initialization of BSW Components.
