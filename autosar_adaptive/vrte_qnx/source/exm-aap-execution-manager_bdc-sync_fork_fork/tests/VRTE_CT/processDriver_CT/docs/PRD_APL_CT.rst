PRD_APL_CT
**********
.. test_spec:: PRD_APL_CT
    :id: TS_COMPONENT_PRD_APL_CT
    :status: accepted
    :tests: SC_EXM_APL, SC_EXM_PRD_BASE, SC_EXM_PRD_LINUX, SC_EXM_PRD_QNX, SC_EXM_FDS, SC_EXM_LOG, SC_EXM_UTILS
    :tags: test_interface

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes
            are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating that the
            functional aspects of each component are working as expected.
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
                In the following test suite, real objects from the following components are integrated: ApplicationLauncher and ProcessDriver. 
                Further, there are included mock dependencies which ease the way to achieve the desired result.
                In Setup and Teardown methods of the test class could be found initializations or different pre-actions/post-actions of the test.

            1. IExecutor Interface

                **Test cases**
 
                    1.1 spawn method (spawn_terminate_terminateForced)
 
                        Input: real objects used here are ProcessDriver, ApplicationLauncher and ApplicationInstance. Call ApplicationInstance::running.

                        **Test steps**

                            1. Make a unique_lock mutex testLock;
                            2. Set an expectation on mockIExecInstanceStaticDataAccessor for method GetProcessStaticAttributes to be called;
                            3. Set an expectation on mockPropertiesAccessor for method IsAssignedMoreThanOneFg to be called;
                            4. Set an expectation on mockTimeoutServer for methods:
                                * GetAppInfo,
                                * GetAppDependencies,
                                * GetAppResolvers,
                                * GetProcessRegisteredFuncGroup,
                                * GetProcessState
                               to be called;
                            5. Set an expectation on mockIFileDescriptor for method SetProcessEnv to be called;
                            6. Set an expectation on mockIProcessFd for methods:
                                * getServerGuard, if test runs on QNX,
                                * LockServer,
                                * ReleaseServer,
                                * GetProcessEnv,
                               to be called
                            7. On QNX, set an expectation on mockSecurityPolicy for method getQNXSecpol to be called;
                            8. Set an expectation on mockTimeout for methods Start and Cancel to be called;
                            9. Call method `StartAppInst` on appLauncher;
                               | Expected result: the call returns StdReturnType::OK;
                            10. Call method `setAppId` on appInstance;
                               | Expected result: notificator has called AppInstStatusChanged;
                            11. Call method `running` on appLauncher;
                               | Expected result: notificator has called AppInstStatusChanged;
                            12. Wait for testLock to be released (and threads to finish processing);
                               | Expected result: ProcessDriver::spawn method is successfully executed.

                        Expected logs::

                            - [DEBUG]  - spawn() successful for appId = 42, pid = 315, path = /bin/ls

                    1.2 terminate method (spawn_terminate_terminateForced)
 
                        Input: real objects used here are ProcessDriver, ApplicationLauncher and ApplicationInstance. Call ApplicationLauncher::StopAppInst.
 
                         **Test steps**

                            1. Make a unique_lock mutex testLock;
                            2. Set an expectation on mockIExecInstanceStaticDataAccessor for method GetProcessStaticAttributes tob e called;
                            3. Set an expectation on mockPropertiesAccessor for method IsAssignedMoreThanOneFg to be called;
                            4. Set an expectation on mockTimeoutServer for methods:
                                * GetAppInfo,
                                * GetAppDependencies,
                                * GetAppResolvers,
                                * GetProcessRegisteredFuncGroup,
                                * GetProcessState
                               to be called;
                            5. Set an expectation on mockIFileDescriptor for method SetProcessEnv to be called;
                            6. Set an expectation on mockIProcessFd for methods:
                                * getServerGuard, if test runs on QNX,
                                * LockServer,
                                * ReleaseServer,
                                * GetProcessEnv,
                               to be called
                            7. On QNX, set an expectation on mockSecurityPolicy for method getQNXSecpol to be called;
                            8. Set an expectation on mockTimeout for methods Start and Cancel to be called;
                            9. Call method `StartAppInst` on appLauncher;
                               | Expected result: the call returns StdReturnType::OK;
                            10. Call method `setAppId` on appInstance;
                               | Expected result: notificator has called AppInstStatusChanged;
                            11. Call method `running` on appLauncher;
                               | Expected result: notificator has called AppInstStatusChanged;
                            12. Set an expectation on mockTimeut for method Start to be called;
                            13. On QNX, set an expectation on g_mockPosix for method killMock to be called with parameters `0` (app id) and `15` (SIGTERM);
                            14. Wait for testLock to be released (and threads to finish processing);
                               | Expected result: ProcessDriver::terminate method is successfully executed.

                        Expected logs::

                            - [CT_DEBUG]  - ProcessDriver::terminate() sends SIGTERM

                    1.3 terminateForced method (spawn_terminate_terminateForced)
 
                        Input: real objects used here are ProcessDriver, ApplicationLauncher and ApplicationInstance. Call ApplicationLauncher::TimeoutNotification.
 
                         **Test steps**

                            1. Make a unique_lock mutex testLock;
                            2. Set an expectation on mockIExecInstanceStaticDataAccessor for method GetProcessStaticAttributes tob e called;
                            3. Set an expectation on mockPropertiesAccessor for method IsAssignedMoreThanOneFg to be called;
                            4. Set an expectation on mockTimeoutServer for methods:
                                * GetAppInfo,
                                * GetAppDependencies,
                                * GetAppResolvers,
                                * GetProcessRegisteredFuncGroup,
                                * GetProcessState
                               to be called;
                            5. Set an expectation on mockIFileDescriptor for method SetProcessEnv to be called;
                            6. Set an expectation on mockIProcessFd for methods:
                                * getServerGuard, if test runs on QNX,
                                * LockServer,
                                * ReleaseServer,
                                * GetProcessEnv,
                               to be called
                            7. On QNX, set an expectation on mockSecurityPolicy for method getQNXSecpol to be called;
                            8. Set an expectation on mockTimeout for methods Start and Cancel to me called;
                            9. Call method `StartAppInst` on appLauncher;
                               | Expected result: the call returns StdReturnType::OK;
                            10. Call method `setAppId` on appInstance;
                               | Expected result: notificator has called AppInstStatusChanged;
                            11. Call method `running` on appLauncher;
                               | Expected result: notificator has called AppInstStatusChanged;
                            12. Set an expectation on mockTimeut for method Start to be called;
                            13. On QNX, set an expectation on g_mockPosix for method killMock to be called with parameters `0` (app id) and `15` (SIGTERM);
                            14. Call method StopAppInst on appLauncher;
                               | Expected result: The call returns StdReturnType::OK;
                            15. On QNX, set an expectation on g_mockPosix for method killMock to be called with parameters `0` (app id) and `9` (SIGKILL);
                            16. Wait for testLock to be released (and threads to finish processing);
                            17. Set an expectation on mockAppErr for method report to be called;
                            18. Call method TimeoutNotification on appLauncher;
                               | Expected result: ProcessDriver::terminateForced method is successfully executed.
 
                        Expected logs::

                            - [CT_DEBUG]  - ProcessDriver::terminateForced() sends SIGKILL

.. test-file:: PRD_APL_CT_report.xml
    :file: _ct/_test_reports/ct_reports/PRD_APL_CT_report.xml
    :id: PRD_APL_CT
    :auto_suites:
    :auto_cases:
