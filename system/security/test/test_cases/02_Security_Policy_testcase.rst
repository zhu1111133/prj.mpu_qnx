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
   :precondition: 1. Open the generated boot.img  file at ``chipcode/j6b_sdk/out/debug-qnx-64/target/product/img_packages/boot.img``.
                  2. Confirm the security policy configuration file exists at ``chipcode/j6b_sdk/hbre/hbutils/security_policies/policy``.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: Verify that the policy source file is compiled into and is stored in the IFS boot image at a read-only location.
   :owner: NJN6KOR

   **Test Steps**:

     1. Confirm the policy source file exists.
     2. Confirm the IFS boot image exists.
     3. Verify the compiled security policy binary is included in the IFS build configuration,
        confirming it is embedded as read-only at boot.


.. test-case:: Development Security Policy Tools Excluded from Production IFS - Review
   :id: TEST_CASE_SYSTEM_SECURITY_POLICY_REVIEW_02
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_POLICY_REVIEW_02
   :da_status: Approved
   :tags: SYSTEM_SECURITY_POLICY
   :verifies: REQ_SW_SYSTEM_SECURITY_POLICY_12
   :da_safety_integrity: ASIL B
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Review
   :da_test_platform: Review
   :test_env: Review
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. Open ``chipcode/j6b_sdk/hardware/minsys-qnx/images/hobot_j6b.build``.
   :expected_result: PASS
   :test_input: Software Requirement Specification
   :instruction: In ``hobot_j6b.build``, confirm that ``secpolgenerate`` and ``libsecpol-gen.so``
                 are not enabled, and that only ``libsecpol.so`` is present.
   :owner: NJN6KOR

   **Test Steps**:

     1. Open ``chipcode/j6b_sdk/hardware/minsys-qnx/images/hobot_j6b.build``.
     2. Confirm that ``secpolgenerate`` is **not** listed as an active (uncommented) entry.
     3. Confirm that ``libsecpol-gen.so`` and ``libsecpol-gen.so.1`` are **not** listed in the file.
     4. Verify that ``libsecpol.so`` is present at ``/lib/libsecpol.so``.
  
