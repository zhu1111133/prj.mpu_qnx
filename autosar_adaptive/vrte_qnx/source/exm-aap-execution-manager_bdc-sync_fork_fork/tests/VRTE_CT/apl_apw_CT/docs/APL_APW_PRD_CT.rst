APL_APW_PRD_CT
**************
.. test_spec:: APL_APW_PRD_CT
    :id: TS_COMPONENT_APL_APW_PRD
    :status: accepted
    :tests: SC_EXM_APL, SC_EXM_APW, SC_EXM_PRD_BASE, SC_EXM_LOG, SC_EXM_UTILS, SC_EXM_REP
    :tags: test_interface, test_equi_class, test_fault_inj

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes
            are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating that the
            functional aspects of each component are working as expected.
            There are two equivalence classes, where applicable: calling methods either with a valid AppInstId or an invalid AppInstId.
            Testing with fault injection technique is based on setting mocked expectations to return errors, where applicable.
            The testing technique is based on:

                - GTest for running the tests and asserting the correct results;
                - GMock for setting expectations on mock interfaces/objects;
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

        **Test suite**

            Description:

                Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
                In the following test suite, real objects from the following components are integrated: ApplicationLauncher, ApplicationWorker,
                StateNotification, StateReporter. Further, there are included mock dependencies which ease the way to achieve the desired result.
                In Setup and Teardown methods of the test class could be found initializations or different pre-actions/post-actions of the test.

            1. IProcess Interface

                **Test cases**
 
                    1.1 running method (Running)
 
                        Input: real StateReporter calls DirectReportState with StateNotification::Type::RUNNING.

                        **Test steps**

                           1. Call Start on stateReporter and appWorker;
                             | Expected result: both calls return OK;
                           2. Call EXPECT_CALL on mocks with appropriate return values: mockStaticDataAccessor, mockPropertiesAccessor, mockTimeoutServer, mockTimeout, mockExecutor;
                             | Expected result: mocks are being called as setup;
                           3. Call StartAppInst on appInstanceController;
                             | Expected result: method returns OK;
                           4. Call DirectReportState on stateReporter with StateNotification::Type::RUNNING;
                             | Expected result: ApplicationLauncher::running method is called and as a result the return value is StdReturnType::OK;

                        Expected logs::

                            - [CT-DEBUG] ApplicationLauncher::running successfully executed
                            
                    1.2 terminating method (TerminatingTerminated)
 
                        Input: real StateReporter calls DirectReportState with StateNotification::Type::TERMINATING.

                        **Test steps**

                           1. Call Start on stateReporter and appWorker;
                             | Expected result: both calls return OK;
                           2. Call EXPECT_CALL on mocks with appropriate return values: mockStaticDataAccessor, mockPropertiesAccessor, mockTimeoutServer, mockTimeout, mockExecutor;
                             | Expected result: mocks are being called as setup;
                           3. Call StartAppInst on appInstanceController;
                             | Expected result: method returns OK;
                           4. Call DirectReportState on stateReporter with StateNotification::Type::TERMINATING;
                             | Expected result: ApplicationLauncher::terminating method is called and as a result the return value is StdReturnType::OK;

                        Expected logs::

                            - [CT-DEBUG] ApplicationLauncher::terminating successfully executed

                    1.3 terminated method (TerminatingTerminated)
 
                        Input: real StateReporter calls DirectReportState with StateNotification::Type::TERMINATED.

                        **Test steps**

                           1. Call Start on stateReporter and appWorker;
                             | Expected result: both calls return OK;
                           2. Call EXPECT_CALL on mocks with appropriate return values: mockStaticDataAccessor, mockPropertiesAccessor, mockTimeoutServer, mockTimeout, mockExecutor;
                             | Expected result: mocks are being called as setup;
                           3. Call StartAppInst on appInstanceController;
                             | Expected result: method returns OK;
                           4. Call DirectReportState on stateReporter with StateNotification::Type::TERMINATED;
                             | Expected result: ApplicationLauncher::terminated method is called and as a result the return value is StdReturnType::OK;

                        Expected logs::

                            - [CT-DEBUG] ApplicationLauncher::terminated successfully executed

                    1.4 GetApplicationState method (Running)

                        Input: real StateReporter calls DirectReportState with StateNotification::Type::RUNNING,
                        which calls StateNotification::Send, which finally calls GetApplicationState method.

                        **Test steps**

                           1. Call Start on stateReporter and appWorker;
                             | Expected result:  both calls return OK;
                           2. Call EXPECT_CALL on mocks with appropriate return values: mockStaticDataAccessor, mockPropertiesAccessor, mockTimeoutServer, mockTimeout, mockExecutor;
                             | Expected result:  mocks are being called as setup;
                           3. Call StartAppInst on appInstanceController;
                             | Expected result:  method returns OK;
                           4. Call DirectReportState on stateReporter with StateNotification::Type::RUNNING;
                             | Expected result:  ApplicationLauncher::GetApplicationState method is called and as a result the return value is StdReturnType::OK;

                        Expected logs::

                            - [CT-DEBUG] ApplicationLauncher::GetApplicationState successfully executed
                    
                    1.5 ErrorReportForNonexistentAppInstId

                        Input: real StateReporter calls DirectReportState with non-existent AppInstId.

                        **Test steps**

                           1. Call Start on stateReporter and appWorker;
                             | Expected result:  both calls return OK;
                           2. Call EXPECT_CALL on mocks with appropriate return values: mockStaticDataAccessor, mockPropertiesAccessor, mockTimeoutServer, mockTimeout, mockExecutor;
                             | Expected result:  mocks are being called as setup;
                           3. Call StartAppInst on appInstanceController;
                             | Expected result:  method returns OK;
                           4. Call DirectReportState on stateReporter with non-existent AppInstId and StateNotification::Type::RUNNING;
                             | Expected result: DirectReportState returns StdReturnType::INVALID_ARGUMENTS.
                           Verify that mockCriticalError has method report called with StdReturnType::INVALID_ARGUMENTS.

                        Expected logs::

                            - [ERROR] - GetApplicationState() - Not able to find application Process 'dummyApp' with id=44

                    1.6 ErrorAppReportsRunningTwiceConsecutively

                        Input: real StateReporter calls DirectReportState with StateNotification::Type::RUNNING twice consecutively.

                        **Test steps**

                            1. Call Start on stateReporter and appWorker;
                              | Expected result: both calls return OK;
                            2. Call EXPECT_CALL on mocks with appropriate return values: mockStaticDataAccessor, mockPropertiesAccessor, mockTimeoutServer, mockTimeout, mockExecutor;
                              | Expected result: mocks are being called as setup;
                            3. Call StartAppInst on appInstanceController;
                              | Expected result: method returns OK;
                            4. Call DirectReportState on stateReporter with StateNotification::Type::RUNNING;
                              | Expected result: ApplicationLauncher::GetApplicationState method is called and as a result the return value is StdReturnType::OK;
                            5. Call DirectReportState on stateReporter with StateNotification::Type::RUNNING again;
                              | Expected result: ApplicationLauncher::GetApplicationState method is called and as a result the return value is StdReturnType::INVALID_ARGUMENTS;

                        Expected logs::

                            - [INFO]  - Successfully changed to state RUNNING in 1 ms for Process 'dummyApp' with id=42
                            - [ERROR] - StateNotification::Send - process cannot be set to RUNNING state from any state other than INITIALIZING

.. test-file:: APL_APW_PRD_CT_report.xml
    :file: _ct/_test_reports/ct_reports/APL_APW_PRD_CT_report.xml
    :id: CT_APL_APW_PRD_INTERACTIONS
    :auto_suites:
    :auto_cases:
