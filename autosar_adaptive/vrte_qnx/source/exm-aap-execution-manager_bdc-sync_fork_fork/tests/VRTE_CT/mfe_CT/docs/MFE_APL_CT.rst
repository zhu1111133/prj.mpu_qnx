MFE_APL_CT
**********
.. test_spec:: MFE_APL_CT
    :id: TS_COMPONENT_MFE_APL_CT
    :status: accepted
    :tests: SC_EXM_APL, SC_EXM_MFE, SC_EXM_LOG, SC_EXM_UTILS
    :tags: test_interface, test_fault_inj

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes
            are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating that the
            functional aspects of each component are working as expected.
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
                In the following test suite, real objects from the following components are integrated: ManifestFrontEnd and ApplicationLauncher. 
                Further, there are included mock dependencies which ease the way to achieve the desired result.
                In Setup and Teardown methods of the test class could be found initializations or different pre-actions/post-actions of the test.

            1. IAppInstPropertiesAccessor Interface

                **Test cases**
 
                    Input: real objects used here are ManifestFrontEnd and ApplicationLauncher. 
                    The method which trigger the call of the method under test is ApplicationLauncher::StartAppInst.

                    1.1 GetAppInfo method (AppInstPropertiesAccessor_Interface_Methods)

                        **Test steps**

                           1. Register a dummy app instance, by calling getNewInstance on reg, calling init on the instance, and calling registerInstance on reg;
                           2. Create dependency `dummyAppInst`;
                           3. SetAppCurrentState to funcGroupStateId::FIRST_VALID_ID;
                           4. Create FuncGroup MachineFG with State Startup, and add them to the instance;
                           5. Set g_mockConfigGetter to expect method GetAppInfo to be called;
                           6. Call StartAppInst on appLauncher;
                             | Expected result: GetAppInfo method, implemented by ManifestFrontEnd, is successfully executed via ApplicationInstance::accessAppConfig.
                                (ApplicationLauncher::StartAppInst -> ApplicationInstance::initiateStart -> ApplicationInstance::initiateStartOperation ->
                                ApplicationInstance::initiateStartInternal -> ApplicationInstance::accessAppConfig -> GetAppInfo).

                        Expected logs::

                            - [CT_DEBUG] - ManifestFrontEnd::GetAppInfo successfully executed

                    1.2 GetAppDependencies method (AppInstPropertiesAccessor_Interface_Methods)

                        **Test steps**

                           1. Register a dummy app instance, by calling getNewInstance on reg, calling init on the instance, and calling registerInstance on reg;
                           2. Create dependency `dummyAppInst`;
                           3. SetAppCurrentState to funcGroupStateId::FIRST_VALID_ID;
                           4. Create FuncGroup MachineFG with State Startup, and add them to the instance;
                           5. Set g_mockConfigGetter to expect method GetAppDependencies to be called;
                           6. Call StartAppInst on appLauncher;
                             | Expected result: GetAppDependencies method, implemented by ManifestFrontEnd, is successfully executed via ApplicationInstance::accessAppConfig.
                                (ApplicationLauncher::StartAppInst -> ApplicationInstance::initiateStart -> ApplicationInstance::initiateStartOperation ->
                                ApplicationInstance::initiateStartInternal -> ApplicationInstance::accessAppConfig -> GetAppDependencies).

                        Expected logs::

                            - [CT_DEBUG]  - ManifestFrontEnd::GetAppDependencies successfully executed

                    1.3 GetAppResolvers method (AppInstPropertiesAccessor_Interface_Methods)

                        **Test steps**

                           1. Register a dummy app instance, by calling getNewInstance on reg, calling init on the instance, and calling registerInstance on reg;
                           2. Create dependency `dummyAppInst`;
                           3. SetAppCurrentState to funcGroupStateId::FIRST_VALID_ID;
                           4. Create FuncGroup MachineFG with State Startup, and add them to the instance;
                           5. Set g_mockConfigGetter to expect method GetAppResolvers to be called;
                           6. Call StartAppInst on appLauncher;
                             | Expected result: GetAppResolvers method, implemented by ManifestFrontEnd, is successfully executed via ApplicationInstance::accessAppConfig.
                                (ApplicationLauncher::StartAppInst -> ApplicationInstance::initiateStart -> ApplicationInstance::initiateStartOperation ->
                                ApplicationInstance::initiateStartInternal -> ApplicationInstance::accessAppConfig -> GetAppResolvers).
 
                        Expected logs::

                            - [CT_DEBUG]  - ManifestFrontEnd::GetAppResolvers successfully executed

                    1.4 GetProcessState method (AppInstPropertiesAccessor_Interface_Methods)
                        
                        **Test steps**

                            1. Register a dummy app instance, by calling getNewInstance on reg, calling init on the instance, and calling registerInstance on reg;
                            2. Create dependency `dummyAppInst`;
                            3. SetAppCurrentState to funcGroupStateId::FIRST_VALID_ID;
                            4. Create FuncGroup MachineFG with State Startup, and add them to the instance;
                            5. Call StartAppInst on appLauncher;
                             | Expected result: GetProcessState method, implemented by ManifestFrontEnd, is successfully executed via ApplicationInstance::setStateInitializingIfPossible.
                                (ApplicationLauncher::StartAppInst -> ApplicationInstance::initiateStart -> ApplicationInstance::initiateStartOperation -> 
                                ApplicationInstance::initiateStartInternal -> ApplicationInstance::initializeIfPossibleInternal -> ApplicationInstance::setStateInitializingIfPossible).
 
                        Expected logs::

                            - [CT_DEBUG]  - ManifestFrontEnd::GetProcessState successfully executed
                    
                    1.5 GetProcessRegisteredFuncGroup method (AppInstPropertiesAccessor_Interface_Methods)
 
                        **Test steps**

                           1. Register a dummy app instance, by calling getNewInstance on reg, calling init on the instance, and calling registerInstance on reg;
                           2. Create dependency `dummyAppInst`;
                           3. SetAppCurrentState to funcGroupStateId::FIRST_VALID_ID;
                           4. Create FuncGroup MachineFG with State Startup, and add them to the instance;
                           5. Call StartAppInst on appLauncher;
                             | Expected result: GetProcessRegisteredFuncGroup method, implemented by ManifestFrontEnd, is successfully executed via 
                                ApplicationInstance::setStateInitializingIfPossible.
                                (ApplicationLauncher::StartAppInst -> ApplicationInstance::initiateStart -> ApplicationInstance::initiateStartOperation -> 
                                ApplicationInstance::initiateStartInternal -> ApplicationInstance::initializeIfPossibleInternal -> ApplicationInstance::setStateInitializingIfPossible).
 
                        Expected logs::

                            - [CT_DEBUG]  - ManifestFrontEnd::GetAppResolvers successfully executed

                    1.6 IsAssignedMoreThanOneFg method (AppInstPropertiesAccessor_Interface_Methods)
                         
                        **Test steps**

                           1. Register a dummy app instance, by calling getNewInstance on reg, calling init on the instance, and calling registerInstance on reg;
                           2. Create dependency `dummyAppInst`;
                           3. SetAppCurrentState to funcGroupStateId::FIRST_VALID_ID;
                           4. Create FuncGroup MachineFG with State Startup, and add them to the instance;
                           5. Call StartAppInst on appLauncher;
                             | Expected result: IsAssignedMoreThanOneFg method, implemented by ManifestFrontEnd, is successfully executed via 
                            ApplicationInstance::initiateStartInternal.
                            (ApplicationLauncher::StartAppInst -> ApplicationInstance::initiateStart -> ApplicationInstance::initiateStartOperation -> 
                            ApplicationInstance::initiateStartInternal).
    
                        Expected logs::

                            - [CT_DEBUG]  - ManifestFrontEnd::IsAssignedMoreThanOneFg successfully executed

                    1.7 CheckDependencyError method (AppInstPropertiesAccessor_Interface_Methods)
                         
                        **Test steps**

                           1. Register a dummy app instance, by calling getNewInstance on reg, calling init on the instance, and calling registerInstance on reg;
                           2. Create dependency `dummyAppInst`;
                           3. SetAppCurrentState to funcGroupStateId::FIRST_VALID_ID;
                           4. Create FuncGroup MachineFG with State Startup, and add them to the instance;
                           5. Call StartAppInst on appLauncher;
                             | Expected result: CheckDependencyError method, implemented by ManifestFrontEnd, is successfully executed via 
                                ApplicationInstance::setStateInitializingIfPossible.
                                (ApplicationLauncher::StartAppInst -> ApplicationInstance::initiateStart -> ApplicationInstance::initiateStartOperation -> 
                                ApplicationInstance::initiateStartInternal -> ApplicationInstance::initializeIfPossibleInternal -> ApplicationInstance::setStateInitializingIfPossible).

                        Expected logs::

                            - [INFO]  - FuncGroupStateDefinition::CheckDependencyError - application is  present in state(Startup)

                    1.8 GetAppInfo error (GetAppInfo_Failure)

                        **Test steps**

                           1. Set g_mockConfigGetter to expect method GetAppInfo to be called;
                           2. Call StartAppInst on appLauncher;
                             | Expected result: GetAppInfo method, implemented by ManifestFrontEnd, is successfully called via ApplicationInstance::accessAppConfig,
                                but returns an error due to failing to get process name while executing GetAppInfo.
                                (ApplicationLauncher::StartAppInst -> ApplicationInstance::initiateStart -> ApplicationInstance::initiateStartOperation ->
                                ApplicationInstance::initiateStartInternal -> ApplicationInstance::accessAppConfig -> GetAppInfo).

                        Expected logs::

                            - [ERROR] - GetAppInfo : Failed to get Process name
                            - [WARN]  - accessAppConfig() - Not possible to get the appInfo Process 'dummyApp' with id=0
                    
.. test-file:: MFE_APL_CT_report.xml
    :file: _ct/_test_reports/ct_reports/MFE_APL_CT_report.xml
    :id: MFE_APL_CT
    :auto_suites:
    :auto_cases:
