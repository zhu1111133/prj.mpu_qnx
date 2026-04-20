.. _ota_ucm:

UCM Software Requirements
=================================

The following chapter describes all requirements for `ucm`.

.. req-sw:: Functionality of ucm - component of PkgFunctionManager
   :id: REQ_SW_FV_IF_OTA_UCM_01
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment:
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.

   The software shall provide PkgFunctionManager component which responsible to manage the internal function status inside ucm.

.. req-sw:: Functionality of ota - component of UcmProvider
   :id: REQ_SW_FV_IF_OTA_UCM_02
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment:
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.

   The software shall provide UcmProvider component which responsible to receive and parse the ota package from ucmm.

.. req-sw:: Functionality of ota - component of DriveUpdater
   :id: REQ_SW_FV_IF_OTA_UCM_03
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment:
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.

   The software shall provide DriveUpdater component which responsible to invoke Horizon Api to perform programming of the ota package.