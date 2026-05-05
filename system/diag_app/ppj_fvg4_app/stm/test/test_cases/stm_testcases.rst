.. _stm_testcases:

`BSW STM test cases`
----------------
This module contains the test cases pertaining to SYSTEM::BSW STM for validating the static assertion checks implemented for state Machine transitions in the software.

.. test-case:: TEST_CASE_PF_BSW_STM_ON_INIT_01
   :id: TEST_CASE_PF_BSW_STM_ON_INIT_01
   :testcase_name: TEST_CASE_PF_BSW_STM_ON_INIT_01
   :da_status: In review
   :tags: PF_BSW_STM
   :verifies: REQ_SW_BSW_STM_ON_INIT_01
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_SYSTEM_STM
   :test_level: Software Integration test Level
   :test_category: Architecture verification
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual testing
   :test_regression: No regression
   :test_design_technique: Other
   :test_input: Pull Request
   :precondition: Pull Request reviewer must be SW Arch team.
   :instruction:
            1. verify BSW STM component in Running.
   :expected_result:
            BSW STM component should be Running as expected.
   :postcondition: Review findings documented if any in the PR
   :owner: BCA2KOR

    **Objective**:

    1. Verify MPU BSW STM component Running.


.. test-case:: TEST_CASE_PF_BSW_STM_INIT_01
   :id: TEST_CASE_PF_BSW_STM_INIT_01
   :testcase_name: TEST_CASE_PF_BSW_STM_INIT_01
   :da_status: In review
   :tags: PF_BSW_STM
   :verifies: REQ_SW_BSW_STM_ON_INIT_01
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_SYSTEM_STM
   :test_level: Software Integration test Level
   :test_category: Architecture verification
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual testing
   :test_regression: No regression
   :test_design_technique: Other
   :test_input: Pull Request
   :precondition: Pull Request reviewer must be SW Arch team.
   :instruction:
            1. BSW STM component shall transition to ON_RUNNING once QNX bootup and BSW component initialization are completed.
   :expected_result:
            Verify MPU BSW STM component Running.
   :postcondition: Review findings documented if any in the PR
   :owner: BCA2KOR

    **Objective**:

    1. Verify BSW STM component Running.

.. test-case:: TEST_CASE_PF_BSW_STM_RUNNING_01
   :id: TEST_CASE_PF_BSW_STM_RUNNING_01
   :testcase_name: TEST_CASE_PF_BSW_STM_RUNNING_01
   :da_status: In review
   :tags: PF_BSW_STM
   :verifies: REQ_SW_BSW_STM_ON_RUNNING_01
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_SYSTEM_STM
   :test_level: Software Integration test Level
   :test_category: Architecture verification
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual testing
   :test_regression: No regression
   :test_design_technique: Other
   :test_input: Pull Request
   :precondition: Pull Request reviewer must be SW Arch team.
   :instruction:
            Enter into running state and trigger sleep state then verify STM state
   :expected_result:
            STM component shall transition to SLEEP state when sleep is triggered in ON_RUNNING state in KL30 system.
   :postcondition: Review findings documented if any in the PR
   :owner: BCA2KOR

    **Objective**:

    1. Verify BSW Applications getting terminated and ACK send to MCU.

.. test-case:: TEST_CASE_PF_BSW_STM_RUNNING_02
   :id: TEST_CASE_PF_BSW_STM_RUNNING_02
   :testcase_name: TEST_CASE_PF_BSW_STM_RUNNING_02
   :da_status: In review
   :tags: PF_BSW_STM
   :verifies: REQ_SW_BSW_STM_ON_RUNNING_02
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_SYSTEM_STM
   :test_level: Software Integration test Level
   :test_category: Architecture verification
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual testing
   :test_regression: No regression
   :test_design_technique: Other
   :test_input: Pull Request
   :precondition: Pull Request reviewer must be SW Arch team.
   :instruction:
            Enter into running state and verify download of new software over OTA is allowed
   :expected_result:
            STM component shall allow the download of new software over-the-air(OTA) in ON_RUNNING state.
   :postcondition: Review findings documented if any in the PR
   :owner: BCA2KOR

    **Objective**:

    1. Verify download of new software over-the-air(OTA) in ON_RUNNING state .

.. test-case:: TEST_CASE_PF_BSW_STM_RUNNING_03
   :id: TEST_CASE_PF_BSW_STM_RUNNING_03
   :testcase_name: TEST_CASE_PF_BSW_STM_RUNNING_03
   :da_status: In review
   :tags: PF_BSW_STM
   :verifies: REQ_SW_BSW_STM_ON_RUNNING_03
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_SYSTEM_STM
   :test_level: Software Integration test Level
   :test_category: Architecture verification
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual testing
   :test_regression: No regression
   :test_design_technique: Other
   :test_input: Pull Request
   :precondition: Pull Request reviewer must be SW Arch team.
   :instruction:
            Enter into running state and verify QNX BSW applications are running as expected
   :expected_result:
            BSW STM component shall run QNX BSW Applications in ON_RUNNING state.
   :postcondition: Review findings documented if any in the PR
   :owner: BCA2KOR

    **Objective**:

    1. Verify QNX BSW Applications in ON_RUNNING state.

.. test-case:: TEST_CASE_PF_BSW_STM_SLEEP_01
   :id: TEST_CASE_PF_BSW_STM_SLEEP_01
   :testcase_name: TEST_CASE_PF_BSW_STM_SLEEP_01
   :da_status: In review
   :tags: PF_BSW_STM
   :verifies: REQ_SW_BSW_STM_ON_SLEEP_01, REQ_SW_BSW_STM_ON_SLEEP_02
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_SYSTEM_STM
   :test_level: Software Integration test Level
   :test_category: Architecture verification
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual testing
   :test_regression: No regression
   :test_design_technique: Other
   :test_input: Pull Request
   :precondition: Pull Request reviewer must be SW Arch team.
   :instruction:
            Enter into running state and trigger sleep state then verify QNX BSW Applications are Terminated
   :expected_result:
            QNX BSW VRTE Applications shall safe terminate and send ack to MCU
   :postcondition: Review findings documented if any in the PR
   :owner: BCA2KOR

    **Objective**:

    1. Verify QNX BSW Applications safe terminate in SLEEP state for KL30 System.
