LDR_MFE_CT
**********
.. test_spec:: LDR_MFE_CT
    :id: TS_COMPONENT_LDR_MFE
    :status: accepted
    :tests: SC_EXM_LDR, SC_EXM_MFE, SC_EXM_LOG, SC_EXM_UTILS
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
        
            Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
            In the following test suite, real objects from the following components are integrated: Loader and ManifestFrontEnd

            The testing technique is based on:

                - GTest for running the tests and asserting the correct results;
                - GMock for setting expectations on mock interfaces/objects;
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

        **Test suites**

            1. IAppInstanceFuncGroupRegistration Interface

            Description:

                The test class contains equivalence class test for the IAppInstanceFuncGroupRegistration Interface.
                For each method, there are test cases to cover the fail case, and success case.
                The IAppInstanceFuncGroupRegistration interface methods are called via the Instance object.
                
                **Test steps**

                    1. Create test fixtures for the methods under test;
                    2. Set expectations on the mock dependencies;
                    3. Initiate a call which will trigger the method under test;
                    4. Assert the method result to be successful.

                **Test cases**

                    1.1 AddApplicationToStateFail

                        Input: invalid application instance ID (by setting invalid Database ID to instance).

                        **Test steps**

                           1. Call set_dbid on instance with -1
                           2. Call RegisterFgStates on instance.
                             | Expected result: RegisterFgStates method returns -1.

                    1.2 AddApplicationToStateSuccess

                        Input: valid function group ID, function group status ID, application instance ID.

                        **Test steps**

                           1. Call RegisterFgStates on instance.
                              | Expected result: RegisterFgStates method returns 0.

                    1.3 RemoveApplicationFromStateFail

                        Input: without calling AddApplicationToState (without application to remove).

                        **Test steps**

                           1. Call UnregisterFgStates on instance.
                             | Expected result: UnregisterFgStates method returns -1.

                        Expected logs::

                            - [DEBUG] - Removing Application From State (fg 0 app 1 state 1)
                            - [DEBUG] - Removing Application From State (app 1 state 1)
                            - [ERROR] - FuncGroupStateDefinition::RemoveApplication() - Couldn't get app index by id

                    1.4 RemoveApplicationFromStateSuccess

                        Input: valid function group ID, function group status ID, application instance ID.

                        **Test steps**

                        1. Call RegisterFgStates on instance.
                          | Expected result: RegisterFgStates method returns 0.
                        2. Call UnregisterFgStates on instance.
                          | Expected result: UnregisterFgStates method returns 0.

                        Expected logs::

                            - [DEBUG] - Removing Application From State (fg 0 app 1 state 1)
                            - [DEBUG] - Removing Application From State (app 1 state 1)

                    1.5 AllRemoveApplicationFromStateFail

                        Input: without calling AddApplicationToState (without application to remove).

                        **Test steps**

                           1. Call AllClearregisterFgStates on instance.
                             | Expected result: AllClearregisterFgStates method returns -1.

                        Expected logs::

                            - [DEBUG] - All Removing Application From State (app 1)
                            - [DEBUG] - All Removing Application From State (app 1)
                            - [ERROR] - FuncGroupStateDefinition::RemoveApplication() - Couldn't get app index by id

                    1.6 AllRemoveApplicationFromStateSuccess

                        Input: valid application instance ID.

                        **Test steps**

                           1. Call RegisterFgStates on instance.
                             | Expected result: RegisterFgStates method returns 0.
                           2. Call AllClearregisterFgStates on instance.
                             | Expected result: AllClearregisterFgStates method returns 0.

                        Expected logs::

                            - [DEBUG] - All Removing Application From State (app 1)
                            - [DEBUG] - All Removing Application From State (app 1)



            2. LoaderDependency Interface

            Description:

                Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
                In the following test suite, real objects from the following components are integrated: Instance and ManifestFrontEnd. 
                Further, there are included mock dependencies which ease the way to achieve the desired result.
                For each method, there are test cases to cover the success case.
                
                **Test steps**

                    1. Create test fixtures for the methods under test;
                    2. Set expectations on the mock dependencies;
                    3. Initiate a call which will trigger the method under test;
                    4. Assert the method result to be successful.

                **Test cases**

                    2.1 init (LoaderDependency_init)

                        Input: real object used here is Instance.
                        The method which trigger the call of the method under test is Instance::add_dependency. 

                        **Test steps**

                            1. Set the instance data base id;
                                    | Expected result: Instance data base id is 9.
                            2. Set the dependency data base id;
                                    | Expected result: Dependency data base id is 19. 
                            3. Call Instance::add_dependency method;
                                    | Expected result: Instance::add_dependency method is called and it would trigger within
                                      its flow the call for Dependency::init. The result of Dependency::init method is expected
                                      to be different from -1, so the return result of Instance::add_dependency is expected to be 0;
                            4. Check if the instance has the dependency added; 
                                    | Expected result: true, the instance has the dependency initialized.


                    2.2 get_id (LoaderDependency_get_id_get_type)
                    
                        Input: real objects used here are ManifestFrontEnd and DependenciesWithAppId. 
                        The method which trigger the call of all the methods under test is ManifestFrontEnd::GetAppDependencies.

                        **Test steps**

                            1. Create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter and manifestFrontEnd;
                            2. Register the first, regular dummy app instance and initialize it;
                            3. Register another dummy app instance, which serves as a dependency to the first, and initialize it;
                            4. Add the dependency between the previously-created instances;
                            5. Create a real DependenciesWithAppId object;
                            6. Set expectations on the mockConfigLoaderDriver for GetAppDependenciesMock.          
                            7. Call GetAppDependencies on the ManifestFrontEnd object;
                                    | Expected result: The call returns StdReturnType::OK. get_id method,
                                      implemented by Dependency, is successfully executed and returns the dependency's id.
                                      (ManifestFrontEnd::GetAppDependencies -> Dependency::get_id);
                            8. Check the id of DependenciesWithAppId object;
                                    | Expected result: the id is 1.  


                    2.3 get_type (LoaderDependency_get_id_get_type)

                        Input: real objects used here are ManifestFrontEnd and DependenciesWithAppId. 
                        The method which trigger the call of all the methods under test is ManifestFrontEnd::GetAppDependencies.

                        **Test steps**

                            1. Create unique pointers for g_mockFlatBufferParser, g_mockConfigGetter and manifestFrontEnd;
                            2. Register the first, regular dummy app instance and initialize it;
                            3. Register another dummy app instance, which serves as a dependency to the first, and initialize it;
                            4. Add the dependency between the previously-created instances;
                            5. Create a real DependenciesWithAppId object;
                            6. Set expectations on the mockConfigLoaderDriver for GetAppDependenciesMock.          
                            7. Call GetAppDependencies on the ManifestFrontEnd object;
                                    | Expected result: The call returns StdReturnType::OK. get_type method,implemented by 
                                      Dependency, is successfully executed and returns the dependency's id.
                                      (ManifestFrontEnd::GetAppDependencies -> Dependency::get_type);
                            8. Check the type of DependenciesWithAppId object;
                                    | Expected result: the type is DependencyType::RUNNING.


            3. StateMachine Interface
            
            Description:
            
                Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
                In the following test suite, real object from the following components are integrated: Database and StateMachine. 
                For each method, there are test cases to cover the success and error cases.
                
                **Test steps**

                    1. Create test fixtures for the methods under test;
                    2. Initiate a call which will trigger the method under test;
                    3. Assert the method result to be successful.

                **Test cases**

                    3.1 get_state (GetState_ErrorNoState)

                        Input: real object used here is Database.
                        The method which trigger the call of the method under test is Database::instance_init. 

                        **Test steps**

                            1. Create a Database object;
                            2. Call Database::instance_init method;
                                    | Expected result: The method returns StdReturnType::GENERAL_ERROR
                                    | instance_init will call StateMachine::get_state on an uninitialized instance,
                                    | so the state will not be INSTALLING, triggering the GENERAL_ERROR.
                    
                    3.2 get_state (GetState_SuccessStateInstalling)

                        Input: real object used here is Database.
                        The method which trigger the call of the method under test is Database::instance_init. 

                        **Test steps**

                            1. Create a Database object;
                            2. Call Database::instance_alloc method;
                            3. Call Database::instance_init method;
                                    | Expected result: The method returns StdReturnType::OK
                                    | instance_init will call StateMachine::get_state on an initialized instance,
                                    | so the state will be INSTALLING.

                    3.3 set_state (SetState)

                        Input: real object used here is Database.
                        The method which trigger the call of the method under test is Database::instance_init & Database::instance_remove. 

                        **Test steps**

                            1. Create a Database object;
                            2. Call Database::instance_alloc method;
                            3. Call DataBase::instance_init method;
                                    | Expected result: The method returns StdReturnType::OK
                                    | instance_init will call StateMachine::get_state on a correctly prepared instance,
                                    | so the state will be INSTALLING.
                                    | instance_init will afterwards call StateMachine::set_state with state INSTALLED.
                            4. Call DataBase::instance_remove method;
                                    | Expected result: The method returns StdReturnType::OK
                                    | instance_remove will call StateMachine::get_state on previously initialized instance,
                                    | so the state will be INSTALLED.

                    3.4 set_error_state (SetErrorState)

                        Input: real object used here is StateMachine.
                        The method which trigger the call of the method under test is StateMachine::set_error_state. 

                        **Test steps**

                            1. Create a StateMachine object;
                            2. Call StateMachine::set_error_state method with parameter ERROR_APP_NOT_AVAILABLE;
                                    | Expected result: The method returns StdReturnType::OK.
                            3. Call StateMachine::get_error_state;
                                    | Expected result: The method returns ERROR_APP_NOT_AVAILABLE, which was set previously.

                    3.5 get_error_state (GetErrorState)

                        Input: real object used here is StateMachine.
                        The method which trigger the call of the method under test is StateMachine::set_error_state. 

                        **Test steps**

                            1. Create a StateMachine object;
                            2. Call StateMachine::get_error_state;
                                    | Expected result: The method returns ERROR_NONE,
                                    | which is the value for error_code when no error set.

.. test-file:: LDR_MFE_CT_report.xml
    :file: _ct/_test_reports/ct_reports/LDR_MFE_CT_report.xml
    :id: CT_LDR_MFE
    :auto_suites:
    :auto_cases:
