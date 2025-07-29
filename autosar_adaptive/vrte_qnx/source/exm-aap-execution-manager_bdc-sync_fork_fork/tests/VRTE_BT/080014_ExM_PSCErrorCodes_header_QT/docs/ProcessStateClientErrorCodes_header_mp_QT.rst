ProcessStateClientErrorCodes_header_mp_QT
=========================================

.. test_spec:: 080014_ExM_PSCErrorCodes_header_QT
   :id: TS_BT_PSCErrorCodes_header_mp
   :status: accepted
   :tests: SWS_EM_EXT_239952, SWS_EM_EXT_239953, SWS_EM_EXT_239954, SWS_EM_EXT_239955, SWS_EM_EXT_239956, SWS_EM_EXT_239957, SWS_EM_EXT_239958, SWS_EM_EXT_239959, SWS_EM_EXT_239960
   :tags: test_req_based

    This test shall verify the implementation of the class definitions, constructors, destructors and methods within ProcessStateClientErrorCodes.hpp against the corresponding software specifications. 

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

        **Configuration**
          - None

        **Business logic for applications**

          - Each requirement is verified by one or more tests, depending on the complexity of the implementation
                
                - Requirement SWS_EM_EXT_239952: It is tested that ExecException is a class.
                - Requirement SWS_EM_EXT_239953: Test that the declaration of the exm::psc::ExecException constructor is correct. 
                - Requirement SWS_EM_EXT_239954: It is tested that ProcessStateClientErrDomain is a final class..
                - Requirement SWS_EM_EXT_239954: Test that the declaration of the exm::psc::ProcessStateClientErrDomain class is correct.
                - Requirement SWS_EM_EXT_239955: Test that the declaration of the exm::psc::ProcessStateClientErrDomain constructor is correct.
                - Requirement SWS_EM_EXT_239956: Test that the declaration of the exm::psc::ProcessStateClientErrDomain::Name function is correct.
                - Requirement SWS_EM_EXT_239957: Test that the declaration of the exm::psc::ProcessStateClientErrDomain::Message function is correct.
                - Requirement SWS_EM_EXT_239958: Test that the declaration of the exm::psc::ProcessStateClientErrDomain::ThrowAsException function is correct.
                - Requirement SWS_EM_EXT_239959: Test that the declaration of the exm::psc::GetProcessStateClientErrDomain function is correct.
                - Requirement SWS_EM_EXT_239960: Test that the declaration of the exm::psc::MakeErrorCode function is correct.

    **Test Case Design**

        Test the class definition, constructors, destructors, and methods declared in the ErrorDomain class using GTest and metaprogramming features.
        Verify the followings:
            - Syntax
            - Exception safety
            - Return type of the methods

    **Test Steps**


        1. Testing SWS_EM_EXT_239952: Test that the ExecException object is a class.

            **Expected Result:**

                * The ExecException class is a class.

        2. Testing SWS_EM_EXT_239954: Test that the ProcessStateClientErrDomain class inherits from ara::core::Exception.

            **Expected Result:**

                * The the ProcessStateClientErrDomain class inherits from ara::core::Exception.

        3. Testing SWS_EM_EXT_239953: Test that the ExecException constructor is a function.

            **Expected Result:**

                * The ExecException constructor is a function.

        4. Testing SWS_EM_EXT_239955: Test that the ExecException constructor takes the correct parameter(s).

            **Expected Result:**

                * The ExecException constructor takes a single ara::core::ErrorCode enumeration value.
                * A parameter of any other type is not automatically converted.
                * Test that the parameter is declared with the "explicit" keyword.

        5. Testing SWS_EM_02283: Test that the ExecException constructor has the correct properties.

            **Expected Result:**

                * The ExecException constructor has the Exception Safety identifier "noexcept".


        6. Testing SWS_EM_EXT_239954: Test that the ProcessStateClientErrDomain class inherits from ara::core::ErrorDomain.

            **Expected Result:**

                * The ProcessStateClientErrDomain class inherits from ara::core::ErrorDomain.


        7. Testing SWS_EM_EXT_239954: Test that the ProcessStateClientErrDomain object cannot be further declared.

            **Expected Result:**

                * The ProcessStateClientErrDomain object is declared with the qualifier "final".

        8. Testing SWS_EM_EXT_239955: Test that the ProcessStateClientErrDomain constructor is a function.

            **Expected Result:**

                * The ProcessStateClientErrDomain constructor is a function.

        9. Testing SWS_EM_EXT_239955: Test that the ProcessStateClientErrDomain constructor has the correct properties.

            **Expected Result:**

                * The ProcessStateClientErrDomain constructor has the Exception Safety identifier "noexcept".

        10. Testing SWS_EM_EXT_239956: Test that the Name object is a function.

            **Expected Result:**

                * The Name function is a function.

        11. Testing SWS_EM_EXT_239956: Test that the Name function is correct.

            **Expected Result:**

                * The Name function returns a pointer to a const char.

        12. Testing SWS_EM_EXT_239956: Test that the Name function has the correct properties.

            **Expected Result:**

                * The Name function is declared with the Exception Safety identifier "noexcept".
                * The Name function is declared with the "const" qualifier.
                * Note that it is not possible (or relevant) to test for the "override" qualifier.

        13. Testing SWS_EM_EXT_239957: Test that the Message object is a function.

            **Expected Result:**

                * The Message function is a function.

        14. Testing SWS_EM_EXT_239957: Test that the Message function is correct.

            **Expected Result:**

                * The Message function returns a pointer to a const char.

        15. Testing SWS_EM_EXT_239957: Test that the Message function has the correct properties.

            **Expected Result:**

                * The Message function is declared with the Exception Safety identifier "noexcept".
                * The Message function is declared with the "const" qualifier.
                * Note that it is not possible (or relevant) to test for the "override" qualifier.

        16. Testing SWS_EM_EXT_239958: Test that the ThrowAsException object is a function.

            **Expected Result:**

                * The ThrowAsException function is a function.

        17. Testing SWS_EM_EXT_239958: Test that the ThrowAsException function takes the correct parameter(s).

            **Expected Result:**

                * The ThrowAsException function takes a single const ara::core::ErrorCode reference.

        18. Testing SWS_EM_EXT_239958: Test that the ThrowAsException function has the correct properties.

            **Expected Result:**

                * The ThrowAsException function does NOT have the Exception Safety identifier "noexcept".
                * The ThrowAsException function is declared with the "const" qualifier.
                * Note that it is not possible (or relevant) to test for the "override" qualifier.

        19. Testing SWS_EM_EXT_239959: Test that the GetProcessStateClientErrDomain object is a function.

            **Expected Result:**

                * The GetProcessStateClientErrDomain function is a function.

        20. Testing SWS_EM_EXT_239959: Test that the GetProcessStateClientErrDomain function is correct.

            **Expected Result:**

                * The GetProcessStateClientErrDomain function returns a reference to a const ErrorDomain object.

        21. Testing SWS_EM_EXT_239959: Test that the GetProcessStateClientErrDomain function has the correct properties.

            **Expected Result:**

                * The GetProcessStateClientErrDomain function has the Exception Safety identifier "noexcept".

        22. Testing SWS_EM_EXT_239960: Test that the MakeErrorCode object is a function.

            **Expected Result:**

                * The MakeErrorCode function is a function.

        23. Testing SWS_EM_EXT_239960: Test that the MakeErrorCode function is correct.

            **Expected Result:**

                * The MakeErrorCode function returns an ErrorCode object.

        24. Testing SWS_EM_EXT_239960: Test that the MakeErrorCode function has the correct properties.

            **Expected Result:**

                * The MakeErrorCode function has the Exception Safety identifier "noexcept".

    **Post-conditions**

        - Terminating any still running process related to this QT.


.. test-file:: 080014_ExM_PSCErrorCodes_header_QT_report.xml
    :file: _bt/_test_reports/bt_logs/080014_ExM_PSCErrorCodes_header_QT_report.xml
    :id: BT_080014_PSCErrorCodes_header_mp_QT
    :auto_suites:
    :auto_cases:
