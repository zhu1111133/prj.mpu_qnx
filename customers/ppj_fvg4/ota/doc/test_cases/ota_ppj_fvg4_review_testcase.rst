.. _ota_ppj_fvg4_review_testcase:

`OTA PPJ_FVG4 Software Test Cases`
-----------------------------------

This module contains the review test cases pertaining to SW::PPJ_FVG4::OTA MPU requirements.

.. test-case:: TEST_CASE_PPJ_FVG4_OTA_FunctionManager_Component
   :id: TEST_CASE_PPJ_FVG4_OTA_FunctionManager_Component
   :testcase_name: TEST_CASE_PPJ_FVG4_OTA_FunctionManager_Component
   :da_status: In review
   :tags: PPJ_FVG4_OTA
   :verifies: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_01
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
   :instruction: Review the source code of otaclient to confirm the FunctionManager component exists and manages the internal function status.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the otaclient source code to confirm the FunctionManager component class/module exists.
      2. Review the implementation to confirm it is responsible for managing the internal function status inside otaclient.

.. test-case:: TEST_CASE_PPJ_FVG4_OTA_BootChainProvider_Component
   :id: TEST_CASE_PPJ_FVG4_OTA_BootChainProvider_Component
   :testcase_name: TEST_CASE_PPJ_FVG4_OTA_BootChainProvider_Component
   :da_status: In review
   :tags: PPJ_FVG4_OTA
   :verifies: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_02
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
   :instruction: Review the source code to confirm the BootChainProvider component exists with APIs for reading and writing the active boot chain.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the otaclient source code to confirm the BootChainProvider component class/module exists.
      2. Review the implementation to confirm a read API is provided for the active boot chain.
      3. Review the implementation to confirm a write API is provided for the active boot chain.

.. test-case:: TEST_CASE_PPJ_FVG4_OTA_DiagProvider_Component
   :id: TEST_CASE_PPJ_FVG4_OTA_DiagProvider_Component
   :testcase_name: TEST_CASE_PPJ_FVG4_OTA_DiagProvider_Component
   :da_status: In review
   :tags: PPJ_FVG4_OTA
   :verifies: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_03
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
   :instruction: Review the source code to confirm the DiagProvider component exists and processes OTA-related diagnostic requests and responses.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the otaclient source code to confirm the DiagProvider component class/module exists.
      2. Review the implementation to confirm it processes OTA-related diagnostic requests from the diagnostic tester.
      3. Review the implementation to confirm it sends the appropriate diagnostic responses (positive or negative) back to the tester.

.. test-case:: TEST_CASE_PPJ_FVG4_OTA_UcmmRequester_Component
   :id: TEST_CASE_PPJ_FVG4_OTA_UcmmRequester_Component
   :testcase_name: TEST_CASE_PPJ_FVG4_OTA_UcmmRequester_Component
   :da_status: In review
   :tags: PPJ_FVG4_OTA
   :verifies: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_04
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
   :instruction: Review the source code to confirm the UcmmRequester component exists and requests vehicle package transfer to UCM Master.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the otaclient source code to confirm the UcmmRequester component class/module exists.
      2. Review the implementation to confirm it interfaces with UCM Master to request vehicle package transfer.

.. test-case:: TEST_CASE_PPJ_FVG4_OTA_VdaRequester_Component
   :id: TEST_CASE_PPJ_FVG4_OTA_VdaRequester_Component
   :testcase_name: TEST_CASE_PPJ_FVG4_OTA_VdaRequester_Component
   :da_status: In review
   :tags: PPJ_FVG4_OTA
   :verifies: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_05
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
   :instruction: Review the source code to confirm the VdaRequester component exists and handles vehicle driver approval.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the otaclient source code to confirm the VdaRequester component class/module exists.
      2. Review the implementation to confirm it obtains vehicle driver approval as part of the OTA process.

