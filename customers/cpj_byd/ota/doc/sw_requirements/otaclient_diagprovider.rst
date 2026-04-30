.. _byd_ota_otaclient_diagprovider:

DiagProvider Software Requirements
==================================

The following chapter describes all requirements for `diagprovider`.

.. req-sw:: Functionality of diagprovider - diagnostic service handing
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIAGPROVIDER_01
   :da_safety_integrity: QM
   :derives: CB_845739
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.

   The software shall handle and give positive or negative response once ECU received the diagnostic service which defined by customer reprogramming requirement.

.. req-sw:: Functionality of diagprovider - diagnostic reprogramming sequence
   :id: REQ_SW_BYD_OTA_OTACLIENT_DIAGPROVIDER_02
   :da_safety_integrity: QM
   :derives: CB_845739
   :da_general_comment: Reviewed with peer developer and test engineer
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ
   :da_verification_criteria: System test shall be set up for testing the requirement.

   The supported reprogramming sequence is defined in customer requirement, the software shall handle the diagnostic request and response according to the defined sequence.

