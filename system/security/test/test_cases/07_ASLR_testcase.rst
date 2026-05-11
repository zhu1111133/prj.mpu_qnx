.. _07_ASLR_testcase:

`System Security - ASLR Test Cases`
=====================================
This module contains the gTest test cases pertaining to SW::SYSTEM::SECURITY ASLR requirements.

.. test-case:: ASLR Enabled - gTest
   :id: TEST_CASE_SYSTEM_SECURITY_ASLR_GTEST_01
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_ASLR_GTEST_01
   :da_status: Approved
   :tags: SYSTEM_SECURITY_ASLR
   :verifies: REQ_SW_SYSTEM_SECURITY_ASLR_01
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Architecture verification
   :da_test_platform: Debugger_SoL
   :test_env: gTest
   :automation: Automated Testing
   :test_regression: Nightly
   :test_design_technique: requirementsbasedtesting
   :precondition: see description (content field)
   :expected_result: see description (content field)
   :test_input: see description (content field)
   :instruction: see description (content field)
   :postcondition: see description (content field)

   **When**::

    ASLR verification gTest is executed on the target system.

   **Scenario**::

    Verify that ASLR is enabled and process memory layouts are randomized.

   **Given**::

    1. System is booted and running.
    2. ASLR configuration is applied.

   **Then**::

    1. ASLR is confirmed enabled on the system.