.. test-case:: TEST_CASE_PPJ_FVG4_OTA_VsmRequester_Component
   :id: TEST_CASE_PPJ_FVG4_OTA_VsmRequester_Component
   :testcase_name: TEST_CASE_PPJ_FVG4_OTA_VsmRequester_Component
   :da_status: In review
   :tags: PPJ_FVG4_OTA
   :verifies: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_06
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
   :instruction: Review the source code to confirm the VsmRequester component exists and retrieves the vehicle state.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the otaclient source code to confirm the VsmRequester component class/module exists.
      2. Review the implementation to confirm it retrieves the current vehicle state as required by the OTA process.

.. test-case:: TEST_CASE_PPJ_FVG4_OTA_VehicleDataRequester_Component
   :id: TEST_CASE_PPJ_FVG4_OTA_VehicleDataRequester_Component
   :testcase_name: TEST_CASE_PPJ_FVG4_OTA_VehicleDataRequester_Component
   :da_status: In review
   :tags: PPJ_FVG4_OTA
   :verifies: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_07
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
   :instruction: Review the source code to confirm the VehicleDataRequester component exists and requests vehicle data from MCU via IPC Instance.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the otaclient source code to confirm the VehicleDataRequester component class/module exists.
      2. Review the implementation to confirm it requests vehicle data from MCU via the IPC Instance.

.. test-case:: TEST_CASE_PPJ_FVG4_OTA_DiagProvider_Service_Handling
   :id: TEST_CASE_PPJ_FVG4_OTA_DiagProvider_Service_Handling
   :testcase_name: TEST_CASE_PPJ_FVG4_OTA_DiagProvider_Service_Handling
   :da_status: In review
   :tags: PPJ_FVG4_OTA
   :verifies: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_DIAGPROVIDER_01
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
   :instruction: Review the DiagProvider source code to confirm it handles diagnostic service requests defined by the customer reprogramming requirement and returns the appropriate positive or negative response.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the DiagProvider source code to confirm the handling logic covers all diagnostic services defined by the customer reprogramming requirement.
      2. Review the implementation to confirm a positive response is returned for valid and supported diagnostic service requests.
      3. Review the implementation to confirm a negative response is returned for unsupported or invalid diagnostic service requests.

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

.. test-case:: TEST_CASE_PPJ_FVG4_OTA_McuCanFlash_Component
   :id: TEST_CASE_PPJ_FVG4_OTA_McuCanFlash_Component
   :testcase_name: TEST_CASE_PPJ_FVG4_OTA_McuCanFlash_Component
   :da_status: In review
   :tags: PPJ_FVG4_OTA
   :verifies: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_08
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
   :instruction: Review the source code to confirm the McuCanFlash component exists and performs MCU CAN flash operations.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the otaclient source code to confirm the McuCanFlash component class/module exists.
      2. Review the implementation to confirm it performs MCU CAN flash operations.

.. test-case:: TEST_CASE_PPJ_FVG4_OTA_SecRequester_Component
   :id: TEST_CASE_PPJ_FVG4_OTA_SecRequester_Component
   :testcase_name: TEST_CASE_PPJ_FVG4_OTA_SecRequester_Component
   :da_status: In review
   :tags: PPJ_FVG4_OTA
   :verifies: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_09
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
   :instruction: Review the source code to confirm the SecRequester component exists and processes security verification related operations.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the otaclient source code to confirm the SecRequester component class/module exists.
      2. Review the implementation to confirm it processes security verification related operations.

.. test-case:: TEST_CASE_PPJ_FVG4_OTA_StmRequester_Component
   :id: TEST_CASE_PPJ_FVG4_OTA_StmRequester_Component
   :testcase_name: TEST_CASE_PPJ_FVG4_OTA_StmRequester_Component
   :da_status: In review
   :tags: PPJ_FVG4_OTA
   :verifies: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_10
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
   :instruction: Review the source code to confirm the StmRequester component exists and processes OTA internal state management operations.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the otaclient source code to confirm the StmRequester component class/module exists.
      2. Review the implementation to confirm it processes OTA internal state management operations.