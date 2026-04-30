.. _ota_otaclient_diagprovider:

DiagProvider Software Requirements
==================================

The following chapter describes all requirements for `diagprovider`.

.. req-sw:: Functionality of diagprovider - diagnostic service handing
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIAGPROVIDER_01
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_test_platform: Debugger_HoL
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_OTAClient to verify the diagprovider thread is created and OTA related diagnostic service is managed.

   The diagprovider thread shall handle and give positive or negative response once ECU received the diagnostic service which defined by customer reprogramming requirement.

.. req-sw:: Functionality of diagprovider - diagnostic reprogramming sequence
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIAGPROVIDER_02
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ
   :da_verification_criteria: System test shall be set up for testing the requirement.

   For the first release, the software shall support the reprogramming sequence defined by the FOTA team and customer. 
   The supported reprogramming sequence is as follows:

      1. ECU power up and establish DoIP connection
      2. Request system to enter OTA mode
      3. Enter reprogram session
      4. Request read current SW version
      5. Request read current running slot
      6. Request download
      7. Request transfer data
      8. Request transfer exit
      9. Request programming condition check
      10. Request integrity check,signature verification, Decryption and software install
      11. Request read software install status
      12. Request read current SW version
      13. Request read current running slot
      14. Request ECU reset

   Only positive cases are considered in this release.