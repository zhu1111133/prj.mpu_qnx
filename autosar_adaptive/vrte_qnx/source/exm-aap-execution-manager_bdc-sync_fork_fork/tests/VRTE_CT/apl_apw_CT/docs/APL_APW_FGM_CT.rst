APL_APW_FGM_CT
**************
.. test_spec:: APL_APW_FGM_CT
    :id: TS_COMPONENT_APL_APW_FGM
    :status: accepted
    :tests: SC_EXM_APL, SC_EXM_APW, SC_EXM_FGM, SC_EXM_LOG, SC_EXM_UTILS, SC_EXM_REP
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

        **Test suites**

            Description:

                Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
                In the following 2 test suites, real objects from the following components are integrated: ApplicationLauncher, ApplicationWorker,
                FunctionGroupManager. Further, there are included mock dependencies which ease the way to achieve the desired result.
                In Setup and Teardown methods of the test class could be found initializations or different pre-actions/post-actions of the test.

            1. IAppInstanceWorker Interface

                **Test steps**

                    1. Create test fixtures for the methods under test;
                    2. Set expectations on the mock dependencies;
                    3. Initiate a call which will trigger the method under test;
                    4. Assert the method result to be successful.

                **Test cases**

                    1.1 StartAppInst method (StartStopAppInst)

                        Input: real AppInstanceController object calls StartAppInst method.

                        **Test steps**
                           1. Check that the state of the system is not started;
                             | Expected result: appWorker not started;
                           2. Start appWorker;
                             | Expected result: appWorkder start call returns OK;
                           3. Set an expectation on mockStaticDataAccessor for methods `GetNumberOfRestartAttempts`, `GetListOfFuncGroupIdsByAppId`, `GetListOfAppInstanceIDs` to be called;
                           4. Set an expectation on mockPropertiesAccessor for methods:
                               * `IsAssignedMoreThanOneFg`,
                               * `GetAppInfo`,
                               * `GetAppDependencies`,
                               * `GetAppResolvers`,
                               * `GetProcessRegisteredFuncGroup` and
                               * `GetProcessState`
                               to be called;
                           5. Set an expectation on mockTimeoutServer for methods `GetNew` to be called;
                           6. Set an expectation on mockTimeout for methods `Start`, `Cancel` and `spawn` to be called;
                           7. Initiate a call which will trigger the method under test: StartAppInst
                              | Expected result: StartAppInst method returns StdReturnType::OK.

                        Expected logs::

                            - [DEBUG] - FGM::AppInstanceController::StartAppInst(app=42)
                            - [DEBUG] - FGM::AppInstanceController::StartAppInst - request start from app launcher
                            - [INFO]  - Initiate a start request for Process 'dummyApp' with id=42
                            - [INFO]  - State is IDLE for  Process 'dummyApp' with id=42
                            - [INFO]  - Successfully changed to state RUNNING in 0 ms for Process 'dummyApp' with id=42

                    1.2 StopAppInst method (StartStopAppInst)

                        Input: real AppInstanceController object calls StopAppInst method.

                        **Test steps**

                            1. Set an expectation on mockTimeout for method `Start` to be called;
                            2. Set an expectation on mockExecutor for method `terminate` to be called;
                            3. Initiate a call which will trigger the method under test: StopAppInst;
                              | Expected result: StopAppInst method returns StdReturnType::OK;
                            4. Call `Cancel` on appWorker;
                              | Expected result: cancel call returned OK;
                            5. Call `Join` on appWorker;
                              | Expected result: appWorker join call returned OK.

                        Expected logs::

                            - [DEBUG] - FGM::AppInstanceController::StopAppInst(app=42,noOfFuncGroupRequesters=1,numberOfRestarts=0)
                            - [INFO]  - Initiate a stop request for Process 'dummyApp' with id=42
                            - [INFO]  - ApplicationInstance::initiateStop() - previous_operation(-1) Process 'dummyApp' with id=42
                            - [INFO]  - ApplicationInstance::initiateStopInternal() - state(3) Process 'dummyApp' with id=42
                            - [INFO]  - ApplicationInstance::terminateIfPossible() - call terminate Process 'dummyApp' with id=42

                    1.3 StartCheckingForUnexpectedTermination method (StartCheckingForUnexpectedTermination)

                        Input: real AppInstanceController object calls StartCheckingForUnexpectedTermination method.

                        **Test steps**

                           1. Set expectations on the mock dependencies;
                             | Expected result: GetNew is called on mockTimeoutServer.
                           2. StartCheckingForUnexpectedTermination is called on appInstanceController.
                             | Expected result: StartCheckingForUnexpectedTermination method returns StdReturnType::OK.

                        Expected logs::

                            - [DEBUG] - FGM::AppInstanceController::VerifyUnexpectedTermination
                            - [INFO]  - Initiate a checking for unexpected termination for Process 'dummyApp' with id=42

                    1.4 StartStopAppInstFailure

                        Input: real AppInstanceController object calls StartAppInst and StopAppInst methods;
                        GetNew mock of mockTimeoutServer is set to return StdReturnType::GENERAL_ERROR.

                        **Test steps**

                           1. Check that the state of the system is not started;
                             | Expected result: appWorker not started;
                           2. Start appWorker;
                             | Expected result: appWorkder start call returns OK;
                           3. Set an expectation on mockCriticalError for method `report` to be called; 
                           4. Set an expectation on mockStaticDataAccessor for methods `GetNumberOfRestartAttempts`, `GetListOfFuncGroupIdsByAppId`, `GetListOfAppInstanceIDs` to be called;
                           5. Set an expectation on mockPropertiesAccessor for methods:
                               * `IsAssignedMoreThanOneFg`,
                               * `GetAppInfo`,
                               * `GetAppDependencies`,
                               * `GetAppResolvers`,
                               * `GetProcessRegisteredFuncGroup` and
                               * `GetProcessState`
                               to be called;
                           6. Set an expectation on mockTimeoutServer for methods `GetNew` to be called;
                           7. Set an expectation on mockTimeout for methods `Start` and `Cancel` 
                           8. Set an expectation on mockExecutor for method `spawn` to be called;
                           9. Initiate a call which will trigger the method: StartAppInst;
                             | Expected result: StartAppInst returns StdReturnType::FATAL_ERROR 
                           10. Set an expectation on mockExecutor for method `terminate` to be called;
                           11. Initiate a call on StopAppInst;
                             | Expected result: StopAppInst returns StdReturnType::OK.

                        Expected logs::

                            - [INFO]  - Initiate a start request for Process 'dummyApp' with id=42
                            - [ERROR] - Not possible to get a new timeout object
                            - [WARN]  - StartAppInst() - Not possible to initiate the start of the application instance Process 'dummyApp' with id=42
                            - [WARN]  - Error while changing to state RUNNING for Process 'dummyApp' with id=42
                            - [INFO]  - Initiate a stop request for Process 'dummyApp' with id=42

                    1.5 StartCheckingForUnexpectedTerminationFailure

                        Input: real AppInstanceController object calls StartCheckingForUnexpectedTermination method

                        **Test steps**

                           1. Set an expectation on mockCriticalError for method `report` to be called;
                           2. Set an expectation on mockTimeoutServer for method `GetNew` to be called and to return StdReturnType::GENERAL_ERROR;
                           3. Real AppInstanceController object calls StartCheckingForUnexpectedTermination method;
                             | Expected result: StartCheckingForUnexpectedTermination return StdReturnType::FATAL_ERROR;

                        Expected logs::

                            - [INFO]  - Initiate a checking for unexpected termination for Process 'dummyApp' with id=42
                            - [ERROR] - Not possible to get a new timeout object
                            - [WARN]  - CheckingForUnexpectedTermination() - Not possible to initiate the checking for unexpected termination of the application instance Process 'dummyApp' with id=42

                    1.6 InvalidId

                        Input: real AppInstanceController object calls StartAppInst, StopAppInst, StartCheckingForUnexpectedTermination
                        with exm::AppInstId::INVALID.

                        **Test steps**

                           1. Set an expectation on mockCriticalError for method `report` to be called;
                           2. Real AppInstanceController object calls StartAppInst;
                             | Expected result: StartAppInst returns StdReturnType::INVALID_ARGUMENTS;
                           3. Real AppInstanceController object calls StopAppInst;
                             | Expected result:  StopAppInst returns StdReturnType::FATAL_ERROR;
                           4. Real AppInstanceController object calls StartCheckingForUnexpectedTermination;
                             | Expected result StartCheckingForUnexpectedTermination returns StdReturnType::INVALID_ARGUMENTS;

                        Expected logs::

                            - [WARN]  - FGM::AppInstanceController::StartAppInst(app=-1) - appInstId is INVALID
                            - [ERROR] - FGM::AppInstanceController::StopAppInst(app=-1) - appInstId is INVALID
                            - [DEBUG] - FGM::AppInstanceController::VerifyUnexpectedTermination

            2. IAppInstanceWorkerNotificator Interface

                **Test cases**

                    2.1 AppInstStatusChanged method (StartStopAppInst)

                        Input: real AppInstanceController object calls StartAppInst method.

                        **Test steps**

                           1. Check that the state of the system is not started;
                             | Expected result: appWorker not started;
                           2. Start appWorker;
                             | Expected result: appWorkder start call returns OK;
                           3. Set an expectation on mockStaticDataAccessor for methods `GetNumberOfRestartAttempts`, `GetListOfFuncGroupIdsByAppId`, `GetListOfAppInstanceIDs` to be called;
                           4. Set an expectation on mockPropertiesAccessor for methods:
                               * `IsAssignedMoreThanOneFg`,
                               * `GetAppInfo`,
                               * `GetAppDependencies`,
                               * `GetAppResolvers`,
                               * `GetProcessRegisteredFuncGroup` and
                               * `GetProcessState`
                               to be called;
                           5. Set an expectation on mockTimeoutServer for methods `GetNew` to be called;
                           6. Set an expectation on mockTimeout for methods `Start` and `Cancel`;
                           7. Set an expectation on mockExecutor for method `spawn` to be called;
                             | Expected result: StartAppInst method returns StdReturnType::OK and AppInstStatusChanged method
                                is called from ApplicationWorker::routine -> ApplicationWorkerRequest::Notify
                                as a side effect.

                        Expected logs::

                            - [DEBUG] - FGM::AppInstanceController::AppInstStatusChanged(app=42, status=0)
                            - [DEBUG] - FGM::AppInstanceController::AppInstStatusChanged() - Notifying 1 groups

                    2.2 AppInstStatusChanged reports error (StartStopAppInstFailure)

                        Input: real AppInstanceController object calls StartAppInst method and GetListOfFuncGroupIdsByAppId mock is set
                        to return GENERAL_ERROR.

                        **Test steps**

                           1. Check that the state of the system is not started;
                             | Expected result: appWorker not started;
                           2. Start appWorker;
                             | Expected result: appWorkder start call returns OK;
                           3. Set an expectation on mockCriticalError for method `report` to be called; 
                           4. Set an expectation on mockStaticDataAccessor for methods `GetNumberOfRestartAttempts`, `GetListOfFuncGroupIdsByAppId`, `GetListOfAppInstanceIDs` to be called;
                           5. Set an expectation on mockPropertiesAccessor for methods:
                               * `IsAssignedMoreThanOneFg`,
                               * `GetAppInfo`,
                               * `GetAppDependencies`,
                               * `GetAppResolvers`,
                               * `GetProcessRegisteredFuncGroup` and
                               * `GetProcessState`
                               to be called;
                           6. Set an expectation on mockTimeoutServer for methods `GetNew` to be called;
                           7. Set an expectation on mockTimeout for methods `Start` and `Cancel`;
                           8. Set an expectation on mockExecutor for method `spawn` to be called;
                           9. Initiate a call which will trigger the method under test: StartAppInst;
                             | Expected result: `Start` and `terminate` are called on mockTimeout. terminate is called on mockTimeout. StartAppInst returns StdReturnType::FATAL_ERROR;
                           10. Initiate a running call on appLauncher
                             | Expected result: AppInstStatusChanged method is called from ApplicationWorker::routine -> ApplicationWorkerRequest::Notify
                               as a side effect of the StartAppInst method call; AppInstStatusChanged reports error.

                        Expected logs::

                            - [DEBUG] - FGM::AppInstanceController::AppInstStatusChanged(app=42, status=1)
                            - [WARN]  - FGM::AppInstanceController::AppInstStatusChanged - no related function group found

.. test-file:: APL_APW_FGM_CT_report.xml
    :file: _ct/_test_reports/ct_reports/APL_APW_FGM_CT_report.xml
    :id: CT_APL_APW_FGM_INTERACTIONS
    :auto_suites:
    :auto_cases:
