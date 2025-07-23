EXCLT_CT
********
.. test_spec:: EXCLT_CT
    :id: TS_COMPONENT_EXCLT
    :status: accepted
    :tests:  SC_EXM_EXCLT, SC_EXM_PRD_BASE,  SC_ARA_EXEC_EXECUTION_CLIENT, SC_EXM_UTILS
    :tags: test_interface, test_equi_class, test_boundary, test_fault_inj

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating that the functional aspects of each component are working as expected.

            In the current CT, because the Execution Client component belongs to a library used by EXM clients, the GTest simulates an external process that calls the Execution Client's interfaces. 
            The testing technique is based on:

                - GTest for running the tests and asserting the correct results;
                - GMock for setting expectations on mock interfaces/objects;
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

        **Test suite**

            1. IExecutionClient Interface
    
                Description:
                
                    Create the IExecutionClient_CT class which consists of the real ExecutionClient and StateReporter objects, related to the components under test.
                    Further, there are included mock dependencies which ease the way to achieve the desired result. The mocked classes are ICriticalError, IFileDescriptor and IProcess.
                    In the Setup and Teardown methods of the test class, the environment variable EXE_CLIENT_ENV_VAR is initialized and de-initialized and the State Reporter thread methods are called. 
                    
                    As a precondition, the test (seen as the process that reports its state) is associated with FIRST_VALID_ID. This is used in the env var setting, which will allow the connection between exm and ExecutionClient to report the status of the process, but also the response from EXM to the received report.   
    
                    **Test steps**
    
                        1. Create test fixtures for the methods under test: ReportExecutionState;
                        2. Set expectations on the mock dependencies;
                        3. Initiate a call which will trigger the ReportExecutionState;
                        4. Assert the method result to be successful.
    
                    **Test cases**
    
                        1.1 ReportExecutionStateValidInput
    
                            Input: test calls ReportExecutionState method with the ara::exec::ExecutionState::kRunning

                            **Test steps**

                                1. Set expectations on the mock dependency mockFileDescriptor;
                                  | Expected result: mockFileDescriptor SetProcessEnv is being called as setup;
                                2. Call PrepareProcess on stateReporter with AppInstId::FIRST_VALID_ID;
                                  | Expected result: Call returns StdReturnType::OK;
                                3. Call ReportClientFeedback on stateReporter with AppInstId::FIRST_VALID_ID and StdReturnType::OK;
                                  | Expected result: Call returns StdReturnType::OK;
                                4. Call ReportExecutionState method with ara::exec::ExecutionState::kRunning which receives an answer from real StareReporter via ReportClientFeedback method;
                                  | Expected result: ReportClientFeedback method returns an ara::core::Result<void> object that has a value;

                        1.2 ReportExecutionStateInvalidInput     

                            Input: test calls ReportExecutionState method with an invalid argument

                            **Test steps**

                                1. Set expectations on the mock dependency mockFileDescriptor;
                                  | Expected result: mockFileDescriptor SetProcessEnv is being called as setup;
                                2. Call PrepareProcess on stateReporter with AppInstId::FIRST_VALID_ID;
                                  | Expected result: Call returns StdReturnType::OK;
                                3. Call ReportExecutionState method which receive an answer from real StareReporter via ReportClientFeedback method;
                                  | Expected result: ReportClientFeedback method returns ara::exec::ExecErrc::kGeneralError;

.. test-file:: ExecutionClient_CT_report.xml
    :file: _ct/_test_reports/ct_reports/ExecutionClient_CT_report.xml
    :id: EXECUTION_CLIENT_CT
    :auto_suites:
    :auto_cases:                         
