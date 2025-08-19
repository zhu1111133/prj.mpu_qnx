080005_ExM_function_group_header_mp_QT
======================================

.. test_spec:: 080005_ExM_function_group_header_mp_QT
   :id: TS_BT_function_group_header_mp
   :status: accepted
   :tests: SWS_EM_02263, SWS_EM_02323, SWS_EM_02321, SWS_EM_02322, SWS_EM_02328, SWS_EM_02266, SWS_EM_02327, SWS_EM_02329, SWS_EM_02267, SWS_EM_02268
   :tags: test_req_based

    This test shall test the syntax of the class definitions, constructors, destructors and methods from the function_group.h file.

    **Test Environment**
        The script `bt_setup.py` is used to build the binary tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `bt_run.py` to handle test execution.
        The build artifacts are the test executables and various dynamic and static libraries and generated files from ARXML.
        The target image for the Binary tests downloads the required libraries from the conan packages.

    **Test Preparation**
        The Binary Tests are run via the script `bt_run.py`. The tests are built and copied over to the QEMU machine.
        Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
        The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

    **Selected Test Case Elicitation Methods**
        - Requirements-based Test Definition

    **Pre-conditions**

        **Configuration:**
          - None

        **Business logic for applications**

          - Each requirement is tested by one or more tests, depending on the complexity of its syntax.

                - Requirement SWS_EM_02263: It is tested if FunctionGroup is a class and is final.
                - Requirement SWS_EM_02323: Create method return type and safety exception identifier are tested.
                - Requirement SWS_EM_02321: It is tested if the FunctionGroup cannot be constructed with default constructor.
                - Requirement SWS_EM_02322: It is tested if the FunctionGroup cannot be constructed with copy constructor.
                - Requirement SWS_EM_02328: FunctionGroup can be constructed with move constructor and safety exception identifier are tested.
                - Requirement SWS_EM_02266: FunctionGroup can be destructible and if the destructor has the safety exception identifier are tested.
                - Requirement SWS_EM_02327: It is tested if the FunctionGroup cannot use copy assignment operator.
                - Requirement SWS_EM_02329: FunctionGroup can use move assignment operator and safety exception identifier are tested.
                - Requirement SWS_EM_02267: It is tested if the eq operator is a const method and safety exception identifier.
                - Requirement SWS_EM_02268: It is tested if the uneq operator is a const method and safety exception identifier.


    **Test Case Design**

        Test the class definition, constructors, destructors, and methods defined in the FunctionGroup class using GTest and metaprogramming features.
        Verify the followings:
            - Syntax
            - Exception safety
            - Return type of the methods


    **Test Steps**


        1. Testing SWS_EM_02263: Check if the FunctionGroup is a class.

            **Expected Result:**

                * FunctionGroup is a class.

        2. Testing SWS_EM_02263: Check if the FunctionGroup class is a final class.

            **Expected Result:**

                * FunctionGroup is a final class.

        3. Testing SWS_EM_02323: Check if the Create method has the Exception Safety identifier "noexcept".

            **Expected Result:**

                * Create method has Exception Safety identifier "noexcept".

        4. Testing SWS_EM_02328: Check if the FunctionGroup move constructor has the Exception Safety identifier "noexcept".

            **Expected Result:**

                * FunctionGroup move constructor has the Exception Safety identifier "noexcept".

        5. Testing SWS_EM_02266: Check if the FunctionGroup destructor has the Exception Safety identifier "noexcept".

            **Expected Result:**

                * FunctionGroup destructor has the Exception Safety identifier "noexcept".

        6. Testing SWS_EM_02329: Check if the FunctionGroup Move assignment operator has the Exception Safety identifier "noexcept".

            **Expected Result:**

                *  FunctionGroup Move assignment operator has the Exception Safety identifier "noexcept".

        7. Testing SWS_EM_02267: Check if the FunctionGroup eq operator has the Exception Safety identifier "noexcept".

            **Expected Result:**

                * Eq operator has Exception Safety identifier "noexcept".

        8. Testing SWS_EM_02268: Check if the FunctionGroup uneq operator has the Exception Safety identifier "noexcept".

            **Expected Result:**

                * Uneq operator has Exception Safety identifier "noexcept".

        9. Testing SWS_EM_02321: Check if the FunctionGroup cannot be constructed with default constructor.

            **Expected Result:**

                * FunctionGroup cannot be constructed with default constructor.

        10. Testing SWS_EM_02322: Check if the FunctionGroup cannot be constructed with copy constructor.

            **Expected Result:**

                * FunctionGroup cannot be constructed with copy constructor.

        11. Testing SWS_EM_02328:  Check if the FunctionGroup can be constructed with move constructor.

            **Expected Result:**

                * FunctionGroup can be constructed with move constructor.

        12. Testing SWS_EM_02266:  Check if the FunctionGroup can be destructible.

            **Expected Result:**

                * FunctionGroup can be destructible.

        13. Testing SWS_EM_02327: Check if the FunctionGroup cannot use copy assignment operator.

            **Expected Result:**

                * FunctionGroup cannot use copy assignment operator.

        14. Testing SWS_EM_02329: Check if the FunctionGroup can use move assignment operator.

            **Expected Result:**

                * FunctionGroup can use move assignment operator.

        15. Testing SWS_EM_02267: Check if the FunctionGroup eq operator is a const method.

            **Expected Result:**

                * Eq operator is a const method.

        16. Testing SWS_EM_02268: Check if the FunctionGroup uneq operator is a const method.

            **Expected Result:**

                * Uneq operator is a const method.

        17. Testing SWS_EM_02323: Check that the return type of Create method is "ara::core::Result<FunctionGroup>"

            **Expected Result:**

                * The return type of Create method is "ara::core::Result<FunctionGroup>".

        18. Testing SWS_EM_02323:  Check that the FunctionGroup::Create method has a argument type of "ara::core::StringView".

            **Expected Result:**

                * FunctionGroup::Create method has a argument type of "ara::core::StringView".

        19. Testing SWS_EM_02323: Check if the FunctionGroup::Create is a static method.

            **Expected Result:**

                * FunctionGroup::Create is a static method.

        20. Testing SWS_EM_02267: Check the eq operator to compare with other FunctionGroup instance.

            **Expected Result:**

                * It is false if both FunctionGroups represent different meta-model elements.

        21. Testing SWS_EM_02268: Check the uneq operator to compare with other FunctionGroup instance.

            **Expected Result:**

                * It is true if both FunctionGroups represent different meta-model elements.


    **Post-conditions**

        - terminating any still running process related to this QT.


.. test-file:: 080005_ExM_function_group_header_mp_QT_report.xml
    :file: _bt/_test_reports/bt_logs/080005_ExM_function_group_header_mp_QT_report.xml
    :id: BT_080005_function_group_header_mp_QT
    :auto_suites:
    :auto_cases:                   