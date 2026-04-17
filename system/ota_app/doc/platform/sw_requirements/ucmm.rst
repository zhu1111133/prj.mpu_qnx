.. _ota_ucmm:

UCMM Software Requirements
=================================

The following chapter describes all requirements for `ucmm`.

.. req-sw:: Functionality of ucmm - component of VpkgFunctionManager
   :id: REQ_SW_FV_IF_OTA_UCMM_01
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

   The software shall provide VpkgFunctionManager component which responsible to manage the internal function status inside ucmm.

.. req-sw:: Functionality of ota - component of UcmmProvider
   :id: REQ_SW_FV_IF_OTA_UCMM_02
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

   The software shall provide UcmmProvider component which responsible to receive and parse the vehicle package from otaclient.

.. req-sw:: Functionality of ota - component of UcmRequester
   :id: REQ_SW_FV_IF_OTA_UCMM_03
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

   The software shall provide UcmRequester component which responsible to request the ota package transfer to UCM.