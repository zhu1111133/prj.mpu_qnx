.. _test_case_template:

`SW BSW Hol Test case Template`
-------------------------------
The following chapter describes the test case template `SW BSW HoL Test case Template`

.. test-case:: TEST_CASE_PF_component_name_01
   :id: TEST_CASE_PF_component_name_01
   :testcase_name: Enter a description
   :da_status: In Review
   :tags: Component or Module name. Example - EVM
   :verifies: REQ_SW_FV_IF_Dummy_01
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_FV_IF
   :test_level: Software qualification test level, System qualification test level
   :test_category: Choose the test category from test strategy document
   :da_test_platform: BSW_HoL
   :test_env: CANoe_v18
   :automation: Automated testing
   :test_regression: CAT2, CAT3, CAT4, CAT5, Engineering Drop, Failsafe, Nightly, No regression, Pull Request, Weekly
   :test_design_technique: Boundary value analysis, Cause-effect graphing, Classification tree technique, Combinatorial testing, Condition testing, Decision table testing, Decision testing, Equivalence partitioning, Error guessing, Metamorphic testing, Modified condition/decision testing, Multiple condition testing, Other, Random testing, Requirements-based testing, State transition testing, Statement testing, Syntax testing, Use-case testing
   :precondition: example -
            1.Complete Flash of the MCU and MPU.
            2.ECU is powered up to 12v.
            3.System in error free state.
            Additional Hardware : Additional HW other than the BSW_Hol. Example - CFI2 (STIL test), VN1610 (Startup test)
   :instruction:  example - Ensure that ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: example - Perform ECU Hardreset. Ensure that camera is in operational state.
   :test_input: example - Inject the failure according to failure list (Dem_Dll.csv)
   :owner: test case owner
   :external_tool_test_case_id: Test unit details from .vtc-tso in vTest Studio
   :external_tool_test_unit: Test unit details from .vtc-tso in vTest Studio

    **How to write a test case - https://inside-docupedia.bosch.com/confluence2/x/L-WYJ**

    **Test Design**:

    *Scenario: The aim (context, overview) of the test case has to be written down here.*

    *When: Write the event*

    *Then: Write the event outcome*

    *Provide a Justification for the test design technique that is selected for the test case*

    *Get the detailed explanation of test design technique here: https://abt-prolib.de.bosch.com/stages/#/workspace/203/_vv/process/guidance/____7ALKHVXimj5GDvTajEA*

    *Note: Please keep this section in italic font so that it is easily distinguished from the test steps.*

    **Test Steps**:

    To be filled as per the requirement.
