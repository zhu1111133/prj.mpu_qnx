.. _02_Security_Policy_testcase:

`System Security - Security Policy Test Cases`
===============================================

This module contains the review test cases pertaining to SW::SYSTEM::SECURITY Security Policy
requirements.

Review

.. test-case:: Security Policy Least Privileges- Review
   :id: TEST_CASE_SYSTEM_SECURITY_POLICY_REVIEW_01
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_POLICY_REVIEW_01
   :da_status: Approved
   :tags: SYSTEM_SECURITY_POLICY
   :verifies: REQ_SW_SYSTEM_SECURITY_POLICY_02
   :da_safety_integrity: ASIL B
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. All policy files stored at "system/security/security_policy" folder are available.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: The repository should be accessible and available.
   :owner: NJN6KOR

   **Test Steps**:

     1. Go thorough the each privileges granted for each policy type.
     2. verify if the privileges granted for each policy type are appropriate and follow the principle of least privileges.


.. test-case:: Usage of procmgr_ability function to modify secpol abilities - Review
   :id: TEST_CASE_SYSTEM_SECURITY_POLICY_REVIEW_02
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_POLICY_REVIEW_02
   :da_status: Approved
   :tags: SYSTEM_SECURITY_POLICY
   :verifies: REQ_SW_SYSTEM_SECURITY_POLICY_03
   :da_safety_integrity: ASIL B
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Access to complete source code of MPU repository and its subjected to respective release.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: The repository should be accessible and available.
   :owner: NJN6KOR

   **Test Steps**:

     1. Search for usage of procmg_ability functions in the complete source code.
     2. Verify if any of the procmg_ability function calls are used to change security policy privileges.
     3. If there is any usage of procmg_ability function, check if it's used for other purposes but not for changing security policy privileges.


.. test-case:: Usage of secpol functions - Review
   :id: TEST_CASE_SYSTEM_SECURITY_POLICY_REVIEW_03
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_POLICY_REVIEW_03
   :da_status: Approved
   :tags: SYSTEM_SECURITY_POLICY
   :verifies: REQ_SW_SYSTEM_SECURITY_POLICY_07
   :da_safety_integrity: ASIL B
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Access to complete source code of MPU repository and its subjected to respective release.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: The repository should be accessible and available.
   :owner: NJN6KOR

   **Test Steps**:

     1. Verify if any of the secpol functions are used in the source code.
     2. There shall not be any usage of specified secpol functions in the source code.
