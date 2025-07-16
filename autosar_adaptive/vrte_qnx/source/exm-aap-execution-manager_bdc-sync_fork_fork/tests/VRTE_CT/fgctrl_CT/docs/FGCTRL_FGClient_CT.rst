FGCTRL_FGClient_CT
******************
.. test_spec:: FGCTRL_FGClient_CT
    :id: TS_COMPONENT_FGCTRL_FGClient_CT
    :status: accepted
    :tests: SC_EXM_FGCTRL, SC_EXM_FGCLT
    :tags: test_interface, test_equi_class

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components. In this case the target components are
            FuncGroupController and FuncGroupClient.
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

            Description:

                Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
                In the following test suite, real objects from the following components are integrated: FuncGroupController and FunctionGroupClient.
                Further, there are included mock dependencies which ease the way to achieve the desired result.
                In Setup and Teardown methods of the test class could be found initializations or different pre-actions/post-actions of the test.
                Real FuncGroupController instance is created. Mocks for Socket and MappedPtr are also created. Next, the real FuncGroupController instance
                calls StartWaitingForRequests inside the test thread (which starts the FuncGroupController::routine). Mocked expectations
                are set so that FuncGroupController::routine will process a SET_STATE request, going through all the methods from the
                IFuncGroupNotificator interface along the way. The test thread is then blocked until either a timeout occurs (100ms),
                or until the last EXPECT_CALL is satisfied (signifying that the test was successful).

            1. IFuncGroupNotificator Interface

                **Test cases**

                    1.1 FuncGroupStateChanged method (FuncGroupStateChanged_with_two_params_And_SendMessage)

                        Input: PipcMessageSTM mockSetStateMessage has StateClientResult::OK and it is passed as a parameter to 'tryReceive_' method EXPECT_CALL when in 
                        PipcChannelSTM::ReadNextMessage.
                        PipcMessageSTM mockResponseMessage has StateClientResult::OK and it is passed as a parameter to 'tryReceive_' method EXPECT_CALL when in 
                        FuncGroupController::NotificationHelper::ProcessNotifications.

                        **Test steps**

                            1. Mock PipcMessage with SET_STATE message type and StateClientResult::OK;
                            2. Mock response PipcMessage with a valid FG id and FG state id and a StateClientResult::OK;
                            3. Set expectation on mockFuncGroup for methods SetAppPropertiesAccessor & SetState to be called;
                            4. Set expectation on g_mockMappedPtr for method open to be called multiple times;
                            5. Set expectation to be called on g_mockSocket for methods:
                                * open,
                                * connect,
                                * WaitForNewData,
                                * tryReceive,
                                * tryPeek,
                                * trySend,
                                * getOverflowFlag.
                            6. Set expectation to be called on mockIFuncGroupUniqueIdTranslator for methods:
                                * GetFuncGroupId,
                                * GetFuncGroupStateId,
                                * GetFuncGroup,
                                * GetFuncGroupState.
                            7. Set expectation on mockSpecialStateTransitionCheck for method CheckTransition to be called multiple times;
                            8. Call StartWaitingForRequests on funcGroupController;
                                | Expected result: Call returns StdReturnType::OK;
                            9. Wait for testLock to be released (and threads to finish processing);
                                | Expected result: FuncGroupController::routine processes the mocked requests. FuncGroupStateChanged method, implemented by FuncGroupController, is successfully executed
                                  via FuncGroupController::NotificationHelper::ProcessNotifications and retrieves the FG during the
                                  request processing inside FuncGroupController::routine.
                                  (FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications -> FuncGroupController::FuncGroupStateChanged).
                            10. Check via logs that FuncGroupController::FuncGroupStateChanged(_, _, _) method was called.
                        
                        Expected logs::

                            - [CT-DEBUG] - FuncGroupController::FuncGroupStateChanged(_, _) successfully executed

                    1.2 FuncGroupStateChanged method (FuncGroupStateChanged_with_three_params)
 
                        Input: PipcMessageSTM mockSetStateMessage has StateClientResult::OK and it is passed as a parameter to 'tryReceive_' EXPECT_CALL method when in 
                        PipcChannelSTM::ReadNextMessage.
                        PipcMessageSTM mockResponseMessage has StateClientResult::OK and it is passed as a parameter to 'tryReceive_' EXPECT_CALL method when in 
                        FuncGroupController::NotificationHelper::ProcessNotifications.

                        **Test steps**

                            1. Mock PipcMessage with SET_STATE message type and StateClientResult::INVALID_MESSAGE;
                            2. Mock response PipcMessage with a valid FG id and FG state id and a StateClientResult::INVALID_MESSAGE;
                            3. Set expectation on mockFuncGroup for methods SetAppPropertiesAccessor & SetState to be called;
                            4. Set expectation on g_mockMappedPtr for method open to be called multiple times;
                            5. Set expectation to be called on g_mockSocket for methods:
                                * open, 
                                * connect, 
                                * WaitForNewData, 
                                * tryReceive, 
                                * tryPeek,
                                * trySend,
                                * getOverflowFlag.
                            6. Set expectation to be called on mockIFuncGroupUniqueIdTranslator for methods:
                                * GetFuncGroupId, 
                                * GetFuncGroupStateId, 
                                * GetFuncGroup, 
                                * GetFuncGroupState.
                            7. Set expectation on mockSpecialStateTransitionCheck for method CheckTransition to be called multiple times;
                            8. Call StartWaitingForRequests on funcGroupController;
                                | Expected result: Call returns StdReturnType::OK;
                            9. Wait for testLock to be released (and threads to finish processing);
                                | Expected result: FuncGroupController::routine processes the mocked requests. FuncGroupStateChanged method, implemented by FuncGroupController, is successfully executed
                                  via FuncGroupController::NotificationHelper::ProcessNotifications and retrieves the FG during the
                                  request processing inside FuncGroupController::routine.
                                  (FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications -> FuncGroupController::FuncGroupStateChanged).
                            10. Check via logs that FuncGroupController::FuncGroupStateChanged(_, _, _) method was called.

                        Expected logs::

                            - [CT-DEBUG] - FuncGroupController::FuncGroupStateChanged(_, _, _) successfully executed

            2. Interaction with FunctionGroupClient via utils::PipcChannelSTM
            
                **Test cases**

                    2.1 SendMessage method (FuncGroupStateChanged_with_two_params_And_SendMessage)

                        Input: PipcMessageSTM mockSetStateMessage has StateClientResult::INVALID_MESSAGE and it is passed as a parameter to 'tryReceive_' EXPECT_CALL method when in 
                        when in PipcChannelSTM::ReadNextMessage.
                        PipcMessageSTM mockResponseMessage has StateClientResult::INVALID_MESSAGE and it is passed as a parameter to 'tryReceive_' EXPECT_CALL method when in 
                        FuncGroupController::NotificationHelper::ProcessNotifications.

                        **Test steps**

                            1. Mock PipcMessage with SET_STATE message type and StateClientResult::OK;
                            2. Mock response PipcMessage with a valid FG id and FG state id and a StateClientResult::OK;
                            3. Set expectation on mockFuncGroup for methods SetAppPropertiesAccessor & SetState to be called;
                            4. Set expectation on g_mockMappedPtr for method open to be called multiple times;
                            5. Set expectation to be called on g_mockSocket for methods:
                                * open, 
                                * connect, 
                                * WaitForNewData,
                                * tryReceive, 
                                * tryPeek,
                                * trySend,
                                * getOverflowFlag.
                            6. Set expectation to be called on mockIFuncGroupUniqueIdTranslator for methods:
                                * GetFuncGroupId, 
                                * GetFuncGroupStateId, 
                                * GetFuncGroup, 
                                * GetFuncGroupState.
                            7. Set expectation on mockSpecialStateTransitionCheck for method CheckTransition to be called multiple times;
                            8. Call StartWaitingForRequests on funcGroupController;
                                | Expected result: Call returns StdReturnType::OK;
                            9. Wait for testLock to be released (and threads to finish processing);
                                | Expected result: FuncGroupController::routine processes the mocked requests. SendMessage method, implemented by PipcChannelSTM, is successfully executed
                                  via FuncGroupRequest::SendSetStateResponse (part of FuncGroupController component).
                                  (FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications -> FuncGroupController::FuncGroupStateChanged 
                                  -> FuncGroupRequest::FuncGroupStateChanged -> FuncGroupRequest::FuncGroupStateChanged -> FuncGroupRequest::SendSetStateResponse -> PipcChannelSTM::SendMessage).
                            10. Check via logs that PipcChannelSTM::SendMessage method was called.
                        
                        Expected logs::

                            - [CT-DEBUG] - PipcChannelSTM::SendMessage successfully executed

.. test-file:: FGCTRL_FGClient_CT_report.xml
    :file: _ct/_test_reports/ct_reports/FGCTRL_FGClient_CT_report.xml
    :id: FGCTRL_FGClient_CT
    :auto_suites:
    :auto_cases:
