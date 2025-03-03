080002_ExM_Mgmt_error_codes_mp_QT
=====================================

.. test_spec:: 080002_ExM_Mgmt_error_codes_mp_QT
   :id: TS_BT_Execution_client_mgmt_error_codes
   :status: accepted
   :tests: SWS_EM_02281
   :tags: test_req_based

    This test shall test the values of the different error types contained in the ExecErrc enum class.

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
            
                * Requirement SWS_EM_02281: The values of all error types contained in the ExecErrc enum class are verified individually to be the desired ones.


    **Test Case Design**

        The values of these error types are tested using the GTest facilities.



    **Test Steps**


        1. Testing SWS_EM_02281: Verifying the values of all the error types contained in the ExecErrc enum class

            **Expected Result:**

                * The value of kGeneralError is 1 

                * The value of kInvalidArguments is 2 

                * The value of kCommunicationError is 3 

                * The value of kMetaModelError is 4 

                * The value of kCancelled is 5 

                * The value of kFailed is 6

                * The value of kFailedUnexpectedTerminationOnExit is 7
                
                * The value of kFailedUnexpectedTerminationOnEnter is 8

                * The value of kInvalidTransition is 9 

                * The value of kAlreadyInState is 10 

                * The value of kInTransitionToSameState is 11 

                * The value of kNoTimeStamp is 12 

                * The value of kCycleOverrun is 13

    **Post-conditions**

        - terminating any still running process related to this QT.


.. test-file:: 080002_ExM_Mgmt_error_codes_mp_QT_report.xml
    :file: _bt/_test_reports/bt_logs/080002_ExM_Mgmt_error_codes_mp_QT_report.xml
    :id: BT_080002_Mgmt_error_codes_mp_QT
    :auto_suites:
    :auto_cases:           