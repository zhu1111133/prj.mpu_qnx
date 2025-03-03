080006_ExM_function_group_state_header_mp_QT
============================================

.. test_spec:: 080006_ExM_function_group_state_header_mp_QT
   :id: TS_BT_function_group_state_header_mp
   :status: accepted
   :tests: SWS_EM_02269, SWS_EM_02324, SWS_EM_02325, SWS_EM_02326, SWS_EM_02331, SWS_EM_02272, SWS_EM_02330, SWS_EM_02332, SWS_EM_02273, SWS_EM_02274

    This test shall test the syntax of the class definitions, constructors, destructors and methods from the function_group_state.h file.

    **Selected Test Case Elicitation Methods**
       - Requirements-based Test Definition

    **Pre-conditions**

        **Configuration**
          - None

        **Business logic for applications**

          - Each requirement is tested by one or more tests, depending on the complexity of its syntax

                - Requirement SWS_EM_02269: It is tested if FunctionGroupState is a class and is final.
                - Requirement SWS_EM_02324: It is tested if the FunctionGroupState cannot be constructed with default constructor.
                - Requirement SWS_EM_02325: It is tested if the FunctionGroupState cannot be constructed with copy constructor.
                - Requirement SWS_EM_02326: Create method return type and safety exception identifier are tested.
                - Requirement SWS_EM_02331: FunctionGroupState can be constructed with move constructor and safety exception identifier are tested.
                - Requirement SWS_EM_02272: FunctionGroupState can be destructible and if the destructor has the safety exception identifier are tested.
                - Requirement SWS_EM_02330: It is tested if the FunctionGroupState cannot use copy assignment operator.
                - Requirement SWS_EM_02332: FunctionGroup can use move assignment operator and safety exception identifier are tested.
                - Requirement SWS_EM_02273: It is tested if the eq operator is a const method and safety exception identifier.
                - Requirement SWS_EM_02274: It is tested if the uneq operator is a const method and safety exception identifier.


    **Test Case Design**

        Test the class definition, constructors, destructors, and methods defined in the FunctionGroupState class using GTest and metaprogramming features.
        Verify the followings:
            - Syntax
            - Exception safety
            - Return type of the methods


    **Test Steps**


        1. Testing SWS_EM_02269: Check if the FunctionGroupState is a class.

            **Expected Result:**

                * FunctionGroup is a class.

        2. Testing SWS_EM_02269: Check if the FunctionGroupState class is a final class.

            **Expected Result:**

                * FunctionGroup is a final class.

        3. Testing SWS_EM_02326: Check if the Create method has the Exception Safety identifier "noexcept".

            **Expected Result:**

                * Create method has Exception Safety identifier "noexcept".

        4. Testing SWS_EM_02331: Check if the FunctionGroupState move constructor has the Exception Safety identifier "noexcept".

            **Expected Result:**

                * FunctionGroupState move constructor has the Exception Safety identifier "noexcept".

        5. Testing SWS_EM_02272: Check if the FunctionGroupState destructor has the Exception Safety identifier "noexcept".

            **Expected Result:**

                * FunctionGroupState destructor has the Exception Safety identifier "noexcept".

        6. Testing SWS_EM_02332: Check if the FunctionGroupState Move assignment operator has the Exception Safety identifier "noexcept".

            **Expected Result:**

                * FunctionGroupState Move assignment operator has the Exception Safety identifier "noexcept".

        7. Testing SWS_EM_02273: Check if the FunctionGroupState eq operator has the Exception Safety identifier "noexcept".

            **Expected Result:**

                * Eq operator has Exception Safety identifier "noexcept".

        8. Testing SWS_EM_02274: Check if the FunctionGroupState uneq operator has the Exception Safety identifier "noexcept".

            **Expected Result:**

                * Uneq operator has Exception Safety identifier "noexcept".

        9. Testing SWS_EM_02324: Check if the FunctionGroupState cannot be constructed with default constructor.

            **Expected Result:**

                * FunctionGroupState cannot be constructed with default constructor.

        10. Testing SWS_EM_02325: Check if the FunctionGroupState cannot be constructed with copy constructor.

            **Expected Result:**

                * FunctionGroupState cannot be constructed with copy constructor.

        11. Testing SWS_EM_02331:  Check if the FunctionGroupState can be constructed with move constructor.

            **Expected Result:**

                * FunctionGroupState can be constructed with move constructor.

        12. Testing SWS_EM_02272:  Check if the FunctionGroup can be destructible.

            **Expected Result:**

                * FunctionGroup can be destructible.

        13. Testing SWS_EM_02330: Check if the FunctionGroupState cannot use copy assignment operator.

            **Expected Result:**

                * FunctionGroupState cannot use copy assignment operator.

        14. Testing SWS_EM_02332: Check if the FunctionGroupState can use move assignment operator.

            **Expected Result:**

                * FunctionGroupState can use move assignment operator.

        15. Testing SWS_EM_02273: Check if the FunctionGroupState eq operator is a const method.

            **Expected Result:**

                * Eq operator is a const method.

        16. Testing SWS_EM_02274: Check if the FunctionGroupState uneq operator is a const method.

            **Expected Result:**

                * Uneq operator is a const method.

        17. Testing SWS_EM_02326: Check that the return type of Create method is "ara::core::Result<FunctionGroupState>"

            **Expected Result:**

                * The return type of Create method is "ara::core::Result<FunctionGroupState>".

    **Post-conditions**

        - terminating any still running process related to this QT.


.. test-file:: 080006_ExM_function_group_state_header_mp_QT_report.xml
    :file: _test_reports/_bt_reports/080006_ExM_function_group_state_header_mp_QT_report.xml
    :id: BT_080006_function_group_state_header_mp_QT
    :auto_suites:
    :auto_cases:    