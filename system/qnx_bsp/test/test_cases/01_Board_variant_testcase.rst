.. test-case:: TEST_CASE_1B_B0_BoardID_01
   :id: TEST_CASE_1B_B0_BoardID_01
   :testcase_name: TEST_CASE_1B_B0_BoardID_01
   :da_status: In review
   :tags: HSW_BSP
   :verifies: REQ_SW_QNXBSP_BOARD_01
   :da_safety_integrity: QM
   :da_safety_relevance: FUSA
   :da_feature_name: FEATURE_QNX_BSP
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the source code of QNX BSP module in the development environment/GitHub for the version under review.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the mapping of Component ID to QNX BSP implementation in the QNX BSP module source code.
   :owner: LKH6KOR

    **Objective**
      To validate that the hardware variant B0 related source code is getting executed.

    **Test Steps**:

      1. Review if the mapping of a particular Component ID to the following configuration parameter are as specified in the requirement
        1. hw_name
        2. Board ID
        
      2.Repeat the above step for every component_id defined in the requirement.