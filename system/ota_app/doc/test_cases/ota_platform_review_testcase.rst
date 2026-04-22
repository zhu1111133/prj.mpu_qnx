.. _ota_platform_review_testcase:

`OTA Platform Software Test Cases`
----------------------------------

This module contains the review test cases pertaining to SW::FV_IF::OTA Platform requirements.


.. test-case:: TEST_CASE_OTA_UCM_PkgFunctionManager_Component
   :id: TEST_CASE_OTA_UCM_PkgFunctionManager_Component
   :testcase_name: TEST_CASE_OTA_UCM_PkgFunctionManager_Component
   :da_status: In review
   :tags: OTA_Platform
   :verifies: REQ_SW_FV_IF_OTA_UCM_01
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
   :instruction: Review the source code to confirm the PkgFunctionManager component exists in UCM and manages the internal function status.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the UCM source code to confirm the PkgFunctionManager component class/module exists.
      2. Review the implementation to confirm it is responsible for managing the internal function status inside ucm.
      3. Verify the component provides necessary interfaces for function status management.

.. test-case:: TEST_CASE_OTA_UCM_UcmProvider_Component
   :id: TEST_CASE_OTA_UCM_UcmProvider_Component
   :testcase_name: TEST_CASE_OTA_UCM_UcmProvider_Component
   :da_status: In review
   :tags: OTA_Platform
   :verifies: REQ_SW_FV_IF_OTA_UCM_02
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
   :instruction: Review the source code to confirm the UcmProvider component exists and handles OTA package reception and parsing from UCMM.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the UCM source code to confirm the UcmProvider component class/module exists.
      2. Review the implementation to confirm it receives OTA packages from UCMM.
      3. Review the implementation to confirm it parses the received OTA package.
      4. Verify the component has the necessary APIs for package reception and parsing.

.. test-case:: TEST_CASE_OTA_UCM_DriveUpdater_Component
   :id: TEST_CASE_OTA_UCM_DriveUpdater_Component
   :testcase_name: TEST_CASE_OTA_UCM_DriveUpdater_Component
   :da_status: In review
   :tags: OTA_Platform
   :verifies: REQ_SW_FV_IF_OTA_UCM_03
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
   :instruction: Review the source code to confirm the DriveUpdater component exists and invokes Horizon Api to perform programming.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the UCM source code to confirm the DriveUpdater component class/module exists.
      2. Review the implementation to confirm it interfaces with Horizon Api for programming operations.
      3. Review the implementation to confirm it invokes the Horizon Api to perform programming of the OTA package.
      4. Verify the component handles the programming process correctly.

.. test-case:: TEST_CASE_OTA_UCMM_VpkgFunctionManager_Component
   :id: TEST_CASE_OTA_UCMM_VpkgFunctionManager_Component
   :testcase_name: TEST_CASE_OTA_UCMM_VpkgFunctionManager_Component
   :da_status: In review
   :tags: OTA_Platform
   :verifies: REQ_SW_FV_IF_OTA_UCMM_01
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
   :instruction: Review the source code to confirm the VpkgFunctionManager component exists in UCMM and manages the internal function status.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the UCMM source code to confirm the VpkgFunctionManager component class/module exists.
      2. Review the implementation to confirm it is responsible for managing the internal function status inside ucmm.
      3. Verify the component provides necessary interfaces for vehicle package function status management.

.. test-case:: TEST_CASE_OTA_UCMM_UcmmProvider_Component
   :id: TEST_CASE_OTA_UCMM_UcmmProvider_Component
   :testcase_name: TEST_CASE_OTA_UCMM_UcmmProvider_Component
   :da_status: In review
   :tags: OTA_Platform
   :verifies: REQ_SW_FV_IF_OTA_UCMM_02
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
   :instruction: Review the source code to confirm the UcmmProvider component exists and handles vehicle package reception and parsing from otaclient.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the UCMM source code to confirm the UcmmProvider component class/module exists.
      2. Review the implementation to confirm it receives vehicle packages from otaclient.
      3. Review the implementation to confirm it parses the received vehicle package.
      4. Verify the component has the necessary APIs for vehicle package reception and parsing.

.. test-case:: TEST_CASE_OTA_UCMM_UcmRequester_Component
   :id: TEST_CASE_OTA_UCMM_UcmRequester_Component
   :testcase_name: TEST_CASE_OTA_UCMM_UcmRequester_Component
   :da_status: In review
   :tags: OTA_Platform
   :verifies: REQ_SW_FV_IF_OTA_UCMM_03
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
   :instruction: Review the source code to confirm the UcmRequester component exists in UCMM and requests OTA package transfer to UCM.
   :owner: MXI3SZH

    **Test Steps**:

      1. Review the UCMM source code to confirm the UcmRequester component class/module exists.
      2. Review the implementation to confirm it interfaces with UCM to request OTA package transfer.
      3. Review the implementation to confirm it properly initiates the transfer request to UCM.
