PRD_MFE_CT
**********
.. test_spec:: PRD_MFE_CT
    :id: TS_COMPONENT_PRD_MFE_CT
    :status: accepted
    :tests: SC_EXM_PRD_BASE, SC_EXM_PRD_LINUX, SC_EXM_PRD_QNX, SC_EXM_MFE,SC_EXM_FDS, SC_EXM_LOG, SC_EXM_UTILS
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
                In the following two test suites, real objects from the following components are integrated: ProcessDriver and ManifestFrontEnd.
                Further, there are included mock dependencies which ease the way to achieve the desired result.
                In Setup and Teardown methods of the test class could be found initializations or different pre-actions/post-actions of the test.

            1. IExecInstanceStaticDataAccessor Interface

                **Test cases**
 
                    1.1 GetAppInfo method (GetProcessStaticAttributes_GetAppInfo)
 
                        Input: real ManifestFrontEnd instance is created. Next, real ProcessDriver instance is started and a dummy app instance
                        is spawned by directly calling ProcessDriver::spawn. Finally, the real ProcessDriver instance is stopped.

                          **Test steps**

                            1. Make a unique_lock mutex testLock;
                            2. Register a dummy app instance `dummyAppInst`;
                            3. Set up struct contianing signal information `info`;
                            4. Set an expectation on mockCriticalError for method report to be called multiple times;
                            5. Set an expectation on g_mockPosix for method waitid to be called multiple times;
                            6. Set an expectation on g_mockConfigGetter for method GetStaticAttr to be called;
                            7. Set an expectation on mockIFileDescriptor for method SetProcessEnv to be called;
                            8. Set an expectation on g_mockPosix for methods:
                                * chdir, if test runs on QNX,
                                * posixSpawn, if test runs on QNX,
                                * access,
                                * fork
                                to be called;
                            9. Set an expectation on mockIProcessFd for methods:
                                * GetProcessEnv,
                                * LockServer,
                                * ReleaseServer
                                to be called;
                            10. Set an expectation for method GetAppInfo to be called;
                            11. Start the PRD thread by calling start on ProcessDriver;
                               | Expected result: the call returns StdReturnType::OK;
                            12. Wait for testLock to be released (and threads to finish processing);
                            13. Stop PRD thread: call cancel on processDriver;
                               | Expected result: the call returns StdReturnType::OK;
                            14. Stop PRD thread: call join on processDriver;
                               | Expected result: the call returns StdReturnType::OK. GetAppInfo method, implemented by ManifestFrontEnd, is successfully executed during ProcessDriverBase::routine,
                                within ProcessDriverBase::handleTermination once the dummy app instance is spawned (mock expectations are set so that routine
                                immediately goes to handle process termination).

                        Expected logs::

                            - [INFO]  - ManifestFrontEnd created
                            - [INFO]  - Installed Process 'dummyApp' with id=0
                            - [CT_DEBUG] - ManifestFrontEnd::GetAppInfo successfully executed

                    1.2 GetProcessStaticAttributes method (GetProcessStaticAttributes_GetAppInfo)
 
                        Input: real ManifestFrontEnd instance is created. Next, real ProcessDriver instance is started and a dummy app instance
                        is spawned by directly calling ProcessDriver::spawn. Finally, the real ProcessDriver instance is stopped.

                          **Test steps**

                            1. Make a unique_lock mutex testLock;
                            2. Register a dummy app instance `dummyAppInst`;
                            3. Set up struct contianing signal information `info`;
                            4. Set an expectation on mockCriticalError for method report to be called multiple times;
                            5. Set an expectation on g_mockPosix for method waitid to be called multiple times;
                            6. Set an expectation on g_mockConfigGetter for method GetStaticAttr to be called;
                            7. Set an expectation on mockIFileDescriptor for method SetProcessEnv to be called;
                            8. Set an expectation on g_mockPosix for methods:
                                * chdir, if test runs on QNX,
                                * posixSpawn, if test runs on QNX,
                                * access,
                                * fork
                                to be called;
                            9. Set an expectation on mockIProcessFd for methods:
                                * GetProcessEnv,
                                * LockServer,
                                * ReleaseServer
                                to be called;
                            10. Set an expectation for method GetAppInfo to be called;
                            11. Start the PRD thread by calling start on ProcessDriver;
                               | Expected result: the call returns StdReturnType::OK;
                            12. Spawn the dummy app instance, by calling spawn on processDriver;
                               | Expected result: the call returns StdReturnType::OK;
                            13. Wait for testLock to be released (and threads to finish processing);
                            14. Stop PRD thread: call cancel on processDriver;
                               | Expected result: the call returns StdReturnType::OK;
                            15. Stop PRD thread: call join on processDriver;
                               | Expected result: the call returns StdReturnType::OK. GetProcessStaticAttributes method, implemented by ManifestFrontEnd, is successfully executed during ProcessDriver::spawn
                                (ProcessDriver::spawn -> ProcessDriverBase::get_parameters -> ProcessDriverBase::fill_spawn_param
                                -> ManifestFrontEnd::GetProcessStaticAttributes). Mock expectations are set so that the flow of the program reaches
                                GetProcessStaticAttributes correctly.

                        Expected logs::

                            - [INFO]  - ManifestFrontEnd created
                            - [INFO]  - Installed Process 'dummyApp' with id=0
                            - [CT_DEBUG] - ManifestFrontEnd::GetProcessStaticAttributes successfully executed

            2. IResourceGroupStaticDataAccessor Interface (implemented only for QNX)

                **Test cases**
 
                    2.1 GetWindowSize method (GetWindowSize_GetNumberOfResourceGroups_GetResourceGroup)
 
                        Input: real ManifestFrontEnd instance is created. Next, real ProcessDriver instance is started and then subsequently stopped.
                        During ProcessDriverBase::start, ProcessDriverBase::initResourceGroups is called.

                        **Test steps**

                            1. Set an expectation on g_mockPosix for method waitid to be called multiple times;
                            2. Start PRD thread by calling start on processDriver;
                              | Expected result: method returns StdReturnType::OK;
                            3. Sleep for 100 ms for PRD thread to run routine;
                            4. Stop PRD thread: call cancel on processDriver;
                              | Expected result: method returns StdReturnType::OK;
                            5. Stop PRD thread: call join on processDriver;
                              | Expected result: method returns StdReturnType::OK. GetWindowSize method, implemented by ManifestFrontEnd (through ResourceGroupData), is successfully executed
                                during ProcessDriverBase::start (ProcessDriverBase::initResourceGroups -> ProcessDriver::initResourceGroupOsService
                                -> ManifestFrontEnd::GetWindowSize -> ResourceGroupData::GetWindowSize).
                                This outcome is only valid when running the test on QNX.

                        Expected logs::

                            - [INFO]  - ManifestFrontEnd created
                            - [CT_DEBUG] - ResourceGroupData::GetWindowSize successfully executed

                    2.2 GetNumberOfResourceGroups method (GetWindowSize_GetNumberOfResourceGroups_GetResourceGroup)
 
                        Input: real ManifestFrontEnd instance is created. Next, real ProcessDriver instance is started and then subsequently stopped.
                        During ProcessDriverBase::start, ProcessDriverBase::initResourceGroups is called.

                        **Test steps**

                            1. Set an expectation on g_mockPosix for method waitid to be called multiple times;
                            2. Start PRD thread by calling start on processDriver;
                              | Expected result: method returns StdReturnType::OK;
                            3. Sleep for 100 ms for PRD thread to run routine;
                            4. Stop PRD thread: call cancel on processDriver;
                              | Expected result: method returns StdReturnType::OK;
                            5. Stop PRD thread: call join on processDriver;
                              | Expected result: method returns StdReturnType::OK. GetNumberOfResourceGroups method, implemented by ManifestFrontEnd (through ResourceGroupData), is successfully executed
                                during ProcessDriverBase::start (ProcessDriverBase::initResourceGroups -> ProcessDriver::initAllResourceGroups
                                -> ManifestFrontEnd::GetNumberOfResourceGroups -> ResourceGroupData::GetNumberOfResourceGroups).
                                This outcome is only valid when running the test on QNX.

                        Expected logs::

                            - [INFO]  - ManifestFrontEnd created
                            - [CT_DEBUG] - ResourceGroupData::GetNumberOfResourceGroups successfully executed

                    2.3 GetResourceGroup method (GetWindowSize_GetNumberOfResourceGroups_GetResourceGroup)
 
                        Input: real ManifestFrontEnd instance is created. Next, real ProcessDriver instance is started and then subsequently stopped.
                        During ProcessDriverBase::start, ProcessDriverBase::initResourceGroups is called.

                        **Test steps**

                            1. Set an expectation on g_mockPosix for method waitid to be called multiple times;
                            2. Start PRD thread by calling start on processDriver;
                              | Expected result: method returns StdReturnType::OK;
                            3. Sleep for 100 ms for PRD thread to run routine;
                            4. Stop PRD thread: call cancel on processDriver;
                              | Expected result: method returns StdReturnType::OK;
                            5. Stop PRD thread: call join on processDriver;
                              | Expected result: method returns StdReturnType::OK. GetResourceGroup method, implemented by ManifestFrontEnd (through ResourceGroupData), is successfully executed
                                during ProcessDriverBase::start (ProcessDriverBase::initResourceGroups -> ProcessDriver::initAllResourceGroups
                                -> ManifestFrontEnd::GetResourceGroup -> ResourceGroupData::GetResourceGroup).
                                This outcome is only valid when running the test on QNX.

                        Expected logs::

                            - [INFO]  - ManifestFrontEnd created
                            - [CT_DEBUG] - ResourceGroupData::GetResourceGroup successfully executed

.. test-file:: PRD_MFE_CT_report.xml
    :file: _ct/_test_reports/ct_reports/PRD_MFE_CT_report.xml
    :id: PRD_MFE_CT
    :auto_suites:
    :auto_cases:
