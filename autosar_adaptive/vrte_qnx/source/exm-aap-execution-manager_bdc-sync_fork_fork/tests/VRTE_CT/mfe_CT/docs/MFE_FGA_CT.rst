MFE_FGA_CT
************************
.. test_spec:: MFE_FGA_CT
    :id: TS_COMPONENT_MFE_FGA
    :status: accepted
    :tests: SC_EXM_MFE, SC_EXM_LOG, SC_EXM_UTILS
    :tags: test_interface, test_fault_inj, test_equi_class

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

            1. IFuncGroupStaticDataAccessor

                Description:

                    Create the MFE_FGA_CT class which consists of the ManifestFrontEndPlatform object, which is the real implementation, and FunctionGroupManager component with which it interacts.
                    There are also mock dependencies which ensure that testing is for the IFuncGroupStaticDataAccessor interface of ManifestFrontEnd component: ErrorHook, FlatBufferParser, ConfigGetter, CriticalError mocks.
                    Setup and Teardown methods do not do any initialization/deinit, as the tests do not have a common structure. The mocks and real objects are, however, initialized in the constructor. 
    
                    **Test cases**

                        1.1 GetListOfAppInstanceIDsSuccess
                            Test creates two Function Groups: MockFuncGroupName and MockAnotherFuncGroupName
                            Input: test calls GetListOfAppInstanceIDs method via FuncGroup Init for each of the FuncGroups with valid input.

                            **Test steps**

                               1. Initialize FuncGroup with id FuncGroupId::FIRST_VALID_ID;
                                 | Expected result: on calling GetFuncGroupId, the FuncGroupId::FIRST_VALID_ID is returned;
                               2. Create and initialize a second FuncGroupId;
                                 | Expected result: Second FuncGroup initialized ok;
                               3. Call SetState on first FuncGroup, this will call GetListOfAppInstanceIDs on ManifestFrontEndPlatform;
                                 | Expected result: call returns `StdReturnType::OK`;

                            Expected logs::
                                [INFO]  - ManifestFrontEnd created
                                [CT_DEBUG] - FuncGroupData::FuncGroupState_GetOrCreate MockFuncGroupState
                                [DEBUG] - FGM::FuncGroup::Init(group=0)
                                [INFO]  - Successful state transition initial to
                                [DEBUG] - FGM::FuncGroup::SetState(group=0, state=1)
                                [INFO]  - State transition request to
                                [DEBUG] - FGM::FuncGroup::InitiateStateTransitionTo(state=1) - FuncGroupId 0 is now INTRANSITION
                                [DEBUG] - FGM::FuncGroup::ProcessStateTransition() - transitionSubState changed to 2
                                [DEBUG] - FGM::FuncGroup::ProcessStateTransition() - transitionSubState changed to 3
                                [DEBUG] - FGM::FuncGroup::ProcessStateTransition() - transitionSubState changed to 4
                                [DEBUG] - FGM::FuncGroup StateChangeCompleted(id=0, state=1)
                                [DEBUG] - FGM::FuncGroup::RetrieveNotifications() - Prepared delivery of 1
                                [INFO]  - Successful state transition request to

                        1.2 GetListOfAppInstanceIDsFailure
                            Input: test calls GetListOfAppInstanceIDs method via FuncGroup init with a fake FuncGroup id input.

                            **Test steps**

                               1. Initialize FuncGroup with non-existent id 13;
                                 | Expected result: on calling Init, the `StdReturnType::INVALID_ARGUMENTS` is returned; There are logs that show the unsuccessful FuncGroup creation (which happens when there's a unsuccessful call to GetListOfAppInstanceIDs);

                            Expected logs::
                                [DEBUG] - FGM::FuncGroup::Init(group=13)
                                [WARN]  - FGM::FuncGroup::Init() - Invalid FuncGroupId


                        1.3 GetListOfFuncGroupIdsByAppIdSuccess
                            Test initializes a Function Group: MockFuncGroupName.
                            Input: test calls GetListOfFuncGroupIdsByAppId method via AppInstanceController AppInstStatusChanged with valid input.

                            **Test steps**
                            
                               1. Initialize FuncGroup with id `FuncGroupId::FIRST_VALID_ID`;
                                 | Expected result: on calling GetFuncGroupId, the `FuncGroupId::FIRST_VALID_ID` is returned;
                               2. Call AppInstStatusChanged on appInstanceController with `AppInstId::FIRST_VALID_ID`, `AppInstStatus::CANCELLED`, `apl::IProcess::AppTermState::TERM_FAILURE`;
                                 | Expected result: There are logs that show that the ManifestFrontEnd found the MockFuncGroupName from the passed AppInstId and notified it;

                            Expected logs::
                                [DEBUG] - FGM::FuncGroup::Init(group=0)
                                [INFO]  - Successful state transition initial to
                                [DEBUG] - FGM::AppInstanceController::AppInstStatusChanged(app=0, status=-2)
                                [DEBUG] - FGM::AppInstanceController::AppInstStatusChanged() - Notifying 1 groups


                        1.4 GetListOfFuncGroupIdsByAppIdFailure
                            Test removes the initial Func Group
                            Input: test calls GetListOfFuncGroupIdsByAppId method via AppInstanceController AppInstStatusChanged with fake AppInstId.

                            **Test steps**

                               1. Remove FuncGroup "MockFuncGroupName";
                               2. Call AppInstStatusChanged on appInstanceController with `-13`, `AppInstStatus::ERROR`, `apl::IProcess::AppTermState::TERM_FAILURE`;
                                 | Expected result: There are logs that show that the ManifestFrontEnd didn't find the MockFuncGroupName from the passed AppInstId and failed;

                            Expected logs::
                                [DEBUG] - FGM::AppInstanceController::AppInstStatusChanged(app=-13, status=-1)
                                [WARN]  - FGM::AppInstanceController::AppInstStatusChanged - no related function group found


                        1.5 GetFuncGroupStateFailure
                            Test initializes a FuncGroup, and creates a state: MockFuncGroupState. But doesn't associate the state to the group.
                            Input: test calls GetFuncGroupState with existing, albeit unmatching FuncGroupId & FuncGroupStateId.

                            **Test steps**

                               1. Initialize FuncGroup with id `FuncGroupId::FIRST_VALID_ID`;
                               2. Make a FuncGroupData object;
                               3. Call GetFuncGroupState on object created at step 2;
                                 | Expected result: The call is returning INVALID_ARGUMENTS. The output parameter name is not set to the state name;


                        1.6 GetFuncGroupStateSuccess
                            Test initializes a FuncGroup, and creates a state: MockFuncGroupState. It associates the state to the group.
                            Input: test calls GetFuncGroupState with expected FuncGroupId & FuncGroupStateId.

                            **Test steps**

                               1. Initialize FuncGroup with id `FuncGroupId::FIRST_VALID_ID`;
                               2. Create a FuncGroupState;
                               3. Call GetFuncGroupState on manifestFrontEnd, which contains the FuncGroup;
                                 | Expected result: The call is returning a successful result. The output parameter name is set to the state name created previously;


                        1.7 SetAppCurrentStateSuccess
                            Test initializes a FuncGroup, and creates a state: MockFuncGroupState.
                            Input: test calls SetAppCurrentState with the previously created state.

                            **Test steps**

                               1. Initialize FuncGroup with id `FuncGroupId::FIRST_VALID_ID`;
                               2. Create a FuncGroupState;
                               3. Call SetAppCurrentState on manifestFrontEnd, which contains the FuncGroup;
                                 | Expected result: The call is returning a successful result;


                        1.8 SetAppCurrentStateFailure
                            Test doesn't initialize the FuncGroup, and creates a state: MockFuncGroupState.
                            Input: test calls SetAppCurrentState with the previously created state.

                            **Test steps**

                               1. Call SetAppCurrentState on manifestFrontEnd with `exm::AppInstId::INVALID` and existing FuncGroupStateId;
                                 | Expected result: The call is returning a general error result;


                        1.9 GetAppCurrentStartupConfigurationNameSuccess
                            Test initializes a FuncGroup, and creates a state: MockFuncGroupState.
                            Input: test calls GetAppCurrentStartupConfigurationName with the first valid app id.

                            **Test steps**

                               1. Initialize FuncGroup with id `FuncGroupId::FIRST_VALID_ID`;
                               2. Call GetAppCurrentStartupConfigurationName on manifestFrontEnd, which contains the FuncGroup;
                                 | Expected result: The call is returning a successful result;


                        1.10 GetAppCurrentStartupConfigurationNameFailure
                            Test skips initializing a FuncGroup, and creates a state: MockFuncGroupState.
                            Input: test calls GetAppCurrentStartupConfigurationName with an invalid app id.

                            **Test steps**

                               1. Call GetAppCurrentStartupConfigurationName on manifestFrontEnd, with `exm::AppInstId::INVALID`;
                                 | Expected result: The call is returning an invalid arguments error result.


                        1.11 GetStartupConfigurationNameFromStateSuccess
                            Test initializes a FuncGroup, and creates a state: MockFuncGroupName. It then creates an instance with a configuration.
                            The configuration startup matches the current state.
                            Input: test calls GetStartupConfigurationNameFromState via FuncGroups IsStartupConfigSameForState with the instance's app id. This then co

                            **Test steps**

                               1. Initialize FuncGroup with id `FuncGroupId::FIRST_VALID_ID`;
                               2. Create a FuncGroupState "MockFuncGroupName/Off";
                               3. Create a new instance "MockInstanceName";
                               4. Create a startup configuration "cfgName" and add it to "MockInstanceName";
                               5. Set current startup configuration for "MockInstanceName" to cfgName;
                               6. Call IsStartupConfigSameForState on FuncGroup `FuncGroupId::FIRST_VALID_ID`;
                                 | Expected result: The call is returning a successful result. The `found`` output parameter is set to `false`. The Function Group State is set to FuncGroupStateId::OFF (as set on step 2);


                        1.12 GetStartupConfigurationNameFromStateFailure
                            Test skips initializing a FuncGroup, and creates a state: MockFuncGroupState. It doesn't take care to create any configuration.
                            Input: test calls GetStartupConfigurationNameFromState with an invalid app id.

                            **Test steps**

                               1. Call IsStartupConfigSameForState on FuncGroup;
                                 | Expected result: The call is returning an invalid arguments error result. The configuration name is not set;


                        1.13 SetAppCurrentStartupConfigurationNameFromStateIdSuccess
                            Test initializes a FuncGroup, and creates a state: MockFuncGroupState. It then creates an instance with a configuration.
                            Input: test calls SetAppCurrentStartupConfigurationNameFromStateId with the instance's app id.

                            **Test steps**

                                1. Initialize FuncGroup with id `FuncGroupId::FIRST_VALID_ID`;
                                2. Create a FuncGroupState "MockFuncGroupState2";
                                3. Create a new instance "MockInstanceName";
                                4. Create a startup configuration "cfgName" and add it to "MockInstanceName";
                                5. Call SetAppCurrentStartupConfigurationNameFromStateId on FuncGroup `FuncGroupId::FIRST_VALID_ID` and state "MockFuncGroupState2";
                                 | Expected result: The call is returning a successful result.

                            Expected logs::
                                [INFO]  - Startup configuration adjusted to state: cfgName


                        1.14 SetAppCurrentStartupConfigurationNameFromStateIdFailure
                            Test skips initializing a FuncGroup, and creates a state: MockFuncGroupState. It doesn't take care to create any configuration.
                            Input: test calls SetAppCurrentStartupConfigurationNameFromStateId with an invalid app id.

                            **Test steps**

                               1. Create a FuncGroupState "MockFuncGroupState2";
                               2. Call SetAppCurrentStartupConfigurationNameFromStateId on FuncGroup `exm::AppInstId::INVALID` and state "MockFuncGroupState2";
                                 | Expected result: The call is returning an invalid arguments error result;

                            Expected logs::
                                [ERROR] - SetAppCurrentStartupConfigurationNameFromStateId - cannot get startup config from appid


                        1.15 GetNumberOfRestartAttemptsSuccess
                            Test initializes a FuncGroup, and creates a state: MockFuncGroupState. It then creates an instance with a configuration. The instance had set a number of restart attempts.
                            Input: test calls GetNumberOfRestartAttempts via the FuncGroups FillRestartDetailsForApps with the instance's app id.

                            **Test steps**

                               1. Initialize FuncGroup with id `FuncGroupId::FIRST_VALID_ID`;
                               2. Create a FuncGroupState "MockFuncGroupState2";
                               3. Create a new instance "MockInstanceName";
                               4. Create a startup configuration "cfgName" and add it to "MockInstanceName";
                               5. Set number of restarts to 3 for the instance;
                               6. Call FillRestartDetailsForApps on FuncGroup and get `appInstRestartDetails`` attribute;
                                 | Expected result: The call is returning a successful result. The number of restart attempts is set to 4 (incremented by one);


                        1.16 GetNumberOfRestartAttemptsFailure
                            Test skips initializing a FuncGroup, and creates a state: MockFuncGroupState. It doesn't take care to create any configuration.
                            Input: test calls GetNumberOfRestartAttempts with an invalid app id.

                            **Test steps**

                               1. Create a FuncGroupState "MockFuncGroupState2";
                               2. Create a new instance "MockInstanceName";
                               3. Set number of restarts to 3 for the instance;
                               4. Call GetNumberOfRestartAttempts on manifestFrontEnd;
                                 | The call is returning an invalid arguments error result. The number of restart attempts is not changed;

 
.. test-file:: MFE_FGA_CT_report.xml
    :file: _ct/_test_reports/ct_reports/MFE_FGA_CT_report.xml
    :id: MFE_FGA_CT
    :auto_suites:
    :auto_cases:

