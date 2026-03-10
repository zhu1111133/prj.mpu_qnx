.. _ota_otaclient_diagprovider_ppj_fvg4:

DiagProvider Software Requirements
==================================

The following chapter describes all requirements for `diagprovider`.

.. req-sw:: Functionality of diagprovider - diagnostic service handing
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIAGPROVIDER_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.

   The software shall handle and give positive or negative response once ECU received the diagnostic service which defined by customer reprogramming requirement.

.. req-sw:: Functionality of diagprovider - diagnostic reprogramming sequence
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIAGPROVIDER_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_feature_name:
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ
   :da_verification_criteria: System test shall be set up for testing the requirement.

   For the first release, the software shall support the reprogramming sequence defined by the FOTA team and customer. 
   The supported reprogramming sequence is as follows:

      1. Enter reprogram session
      2. Request read current SW version
      3. Request read current running slot
      4. Request download
      5. Request transfer data
      6. Request transfer exit
      7. Request programming condition check
      8. Request integrity check
      9. Request signature verification
      10. Request software install
      11. Request read software install status
      12. Request ECU reset
      13. Request read current SW version
      14. Request read current running slot

   Only positive cases are considered in this release.