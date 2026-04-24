.. _ota_ppj_fvg4_review_testcase:

`OTA PPJ_FVG4 Software Test Cases`
-----------------------------------

This module contains the review test cases pertaining to SW::PPJ_FVG4::OTA MPU requirements.

.. test-case:: TEST_CASE_PPJ_FVG4_OTA_DiagProvider_Reprogramming_Sequence
   :id: TEST_CASE_PPJ_FVG4_OTA_DiagProvider_Reprogramming_Sequence
   :testcase_name: TEST_CASE_PPJ_FVG4_OTA_DiagProvider_Reprogramming_Sequence
   :da_status: In review
   :tags: PPJ_FVG4_OTA
   :verifies: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIAGPROVIDER_02
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of the ota_app module in the development environment/GitHub for the version under review.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the source code to confirm the complete reprogramming sequence defined by the FOTA team and customer is implemented and only positive cases are handled.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the source code to confirm support for step 1: Enter reprogram session.
      2. Review the source code to confirm support for step 2: Request read current SW version.
      3. Review the source code to confirm support for step 3: Request read current running slot.
      4. Review the source code to confirm support for step 4: Request download.
      5. Review the source code to confirm support for step 5: Request transfer data.
      6. Review the source code to confirm support for step 6: Request transfer exit.
      7. Review the source code to confirm support for step 7: Request programming condition check.
      8. Review the source code to confirm support for step 8: Request integrity check.
      9. Review the source code to confirm support for step 9: Request signature verification.
      10. Review the source code to confirm support for step 10: Request software install.
      11. Review the source code to confirm support for step 11: Request read software install status.
      12. Review the source code to confirm support for step 12: Request ECU reset.
      13. Review the source code to confirm support for step 13: Request read current SW version (post-reset).
      14. Review the source code to confirm support for step 14: Request read current running slot (post-reset).
      15. Review the implementation to confirm that only positive cases are handled in this release.
