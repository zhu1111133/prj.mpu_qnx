FGM_FGCTRL_CT
*************
.. test_spec:: FGM_FGCTRL_CT
    :id: TS_COMPONENT_FGM_FGCTRL_CT
    :status: accepted
    :tests: SC_EXM_FGM, SC_EXM_FGCTRL
    :tags: test_interface, test_equi_class

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components. In this case the target components are
            FuncGroupManager, FuncGroupController and StartupStateStarter.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes
            are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating that the
            functional aspects of each component are working as expected.
            Equivalence classes are based on the MessageType of the PipcMessageSTM which is received on the mocked Socket objects.
            The testing technique is based on:

                - GTest for running the tests and asserting the correct results;
                - GMock for setting expectations on mock interfaces/objects;
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

        **Test suite**

            1. IFuncGroup Interface

                Description:

                    Create the test class which consists of the real objects represented by classes/interfaces related to the components under test.
                    In the following test suite, real objects from the following components are integrated: FuncGroupManager, FuncGroupController
                    and StartupStateStarter. Further, mocked dependencies are included to facilitate achieving the desired result.
                    The Setup/Teardown and SetUpTestSuite/TearDownTestSuite methods of the test class contain initializations
                    or different pre-actions/post-actions of the test. Real FuncGroupManager, FuncGroupController and StartupStateStarter instances
                    are created. Mocks for Socket and MappedPtr are also created. The methods under test will be triggered by calls to
                    FuncGroupController::StartWaitingForRequests (which starts FuncGroupController::routine), StartupStateStarter::StartTransition and
                    StartupStateStarter::SetMachineFGStartupResult. Mocked expectations are set so that FuncGroupController::routine will process
                    two situations with the following messages/requests:

                        * SET_STATE message, followed by GET_EXECUTION_ERROR message, followed by response message
                          (will test the following methods: GetState, GetExecutionError, SetAppPropertiesAccessor, SetState);
                        * GET_STATE, followed by response message
                          (will test the following methods: SetMachineFGStartupResult, GetMachineFGStartupErrorCause).

                    In this way, the CT will be able to reach and test all the methods from the IFuncGroup interface. FuncGroupController::routine
                    will run in parallel with the test thread and while running, FuncGroupController::routine is expected to reach certain mocked calls
                    (denoted by EXPECT_CALL inside the test); to keep the test thread from finishing too quickly (thus preventing FuncGroupController::routine
                    from reaching the expected calls), it is blocked until a either a timeout occurs (100ms), or until the last EXPECT_CALL is satisfied
                    (which signifies that the test was successful).

                **Test cases**

                    1.1 GetState, GetExecutionError, SetAppPropertiesAccessor and SetState methods

                        Input: StartupStateStarter::StartTransition is called, which will trigger FuncGroupManager::SetAppPropertiesAccessor
                        and FuncGroupManager::SetState; the call also ensures that the FuncGroup is correctly configured and that the correct
                        FG state ID is retrieved when the mocked GET_EXECUTION_ERROR message is received. Next, FuncGroupController::StartWaitingForRequests
                        is called, which starts FuncGroupController::routine, which will first process a SET_STATE message, followed by a GET_EXECUTION_ERROR message,
                        followed by a response message (the message processing will trigger FuncGroupManager::GetState and FuncGroupManager::GetExecutionError).

                        **Test steps**

                            1. In SetUpTestSuite, initialize the memory pool and create the real FuncGroupManager unique_ptr instance;
                            2. In the test fixture constructor, create the mocked Socket and MappedPtr unique_ptr instances,
                               the real FuncGroupController unique_ptr instance and the real StartupStateStarter object;
                            3. Inside the test, set expectations on g_mockMappedPtr for the following methods to be called:
                                * operatorArrow_ (called during StartupStateStarter::StartTransition);
                                * open (called during StartupStateStarter::StartTransition);
                            4. Set expectations on mockIFuncGroupUniqueIdTranslator for the following methods to be called:
                                * GetFuncGroupId (called during StartupStateStarter::StartTransition);
                                * GetFuncGroupStateId (called during StartupStateStarter::StartTransition);
                                * GetFuncGroup (called during FuncGroupManager::SetAppPropertiesAccessor);
                            5. Set expectations on mockStaticDataAccessor for GetListOfAppInstanceIDs to be called (during
                               FuncGroup::Init and FuncGroup::BuildAppInstIdActions);
                            6. Set expectations on mockTimeoutServer for GetNew to be called (during StartupStateStarter::StartTransition,
                               will also set the timeout object to a mocked type);
                            7. Set expectations on mockTimeout for the following methods to be called:
                                * Start (called during StartupStateStarter::StartTransition);
                                * Cancel (called during StartupStateStarter::StartTransition);
                            8. Call StartupStateStarter::StartTransition;
                                    | Expected result: Method returns StdReturnType::OK and the SetAppPropertiesAccessor and
                                      SetState methods, implemented by FuncGroupManager, are successfully executed.
                                      The log messages from below are expected to be present in the test output logs.
                            9. Create the following mocked PipcMessages:
                                * SET_STATE (needed for retrieving a valid FG request when processing the GET_EXECUTION_ERROR message);
                                * GET_EXECUTION_ERROR (with ::bosch::vrte::exm::StateClientResult::IN_ERROR_STATE);
                                * Response message (with valid FG ID and FG state ID);
                            10. Set expectations on mockStaticDataAccessor for the following methods to be called:
                                * GetListOfAppInstanceIDs (called during FuncGroup::FillRestartDetailsForApps and FuncGroup::BuildAppInstIdActions);
                                * GetListOfAllAppInstanceIDs (called during FuncGroup::BuildAppInstIdActions);
                            11. Set expectations on mockPropertiesAccessor for GetAppInfo to be called
                                (during FuncGroupController::HandleGetExecutionErrorMessage);
                            12. Set expectations on g_mockMappedPtr for open to be called (during FuncGroupController::HandleSetStateMessage
                                and FuncGroupController::HandleGetExecutionErrorMessage);
                            13. Set expectations on mockIFuncGroupUniqueIdTranslator for the following methods to be called:
                                * GetFuncGroupId (called during FuncGroupController::HandleSetStateMessage
                                  and FuncGroupController::HandleGetExecutionErrorMessage);
                                * GetFuncGroupStateId (called during FuncGroupController::HandleSetStateMessage
                                  and FuncGroupController::HandleGetExecutionErrorMessage);
                                * GetFuncGroup (called during FuncGroupRequest::SendSetStateResponse);
                                * GetFuncGroupState (called during FuncGroupRequest::SendSetStateResponse);
                            14. Set expectation on mockSpecialStateTransitionCheck for method CheckTransition to be called multiple times
                                (during FuncGroupController::HandleIncomingMessages);
                            15. Set expectations on g_mockSocket for the following methods to be called:
                                * create (called during PipcChannelSTM::Init);
                                * connect (called during FuncGroupController::NotificationHelper::ProcessNotifications);
                                * close (called during NotificationHelper Dtor);
                                * trySend_ (called during PipcChannelSTM::SendMessage);
                            16. Create a sequence of EXPECT_CALLs (::testing::Expectation types) which will ensure correct program execution/flow using mocks
                                and will unblock the test thread once all EXPECT_CALLs have been satisfied (this sequence of EXPECT_CALLs has to be
                                satisfied in this exact order, otherwise the test will fail):
                                    - g_mockSocket::tryPeek_ (called during PipcChannelSTM::WaitForNewData; Expectation - waitForNewDataFirstTime);
                                    - g_mockSocket::getOverflowFlag (called during PipcChannelSTM::QueuedMessagesOverflow; Expectation - noMessageQueueOverflow);
                                    - g_mockSocket::tryPeek_ (called during PipcChannelSTM::AnyMessageChanged; Expectation - messageChanged);
                                    - g_mockSocket::tryReceive_ (called during PipcChannelSTM::ReadNextMessage; Expectation - handleSetStateMessage);
                                    - g_mockSocket::tryReceive_ (called during PipcChannelSTM::ReadNextMessage; Expectation - handleGetExecutionErrorMessage);
                                    - g_mockSocket::tryReceive_ (called during PipcChannelSTM::ReadNextMessage; Expectation - handleStateRequestsDone);
                                    - g_mockSocket::tryPeek_ (called during PipcChannelSTM::AnyMessageChanged; Expectation - noMessageChanged);
                                    - g_mockSocket::tryPeek_ (called during FuncGroupController::NotificationHelper::ProcessNotifications; Expectation - internClientPeeksResponseMessage);
                                    - g_mockSocket::tryReceive_ (called during FuncGroupController::NotificationHelper::ProcessNotifications; Expectation - internClientReceivesResponseMessage);
                                    - g_mockSocket::tryPeek_ (called during FuncGroupController::NotificationHelper::ProcessNotifications; Expectation - internClientPeeksQueueEmpty);
                                    - g_mockSocket::tryPeek_ (called during PipcChannelSTM::WaitForNewData; Expectation - waitForNewDataSecondTime);
                                    - g_mockSocket::getOverflowFlag (called during PipcChannelSTM::QueuedMessagesOverflow; Expectation - messageQueueOverflow);
                            17. Call StartWaitingForRequests on funcGroupController;
                                    | Expected result: Method returns StdReturnType::OK and the GetState and
                                      GetExecutionError methods, implemented by FuncGroupManager, are successfully executed.
                                      The log messages from below are expected to be present in the test output logs.
                            18. Wait for testLock to be released (and threads to finish processing);
                                    | Expected result: FuncGroupController::routine has correctly processed the mocked requests.
                            19. In the test fixture destructor, assign nullptr to the previously created unique_ptr instances
                                (the actions of TearDownTestSuite will be executed after the following/final test case).
                        
                        Expected logs::

                            - FuncGroupManager::GetState successfully executed
                            - FuncGroupManager::GetExecutionError successfully executed
                            - FuncGroupManager::SetAppPropertiesAccessor successfully executed
                            - FuncGroupManager::SetState successfully executed

                    1.2 SetMachineFGStartupResult and GetMachineFGStartupErrorCause methods
 
                        Input: StartupStateStarter::StartTransition is called to ensure that the FuncGroup is correctly configured.
                        Then, StartupStateStarter::SetMachineFGStartupResult is called, which will trigger FuncGroupManager::SetMachineFGStartupResult and is also
                        needed so that FuncGroupManager::GetMachineFGStartupErrorCause will be able to correctly retrieve information about the initial state transition.
                        Next, FuncGroupController::StartWaitingForRequests is called, which starts FuncGroupController::routine, which will process a GET_STATE message
                        (the message processing will trigger FuncGroupManager::GetMachineFGStartupErrorCause).

                        **Test steps**

                            1. In the test fixture constructor, create the mocked Socket and MappedPtr unique_ptr instances,
                               the real FuncGroupController unique_ptr instance and the real StartupStateStarter object
                               (the actions of SetUpTestSuite have already been executed before the previous test case);
                            2. Inside the test, set expectations on g_mockMappedPtr for the following methods to be called:
                                * operatorArrow_ (called during StartupStateStarter::StartTransition);
                                * open (called during StartupStateStarter::StartTransition);
                            3. Set expectations on mockIFuncGroupUniqueIdTranslator for the following methods to be called:
                                * GetFuncGroupId (called during StartupStateStarter::StartTransition);
                                * GetFuncGroupStateId (called during StartupStateStarter::StartTransition);
                                * GetFuncGroup (called during FuncGroupManager::SetAppPropertiesAccessor);
                            4. Set expectations on mockStaticDataAccessor for GetListOfAppInstanceIDs to be called (during
                               FuncGroup::Init and FuncGroup::BuildAppInstIdActions);
                            5. Set expectations on mockTimeoutServer for GetNew to be called (during StartupStateStarter::StartTransition,
                               will also set the timeout object to a mocked type);
                            6. Set expectations on mockTimeout for the following methods to be called:
                                * Start (called during StartupStateStarter::StartTransition);
                                * Cancel (called during StartupStateStarter::StartTransition);
                            7. Call StartupStateStarter::StartTransition;
                                    | Expected result: Method returns StdReturnType::OK.
                            8. Call StartupStateStarter::SetMachineFGStartupResult;
                                    | Expected result: Method returns StdReturnType::OK and the SetMachineFGStartupResult
                                      method, implemented by FuncGroupManager, is successfully executed.
                                      The log message from below is expected to be present in the test output logs.
                            9. Create the following mocked PipcMessages:
                                * GET_STATE (processing such a message will trigger one of the methods to be tested);
                                * Response message (with valid FG ID and FG state ID);
                            10. Set expectations on mockIFuncGroupUniqueIdTranslator for GetFuncGroupId to be called
                                (during FuncGroupController::HandleGetStateMessage);
                            11. Set expectation on mockSpecialStateTransitionCheck for method CheckTransition to be called multiple times
                                (during FuncGroupController::HandleIncomingMessages);
                            12. Set expectations on g_mockSocket for the following methods to be called:
                                * create (called during PipcChannelSTM::Init);
                                * connect (called during FuncGroupController::NotificationHelper::ProcessNotifications);
                                * close (called during NotificationHelper Dtor);
                                * trySend_ (called during FuncGroupController::HandleGetStateMessage);
                            13. Create a sequence of EXPECT_CALLs (::testing::Expectation types) which will ensure correct program execution/flow using mocks
                                and will unblock the test thread once all EXPECT_CALLs have been satisfied (this sequence of EXPECT_CALLs has to be
                                satisfied in this exact order, otherwise the test will fail):
                                    - g_mockSocket::tryPeek_ (called during PipcChannelSTM::WaitForNewData; Expectation - waitForNewDataFirstTime);
                                    - g_mockSocket::getOverflowFlag (called during PipcChannelSTM::QueuedMessagesOverflow; Expectation - noMessageQueueOverflow);
                                    - g_mockSocket::tryPeek_ (called during PipcChannelSTM::AnyMessageChanged; Expectation - messageChanged);
                                    - g_mockSocket::tryReceive_ (called during PipcChannelSTM::ReadNextMessage; Expectation - handleGetStateMessage);
                                    - g_mockSocket::tryReceive_ (called during PipcChannelSTM::ReadNextMessage; Expectation - handleStateRequestsDone);
                                    - g_mockSocket::tryPeek_ (called during PipcChannelSTM::AnyMessageChanged; Expectation - noMessageChanged);
                                    - g_mockSocket::tryPeek_ (called during FuncGroupController::NotificationHelper::ProcessNotifications; Expectation - internClientPeeksResponseMessage);
                                    - g_mockSocket::tryReceive_ (called during FuncGroupController::NotificationHelper::ProcessNotifications; Expectation - internClientReceivesResponseMessage);
                                    - g_mockSocket::tryPeek_ (called during FuncGroupController::NotificationHelper::ProcessNotifications; Expectation - internClientPeeksQueueEmpty);
                                    - g_mockSocket::tryPeek_ (called during PipcChannelSTM::WaitForNewData; Expectation - waitForNewDataSecondTime);
                                    - g_mockSocket::getOverflowFlag (called during PipcChannelSTM::QueuedMessagesOverflow; Expectation - messageQueueOverflow);
                            14. Call StartWaitingForRequests on funcGroupController;
                                    | Expected result: Method returns StdReturnType::OK and the GetMachineFGStartupErrorCause
                                      method, implemented by FuncGroupManager, is successfully executed.
                                      The log message from below is expected to be present in the test output logs.
                            15. Wait for testLock to be released (and threads to finish processing);
                                    | Expected result: FuncGroupController::routine has correctly processed the mocked requests.
                            16. In the test fixture destructor, assign nullptr to the previously created unique_ptr instances;
                            17. In TearDownTestSuite, assign nullptr to the previously created FuncGroupManager unique_ptr instance
                                and de-initialize the memory pool.

                        Expected logs::

                            - FuncGroupManager::SetMachineFGStartupResult successfully executed
                            - FuncGroupManager::GetMachineFGStartupErrorCause successfully executed

.. test-file:: FGM_FGCTRL_CT_report.xml
    :file: _ct/_test_reports/ct_reports/FGM_FGCTRL_CT_report.xml
    :id: CT_FGM_FGCTRL
    :auto_suites:
    :auto_cases:
