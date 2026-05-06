.. _byd_ota_otaclient:

OTAClient Software Requirements
=================================

The following chapter describes all requirements for `otaclient`.

.. req-sw:: Functionality of otaclient - component of FunctionManager
   :id: REQ_SW_BYD_OTA_OTACLIENT_01
   :da_safety_integrity: QM
   :derives: CB_845739
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Review
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.

   The software shall provide FunctionManager component which responsible to manage the internal function status inside otaclient.

.. req-sw:: Functionality of ota - component of BootChainProvider
   :id: REQ_SW_BYD_OTA_OTACLIENT_02
   :da_safety_integrity: QM
   :derives: CB_845739
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Review
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.

   The software shall provide BootChainProvider component which responsible to provide the APIs for read and write the active boot chain.

.. req-sw:: Functionality of ota - component of DiagProvider
   :id: REQ_SW_BYD_OTA_OTACLIENT_03
   :da_safety_integrity: QM
   :derives: CB_845739
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Review
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.

   The software shall provide DiagProvider component which responsible to process OTA related diagnostic requests and response.

.. req-sw:: Functionality of ota - component of UcmmRequester
   :id: REQ_SW_BYD_OTA_OTACLIENT_04
   :da_safety_integrity: QM
   :derives: CB_845739
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Review
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.

   The software shall provide UcmmRequester component which responsible to request the vehicle package transfer to UCM Master.

.. req-sw:: Functionality of ota - component of VdaRequester
   :id: REQ_SW_BYD_OTA_OTACLIENT_05
   :da_safety_integrity: QM
   :derives: CB_845739
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Review
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.

   The software shall provide VdaRequester component which responsible to get the vehicle driver approval.

.. req-sw:: Functionality of ota - component of VsmRequester
   :id: REQ_SW_BYD_OTA_OTACLIENT_06
   :da_safety_integrity: QM
   :derives: CB_845739
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Review
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.

   The software shall provide VsmRequester component which responsible to get the vehicle state.

.. req-sw:: Functionality of ota - component of VehicleDataRequester
   :id: REQ_SW_BYD_OTA_OTACLIENT_07
   :da_safety_integrity: QM
   :derives: CB_845739
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Review
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.

   The software shall provide VehicleDataRequester component which responsible to request the vehicle data from MCU via IPC Instance.