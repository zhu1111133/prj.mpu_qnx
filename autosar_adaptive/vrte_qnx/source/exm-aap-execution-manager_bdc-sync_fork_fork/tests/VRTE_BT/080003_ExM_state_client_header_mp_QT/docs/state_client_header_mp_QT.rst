080003_ExM_state_client_header_mp_QT
=====================================

.. test_spec:: 080003_ExM_state_client_header_mp_QT
   :id: TS_BT_State_client_header_mp
   :status: accepted
   :tests: SWS_EM_02542
   :tags: test_req_based

    This test shall verify the return type, the presence of the "noexcept" specifier and the correct returned result of the GetExecutionError function.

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

        **Business logic**

            Each requirement is tested by one or more tests, depending on the complexity of its syntax.

                * Requirement SWS_EM_02542: The return type, the presence of the "noexcept" specifier and the returned result of the GetExecutionError function are verified to be the desired ones.


    **Test Case Design**

        These requirements are tested using the GTest facilities.


    **Test Steps**


        1. Testing SWS_EM_02542: Verifying the presence of the "noexcept" specifier.

            **Expected Result:**

                * The "noexcept" specifier precedes the GetExecutionError function.

        2. Testing SWS_EM_02542: Verifying the return type of the GetExecutionError function.

            **Expected Result:**

                * The return type of the GetExecutionError function is "ara::core::Result< ara::exec::ExecutionErrorEvent >".

        3. Testing SWS_EM_02542: Verifying that the GetExecutionError function returns kCommunicationError when called from a non-STM process.

            **Expected Result:**

                * The returned result of the GetExecutionError function is kCommunicationError.

        4. Testing SWS_EM_02542:  Check that the StateClient::GetExecutionError method has a argument type of "const ara::exec::FunctionGroup&".

            **Expected Result:**

                * StateClient::GetExecutionError method has a argument type of "const ara::exec::FunctionGroup&".
                
    **Post-conditions**

        - terminating any still running process related to this QT.

.. test-file:: 080003_ExM_state_client_header_mp_QT_report.xml
    :file: _bt/_test_reports/bt_logs/080003_ExM_state_client_header_mp_QT_report.xml
    :id: BT_080003_state_client_header_mp_QT
    :auto_suites:
    :auto_cases:                   