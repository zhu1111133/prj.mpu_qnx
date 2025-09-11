Software Tests With reStructuredText Implementation Example for FAST
====================================================================

.. important:: This page demonstrates how software tests can be written using reStructuredText(rst).

Software Tests Details
----------------------

.. test-case:: TEST_CASE_PF_FV_DIA_001
   :id: TEST_CASE_PF_FV_DIA_001
   :da_status: In design
   :tags: FV2507
   :verifies: REQ_SW_SwCps_LongEmergency_Request
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_ExampleTACOSoftwareFeatureA
   :test_level: Software qualification test level
   :test_category: Diagnostic Functional Tests
   :da_test_platform: BSW_Hol
   :test_env: CANoe
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition: Complete Flash of the ECU
   :instruction: Open Coresi
   :da_variation_point: example
   :expected_result: PASS
   :test_input: Start Coresi
   :owner: Uppalapati Sai Keerthana
   :external_tool_test_case_id: 0124ec96-ac98-e586-da0e-a2008b6ed440
   :external_tool_test_unit: tu_swe6_bsw_hol_diag_poc(tu_swe6_bsw_hol_diag_poc.vtuexe)

    Test Steps:

    1. Flash  the complete SW [MPU+MCU].
       Make sure that camera is error free.
    2. Enter Default Session
        Request = 1001 ; Expected Response = 5001.*


.. test-case:: TEST_CASE_PF_FV_DIA_002
   :id: TEST_CASE_PF_FV_DIA_002
   :da_status: In design
   :tags: FV2507
   :verifies: REQ_SW_SwCps_LongEmergency_Request
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_ExampleTACOSoftwareFeatureA
   :test_level: Software qualification test level
   :test_category: Diagnostic Functional Tests
   :da_test_platform: BSW_Hol
   :test_env: CANoe
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition: Complete Flash of the ECU
   :instruction: Open Coresi
   :da_variation_point: example
   :expected_result: PASS
   :test_input: Start Coresi
   :owner: Uppalapati Sai Keerthana
   :external_tool_test_case_id: 9f4871eb-d040-c5ea-19a0-79f4f69accf4
   :external_tool_test_unit: tu_swe6_bsw_hol_diag_poc(tu_swe6_bsw_hol_diag_poc.vtuexe)

    Test Steps:

    1. Flash  the complete SW [MPU+MCU].
       Make sure that camera is error free.
    2. Enter Extended Session
        Request = 1003 ; Expected Response = 5003.*

.. test-case:: TEST_CASE_PF_FV_DIA_003
   :id: TEST_CASE_PF_FV_DIA_003
   :da_status: In design
   :tags: FV2507
   :verifies: REQ_SW_SwCps_LongEmergency_Request
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_ExampleTACOSoftwareFeatureA
   :test_level: Software qualification test level
   :test_category: Diagnostic Functional Tests
   :da_test_platform: BSW_Hol
   :test_env: CANoe
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition: Complete Flash of the ECU
   :instruction: Open Coresi
   :da_variation_point: example
   :expected_result: PASS
   :test_input: Start Coresi
   :owner: Uppalapati Sai Keerthana
   :external_tool_test_case_id: 85967a4b-51a0-8ddf-953b-485aaed3b7db
   :external_tool_test_unit: tu_swe6_bsw_hol_diag_poc(tu_swe6_bsw_hol_diag_poc.vtuexe)

    Test Steps:

    1.  Flash  the complete SW [MPU+MCU].
        Make sure that camera is error free.
    2. Erase the memory with 0x14
        Request = 14FFFFFF ; Expected Response = 54

.. test-case:: TEST_CASE_PF_FV_DIA_004
   :id: TEST_CASE_PF_FV_DIA_004
   :da_status: In design
   :tags: FV2505
   :verifies: REQ_SW_SwCps_LongEmergency_Request
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_ExampleTACOSoftwareFeatureA
   :test_level: Software qualification test level
   :test_category: Diagnostic Functional Tests
   :da_test_platform: BSW_Hol
   :test_env: CANoe
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition: Complete Flash of the ECU
   :instruction: Open Coresi
   :da_variation_point: example
   :expected_result: PASS
   :test_input: Start Coresi
   :owner: Uppalapati Sai Keerthana
   :external_tool_test_case_id: 91d894ac-e29a-cea3-0814-33e799e5f8e2
   :external_tool_test_unit: tu_swe6_bsw_hol_diag_poc(tu_swe6_bsw_hol_diag_poc.vtuexe)

    Test Steps:

    1. Flash  the complete SW [MPU+MCU].
       Make sure that camera is error free.
    2. Read DTC
        Request = 1902FF ; Expected Response = 5902.*
