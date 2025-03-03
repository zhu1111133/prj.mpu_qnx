FGM_EM_CT
*********
.. test_spec:: FGM_EM_CT
    :id: TS_COMPONENT_FGM_EM
    :status: accepted
    :tests:  SC_EXM_FGM, SC_EXM_EM_FULL, SC_EXM_LOG, SC_EXM_UTILS
    :tags: test_interface

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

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

        **Test suites**

            Description:

                Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
                In the following test suite, a real FunctionGroup object is integrated, which will be used to trigger all the methods under test.
                Further, mocked dependencies are included which ease the way to achieve the desired result.
                The Setup and Teardown methods of the test class contain initializations or different pre-/post-actions of each test.

            1. AppInstanceController public methods
                
                **Test steps**

                    1. Create a test fixture for the methods under test;
                    2. Set expectations on the mocked dependencies;
                    3. Initiate method calls (FuncGroup.AppInstStatusChanged/HandleAppInstStatusChange) which will trigger the methods under test;
                    4. Assert that the previous method calls are successful and the expected logs are present in the test output.

                **Test cases**

                    1.1 StartAppInst and StopAppInst methods (StartAppInst_StopAppInst)

                        Input: real FuncGroup object

                        **Test steps**

                            1. In the test fixture constructor initialize AppInstanceController, FuncGroupContainer, StartupStateStarter and FuncGroup(unique_ptr);
                            2. In the test fixture SetUp call FuncGroup::Init which initializes the FuncGroup, set an EXPECT_CALL on 
                               FuncGroupStaticDataAccessor mock for GetListOfAppInstanceIDs and set some values for some members for StartupStateStarter object
                               in order to facilitate the execution result;
                            3. In the test set some values for some members for FuncGroup object in order to facilitate the execution result:
                                * currentState = FuncGroupStateId::INTRANSITION
                                * transitionSubState = exm::fgm::FuncGroup::TransitionSubState::WAIT_START_APP_IDS;
                                * appInstRestartDetails[0].willRestart = true;
                                * appInstRestartDetails[0].restartsLeft = 1;
                                * appInstanceExpectedActionPairIndex = 1;
                                * appInstanceExpectedActionPairList[0].appInstId = exm::AppInstId::FIRST_VALID_ID;
                                * appInstanceExpectedActionPairList[0].action = exm::fgm::FuncGroup::AppInstanceAction::START;
                            4. Set expectations on mockStaticDataAccessor for GetNumberOfRestartAttempts method to be called;
                            5. Set expectations on mockAppInstanceWorker for certain methods to be called: StartAppInst, StopAppInst;
                            6. Call FuncGroup->HandleAppInstStatusChange first time with AppInstStatus parameter as TERMINATED:
                                | Expected result: AppInstanceController::StartAppInst and FuncGroup::HandleAppInstStatusChange are successfully executed.
                            6. Call FuncGroup->HandleAppInstStatusChange first time with AppInstStatus parameter as ERROR:
                                | Expected result: AppInstanceController::StopAppInst and FuncGroup::HandleAppInstStatusChange are successfully executed.
                            7. Check via logs that AppInstanceController::StartAppInst and AppInstanceController::StopAppInst were executed.

                        Expected logs::

                            - FGM::AppInstanceController::StartAppInst
                            - FGM::AppInstanceController::StopAppInst

                    1.2 StartCheckingForUnexpectedTermination method (StartCheckingForUnexpectedTermination)

                        Input: real FuncGroup object

                        **Test steps**

                            1. In the test fixture constructor initialize AppInstanceController, FuncGroupContainer, StartupStateStarter and FuncGroup(unique_ptr);
                            2. In the test fixture SetUp call FuncGroup::Init which initializes the FuncGroup, set an EXPECT_CALL on 
                               FuncGroupStaticDataAccessor mock for GetListOfAppInstanceIDs and set some values for some members for StartupStateStarter object
                               in order to facilitate the execution result;
                            3. In the test set some values for some members for FuncGroup object in order to facilitate the execution result:
                                * currentState = FuncGroupStateId::INTRANSITION
                                * transitionSubState = exm::fgm::FuncGroup::TransitionSubState::WAIT_START_APP_IDS;
                                * appInstanceExpectedActionPairIndex = 1;
                                * appInstanceExpectedActionPairList[0].appInstId = exm::AppInstId::FIRST_VALID_ID;
                                * appInstanceExpectedActionPairList[0].action = exm::fgm::FuncGroup::AppInstanceAction::START;
                            4. Set expectations on mockAppInstanceWorker for StartCheckingForUnexpectedTermination method to be called;
                            5. Call FuncGroup->HandleAppInstStatusChange first time with AppInstStatus parameter as RUNNING:
                                | Expected result: AppInstanceController::StartCheckingForUnexpectedTermination and FuncGroup::HandleAppInstStatusChange are successfully executed.
                            6. Check via logs that AppInstanceController::StartCheckingForUnexpectedTermination was executed.

                        Expected logs::

                            - FGM::AppInstanceController::VerifyUnexpectedTermination

            2. IFuncGroupNotificator Interface

                **Test steps**

                    1. Create a test fixture for the methods under test;
                    2. Set expectations on the mocked dependencies;
                    3. Initiate method calls (FuncGroup.AppInstStatusChanged/HandleAppInstStatusChange) which will trigger the methods under test;
                    4. Assert that the previous method calls are successful and the expected logs are present in the test output.

                **Test cases**

                    2.1 FuncGroupStateChanged(_,_) method (FuncGroupStateChanged_when_notifyAboutTransitionToSameState)

                        Input: real FuncGroup and StartupStateStarter objects 

                        **Test steps**

                            1. In the test fixture constructor initialize AppInstanceController, FuncGroupContainer, StartupStateStarter and FuncGroup(unique_ptr);
                            2. In the test fixture SetUp call FuncGroup::Init which initializes the FuncGroup, set an EXPECT_CALL on 
                               FuncGroupStaticDataAccessor mock for GetListOfAppInstanceIDs and set some values for some members for StartupStateStarter object
                               in order to facilitate the execution result;
                            3. In the test set some values for some members for FuncGroup object in order to facilitate the execution result:
                                * currentState = FuncGroupStateId::INTRANSITION;
                                * notifyAboutTransitionToSameState = true; - set this to true so that StartupStateStarter::FuncGroupStateChanged(_,_) is possible
                                * lastFuncGroupNotificator = &startupStateStarter;
                                * transitionSubState = exm::fgm::FuncGroup::TransitionSubState::WAIT_START_APP_IDS;
                                * appInstanceExpectedActionPairIndex = 1;
                                * appInstanceExpectedActionPairList[0].appInstId = exm::AppInstId::FIRST_VALID_ID;
                                * appInstanceExpectedActionPairList[0].action = exm::fgm::FuncGroup::AppInstanceAction::START;
                            4. Set expectations on mockAppInstanceWorker for StartCheckingForUnexpectedTermination method to be called;
                            5. Set expectations on mockTimeout for Cancel method to be called;
                            6. Set expectations on mockExpectations for BroadcastOneCall method to be called;
                            7. Call FuncGroup->AppInstStatusChanged with AppInstStatus parameter as RUNNING:
                                | Expected result: The flow would reach in its execution the method under test (FuncGroup::AppInstStatusChanged -> 
                                  FuncGroup::NotifyExistingStateChanges -> StartupStateStarter::FuncGroupStateChanged). 
                                  StartupStateStarter::FuncGroupStateChanged(_,_) and FuncGroup::AppInstStatusChanged are successfully executed.
                            8. Check via logs that StartupStateStarter::FuncGroupStateChanged(_,_) was executed.

                        Expected logs::

                            - StartupStateStarter::FuncGroupStateChanged: group= 0, state= -4

                    2.2 FuncGroupStateChanged(_,_,_) method (FuncGroupStateChanged_when_notifyAboutStateChange)

                        Input: real FuncGroup and StartupStateStarter objects 

                        **Test steps**

                            1. In the test fixture constructor initialize AppInstanceController, FuncGroupContainer, StartupStateStarter and FuncGroup(unique_ptr);
                            2. In the test fixture SetUp call FuncGroup::Init which initializes the FuncGroup, set an EXPECT_CALL on 
                               FuncGroupStaticDataAccessor mock for GetListOfAppInstanceIDs and set some values for some members for StartupStateStarter object
                               in order to facilitate the execution result;
                            3. In the test set some values for some members for FuncGroup object in order to facilitate the execution result:
                                * currentState = FuncGroupStateId::INTRANSITION;
                                * notifyAboutStateChange = true; - set this to true so that StartupStateStarter::FuncGroupStateChanged(_,_,_) is possible
                                * transitionErrorCause = bosch::vrte::exm::StateClientResult::ALREADY_IN_STATE; - set this so that StartupStateStarter::FuncGroupStateChanged(_,_,_) is possible
                                * currentFuncGroupNotificator = &startupStateStarter;
                                * transitionSubState = exm::fgm::FuncGroup::TransitionSubState::WAIT_START_APP_IDS;
                                * appInstanceExpectedActionPairIndex = 1;
                                * appInstanceExpectedActionPairList[0].appInstId = exm::AppInstId::FIRST_VALID_ID;
                                * appInstanceExpectedActionPairList[0].action = exm::fgm::FuncGroup::AppInstanceAction::START;
                            4. Set expectations on mockAppInstanceWorker for StartCheckingForUnexpectedTermination method to be called;
                            5. Set expectations on mockTimeout for Cancel method to be called;
                            6. Set expectations on mockExpectations for BroadcastOneCall method to be called;
                            7. Call FuncGroup->AppInstStatusChanged with AppInstStatus parameter as RUNNING:
                                | Expected result: The flow would reach in its execution the method under test (FuncGroup::AppInstStatusChanged -> 
                                  FuncGroup::NotifyExistingStateChanges -> StartupStateStarter::FuncGroupStateChanged). 
                                  StartupStateStarter::FuncGroupStateChanged(_,_,_) and FuncGroup::AppInstStatusChanged are successfully executed.
                            8. Check via logs that StartupStateStarter::FuncGroupStateChanged(_,_,_) was executed.

                        Expected logs::

                            - StartupStateStarter::FuncGroupStateChanged: cause=12

        
.. test-file:: FGM_EM_CT_report.xml
    :file: _ct/_test_reports/ct_reports/FGM_EM_CT_report.xml
    :id: CT_FGM_EM
    :auto_suites:
    :auto_cases:
