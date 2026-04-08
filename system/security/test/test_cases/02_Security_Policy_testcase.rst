.. _02_Security_Policy_testcase:

`System Security - Security Policy Test Cases`
===============================================

This module contains the review test cases pertaining to SW::SYSTEM::SECURITY Security Policy
requirements.

Review

.. test-case:: Security Policy Binary Stored in IFS - Review
   :id: TEST_CASE_SYSTEM_SECURITY_POLICY_REVIEW_01
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_POLICY_REVIEW_01
   :da_status: Approved
   :tags: SYSTEM_SECURITY_POLICY
   :verifies: REQ_SW_SYSTEM_SECURITY_POLICY_11
   :da_safety_integrity: ASIL B
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the IFS build configuration file for the production image under review.
                  2. Confirm access to the compiled binary security policy file (and associated binaries)
                     produced during the build.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the IFS build configuration to confirm that the compiled binary security policy
                 file is explicitly included in the IFS image, making it read-only at runtime.
   :owner: NJN6KOR

   **Test Steps**:

     1. Verify that the security policy binary is loaded by the QNX Process Manager at boot from
        the IFS path.


.. test-case:: Development Security Policy Tools Excluded from Production IFS - Review
   :id: TEST_CASE_SYSTEM_SECURITY_POLICY_REVIEW_02
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_POLICY_REVIEW_02
   :da_status: Approved
   :tags: SYSTEM_SECURITY_POLICY
   :verifies: REQ_SW_SYSTEM_SECURITY_POLICY_12, REQ_SW_SYSTEM_SECURITY_POLICY_13
   :da_safety_integrity: ASIL B
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open the IFS build configuration file for the production image under review.
                  2. Have the QNX security policy documentation available for reference, specifically
                     the distinction between ``libsecpol.so`` (production) and ``libsecpol-gen.so``
                     (development).
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Review the IFS build configuration and the production filesystem layout to confirm
                 that neither ``secpolgenerate`` nor ``libsecpol-gen.so`` (or ``libsecpol-gen.so.1``)
                 are present in the production image, and that only the static ``libsecpol.so`` is used.
   :owner: NJN6KOR

   **Test Steps**:

     1. Confirm that ``secpolgenerate`` utility is **not** listed in any IFS build configuration.
     2. Confirm that ``libsecpol-gen.so`` (and ``libsecpol-gen.so.1``) are **not** listed in any IFS build configuration.
     3. Verify that ``libsecpol.so`` (production) is present and linked by the relevant
        binaries that use the secpol API.
  
