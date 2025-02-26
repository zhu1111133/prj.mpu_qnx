080008_ExM_exec_error_domain_header_mp_QT
==========================================

.. test_spec:: 080008_ExM_exec_error_domain_header_mp_QT
   :id: TS_QT_exec_error_domain_header_mp
   :status: accepted
   :tests: SWS_EM_02281, SWS_EM_02282, SWS_EM_02283, SWS_EM_02284, SWS_EM_02286, SWS_EM_02287, SWS_EM_02288, SWS_EM_02289, SWS_EM_02290, SWS_EM_02291, SWS_EM_02292
   :tags: test_req_based

    This test shall test the syntax of the class definitions, constructors, destructors and methods from the exec_error_domain.h file.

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

          - Each requirement is tested by one or more tests, depending on the complexity of its syntax

                - Requirement SWS_EM_02281: Test that the declaration of the ara::exec::ExecErrc enumeration is correct.
                - Requirement SWS_EM_02282: Test that the declaration of the ara::exec::ExecException class is correct.
                - Requirement SWS_EM_02283: Test that the declaration of the ara::exec::ExecException constructor is correct.
                - Requirement SWS_EM_02284: Test that the declaration of the ara::exec::ExecErrorDomain class is correct.
                - Requirement SWS_EM_02286: Test that the declaration of the ara::exec::ExecErrorDomain constructor is correct.
                - Requirement SWS_EM_02287: Test that the declaration of the ara::exec::ExecErrorDomain::Name function is correct.
                - Requirement SWS_EM_02288: Test that the declaration of the ara::exec::ExecErrorDomain::Message function is correct.
                - Requirement SWS_EM_02289: Test that the declaration of the ara::exec::ExecErrorDomain::ThrowAsException function is correct.
                - Requirement SWS_EM_02290: Test that the declaration of the ara::exec::GetExecErrorDomain function is correct.
                - Requirement SWS_EM_02291: Test that the declaration of the ara::exec::MakeErrorCode function is correct.
                - Requirement SWS_EM_02292: Test that the definition of the ara::exec::Name function is correct.

    **Test Case Design**

        Test the class definition, constructors, destructors, and methods declared in the ErrorDomain class using GTest and metaprogramming features.
        Verify the followings:
            - Syntax
            - Exception safety
            - Return type of the methods

    **Test Steps**

        1a. Testing SWS_EM_02281: Test that the ExecErrc object is an enumeration.

            **Expected Result:**

                * ExecErrc is an enumeration.

        1b. Testing SWS_EM_02281: Test that ExecErrc is of type ara::core::ErrorDomain::CodeType.

            **Expected Result:**

                * ExecErrc is of type ara::core::ErrorDomain::CodeType.

        1c. Testing SWS_EM_02281: Test that the ExecErrc enumeration contains kGeneralError.

            **Expected Result:**

                * The ExecErrc enumeration contains an entry of kGeneralError and that the value is 1.

        1d. Testing SWS_EM_02281: Test that the ExecErrc enumeration contains kCommunicationsError.

            **Expected Result:**

                * The ExecErrc enumeration contains an entry of kCommunicationsError and that the value is 3.

        1e. Testing SWS_EM_02281: Test that the ExecErrc enumeration contains kMetaModelError.

            **Expected Result:**

                * The ExecErrc enumeration contains an entry of kMetaModelError and that the value is 4.

        1f. Testing SWS_EM_02281: Test that the ExecErrc enumeration contains kCancelled.

            **Expected Result:**

                * The ExecErrc enumeration contains an entry of kCancelled and that the value is 5.

        1g. Testing SWS_EM_02281: Test that the ExecErrc enumeration contains kFailed.

            **Expected Result:**

                * The ExecErrc enumeration contains an entry of kFailed and that the value is 6.

        1h. Testing SWS_EM_02281: Test that the ExecErrc enumeration contains kFailedUnexpectedTerminationOnEnter.

            **Expected Result:**

                * The ExecErrc enumeration contains an entry of kFailedUnexpectedTerminationOnEnter and that the value is 8.

        1i. Testing SWS_EM_02281: Test that the ExecErrc enumeration contains kInvalidTransition.

            **Expected Result:**

                * The ExecErrc enumeration contains an entry of kInvalidTransition and that the value is 9.

        1j. Testing SWS_EM_02281: Test that the ExecErrc enumeration contains kAlreadyInState.

            **Expected Result:**

                * The ExecErrc enumeration contains an entry ofkAlreadyInState and that the value is 10.

        1k. Testing SWS_EM_02281: Test that the ExecErrc enumeration contains kInTransitionToSameState.

            **Expected Result:**

                * The ExecErrc enumeration contains an entry of kInTransitionToSameState and that the value is 11.

        1l. Testing SWS_EM_02281: Test that the ExecErrc enumeration contains kNoTimeStamp.

            **Expected Result:**

                * The ExecErrc enumeration contains an entry of kNoTimeStamp and that the value is 12.

        1m. Testing SWS_EM_02281: Test that the ExecErrc enumeration contains kCycleOverrun.

            **Expected Result:**

                * The ExecErrc enumeration contains an entry of kCycleOverrun and that the value is 13.

        1n. Testing SWS_EM_02281: Test that the ExecErrc enumeration contains kIntegrityOrAuthenticityCheckFailed.

            **Expected Result:**

                * The ExecErrc enumeration contains an entry of kIntegrityOrAuthenticityCheckFailed and that the value is 14.

        2a. Testing SWS_EM_02282: Test that the ExecException object is a class.

            **Expected Result:**

                * The ExecException class is a class.

        2b. Testing SWS_EM_02282: Test that the ExecException class inherits from ara::core::Exception.

            **Expected Result:**

                * The the ExecException class inherits from ara::core::Exception.

        3a. Testing SWS_EM_02283: Test that the ExecException constructor is a function.

            **Expected Result:**

                * The ExecException constructor is a function.

        3b. Testing SWS_EM_02283: Test that the ExecException constructor takes the correct parameter(s).

            **Expected Result:**

                * The ExecException constructor takes a single ara::core::ErrorCode enumeration value.
                * A parameter of any other type is not automatically converted.
                * Test that the parameter is declared with the "explicit" keyword.

        3c. Testing SWS_EM_02283: Test that the ExecException constructor has the correct properties.

            **Expected Result:**

                * The ExecException constructor has the Exception Safety identifier "noexcept".

        4a. Testing SWS_EM_02284: Test that the ExecErrorDomain object is a class.

            **Expected Result:**

                * The ExecErrorDomain class is a class.

        4b. Testing SWS_EM_02284: Test that the ExecErrorDomain class inherits from ara::core::ErrorDomain.

            **Expected Result:**

                * The ExecErrorDomain class inherits from ara::core::ErrorDomain.

        4c. Testing SWS_EM_02284: Test that the ExecErrorDomain object has an ID of 0x8000'0000'0000'0202.

            **Expected Result:**

                * The ExecErrorDomain object has an ID of 0x8000'0000'0000'0202.

        4d. Testing SWS_EM_02284: Test that the ExecErrorDomain object cannot be further declared.

            **Expected Result:**

                * The ExecErrorDomain object is declared with the qualifier "final".

        5a. Testing SWS_EM_02286: Test that the ExecErrorDomain constructor is a function.

            **Expected Result:**

                * The ExecErrorDomain constructor is a function.

        5b. Testing SWS_EM_02286: Test that the ExecErrorDomain constructor has the correct properties.

            **Expected Result:**

                * The ExecErrorDomain constructor has the Exception Safety identifier "noexcept".

        6a. Testing SWS_EM_02287: Test that the Name object is a function.

            **Expected Result:**

                * The Name function is a function.

        6b. Testing SWS_EM_02287: Test that the Name function is correct.

            **Expected Result:**

                * The Name function returns a pointer to a const char.

        6c. Testing SWS_EM_02287: Test that the Name function has the correct properties.

            **Expected Result:**

                * The Name function is declared with the Exception Safety identifier "noexcept".
                * The Name function is declared with the "const" qualifier.
                * Note that it is not possible (or relevant) to test for the "override" qualifier.

        7a. Testing SWS_EM_02288: Test that the Message object is a function.

            **Expected Result:**

                * The Message function is a function.

        7b. Testing SWS_EM_02288: Test that the Message function is correct.

            **Expected Result:**

                * The Message function returns a pointer to a const char.

        7c. Testing SWS_EM_02288: Test that the Message function has the correct properties.

            **Expected Result:**

                * The Message function is declared with the Exception Safety identifier "noexcept".
                * The Message function is declared with the "const" qualifier.
                * Note that it is not possible (or relevant) to test for the "override" qualifier.

        8a. Testing SWS_EM_02289: Test that the ThrowAsException object is a function.

            **Expected Result:**

                * The ThrowAsException function is a function.

        8b. Testing SWS_EM_02289: Test that the ThrowAsException function takes the correct parameter(s).

            **Expected Result:**

                * The ThrowAsException function takes a single const ara::core::ErrorCode reference.

        8c. Testing SWS_EM_02289: Test that the ThrowAsException function has the correct properties.

            **Expected Result:**

                * The ThrowAsException function does NOT have the Exception Safety identifier "noexcept".
                * The ThrowAsException function is declared with the "const" qualifier.
                * Note that it is not possible (or relevant) to test for the "override" qualifier.

        9a. Testing SWS_EM_02290: Test that the GetExecErrorDomain object is a function.

            **Expected Result:**

                * The GetExecErrorDomain function is a function.

        9b. Testing SWS_EM_02290: Test that the GetExecErrorDomain function is correct.

            **Expected Result:**

                * The GetExecErrorDomain function returns a reference to a const ErrorDomain object.

        9c. Testing SWS_EM_02290: Test that the GetExecErrorDomain function has the correct properties.

            **Expected Result:**

                * The GetExecErrorDomain function has the Exception Safety identifier "noexcept".

        10a. Testing SWS_EM_02291: Test that the MakeErrorCode object is a function.

            **Expected Result:**

                * The MakeErrorCode function is a function.

        10b. Testing SWS_EM_02291: Test that the MakeErrorCode function is correct.

            **Expected Result:**

                * The MakeErrorCode function returns an ErrorCode object.

        10c. Testing SWS_EM_02291: Test that the MakeErrorCode function has the correct properties.

            **Expected Result:**

                * The MakeErrorCode function has the Exception Safety identifier "noexcept".

        11a. Testing SWS_EM_02292: Test that the Name function operation is correct.

            **Expected Result:**

                * The Name function returns a pointer to a NULL-terminated const char string of "Exec".

        11b. Testing SWS_EM_02292: Test that The return type of the ThrowAsException function is void.

            **Expected Result:**

                * The return type of the ThrowAsException function is void.

        12a. Testing SWS_EM_02291:  Check that the MakeErrorCode method has a argument type of "ara::exec::ExecErrc".

            **Expected Result:**

                * The MakeErrorCode method has a argument type of "ara::exec::ExecErrc".

        12b. Testing SWS_EM_02291:  Check that the MakeErrorCode method has a argument type of "ara::core::ErrorDomain::SupportDataType".

            **Expected Result:**

                * The MakeErrorCode method has a argument type of "ara::core::ErrorDomain::SupportDataType".

        13a. Testing SWS_EM_02288:  Check that the ExecErrorDomain::Message method has a argument type of "ara::core::ErrorDomain::CodeType".

            **Expected Result:**

                * The ExecErrorDomain::Message method has a argument type of "ara::core::ErrorDomain::CodeType".

    **Post-conditions**

        - Terminating any still running process related to this QT.


.. test-file:: 080008_ExM_exec_error_domain_header_mp_QT_report.xml
    :file: _bt/_test_reports/bt_logs/080008_ExM_exec_error_domain_header_mp_QT_report.xml
    :id: BT_080008_error_domain_header_mp_QT
    :auto_suites:
    :auto_cases: