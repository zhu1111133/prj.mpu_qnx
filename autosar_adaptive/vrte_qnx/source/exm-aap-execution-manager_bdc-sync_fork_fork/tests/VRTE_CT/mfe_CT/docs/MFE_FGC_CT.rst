MFE_FGC_CT
**********
.. test_spec:: MFE_FGC_CT
    :id: TS_COMPONENT_MFE_FGC_CT
    :status: accepted
    :tests: SC_EXM_MFE, SC_EXM_FGCTRL, SC_EXM_LOG, SC_EXM_UTILS
    :tags: test_interface, test_equi_class

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components.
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
                In the following test suite, real objects from the following components are integrated: ManifestFrontEnd and FuncGroupController. 
                Further, there are included mock dependencies which ease the way to achieve the desired result.
                In Setup and Teardown methods of the test class could be found initializations or different pre-actions/post-actions of the test.

            1. IFuncGroupUniqueIdTranslator Interface

                **Test cases**
 
                    Input: real ManifestFrontEnd and FuncGroupController instances are created. Next, the real FuncGroupController instance
                    calls StartWaitingForRequests inside the test thread (which starts the FuncGroupController::routine). Mocked expectations
                    are set so that FuncGroupController::routine will process a SET_STATE request, going through all the methods from the
                    IFuncGroupUniqueIdTranslator interface along the way. The test thread is then blocked until either a timeout occurs (100ms),
                    or until the last EXPECT_CALL is satisfied (signifying that the test was successful).

                    1.1 GetFuncGroup method (GetFuncGroup_GetFuncGroupId_GetFuncGroupState_GetFuncGroupStateId)

                        **Test steps**

                            1. Make a unique_lock mutex testLock;
                            2. Register a dummy FuncGroup DummyFunctionGroups/DummyMachineFG;
                            3. Register a dummy FuncGroupState for the FuncGroup: /DummyFunctionGroups/DummyMachineFG/DummyStartup;
                            4. Register a dummy app instance: dummyAppInst;
                            5. Mock PipcMessage with SET_STATE message type;
                            6. Mock response PipcMessage with the FG id and FG state id assigned to the dummy FuncGroup;
                            7. Set expectation on mockFuncGroup for methods SetAppPropertiesAccessor & SetState to be called;
                            8. Set expectation on g_mockMappedPtr for method open to be called multiple times;
                            9. Set expectation on g_mockSocket for methods:
                                * open, 
                                * connect, 
                                * WaitForNewData, 
                                * tryReceive, 
                                * tryPeek,
                                * trySend,
                                * getOverflowFlag
                                to be called;
                            10. Set expectation on mockSpecialStateTransitionCheck for method CheckTransition to be called multiple times;
                            11. Call StartWaitingForRequests on funcGroupController;
                               | Expected result: Call returns StdReturnType::OK;
                            12. Wait for testLock to be released (and threads to finish processing);
                               | Expected result: FuncGroupController::routine processes the mocked requests. GetFuncGroup method, implemented by ManifestFrontEnd (through FuncGroupData), is successfully executed
                                    via FuncGroupController::NotificationHelper::ProcessNotifications and retrieves the FG during the
                                    request processing inside FuncGroupController::routine.
                                    (FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
                                    -> FuncGroupController::FuncGroupStateChanged -> FuncGroupRequest::FuncGroupStateChanged
                                    -> FuncGroupRequest::FuncGroupStateChanged -> FuncGroupRequest::SendSetStateResponse
                                    -> ManifestFrontEnd::GetFuncGroup -> FuncGroupData::GetFuncGroup).

                        Expected logs::

                            - [CT_DEBUG] - FuncGroupData::GetFuncGroup successfully retrieved FG

                    1.2 GetFuncGroupId method (GetFuncGroup_GetFuncGroupId_GetFuncGroupState_GetFuncGroupStateId)
 
                        **Test steps**

                            1. Make a unique_lock mutex testLock;
                            2. Register a dummy FuncGroup DummyFunctionGroups/DummyMachineFG;
                            3. Register a dummy FuncGroupState for the FuncGroup: /DummyFunctionGroups/DummyMachineFG/DummyStartup;
                            4. Register a dummy app instance: dummyAppInst;
                            5. Mock PipcMessage with SET_STATE message type;
                            6. Mock response PipcMessage with the FG id and FG state id assigned to the dummy FuncGroup;
                            7. Set expectation on mockFuncGroup for methods SetAppPropertiesAccessor & SetState to be called;
                            8. Set expectation on g_mockMappedPtr for method open to be called multiple times;
                            9. Set expectation on g_mockSocket for methods:
                                * open, 
                                * connect, 
                                * WaitForNewData, 
                                * tryReceive, 
                                * tryPeek,
                                * trySend,
                                * getOverflowFlag
                                to be called;
                            10. Set expectation on mockSpecialStateTransitionCheck for method CheckTransition to be called multiple times;
                            11. Call StartWaitingForRequests on funcGroupController;
                               | Expected result: Call returns StdReturnType::OK;
                            12. Wait for testLock to be released (and threads to finish processing);
                               | Expected result: FuncGroupController::routine processes the mocked requests. GetFuncGroupId method, implemented by ManifestFrontEnd (through FuncGroupData), is successfully executed
                                via FuncGroupController::HandleSetStateMessage and returns a valid FG id during the request processing inside
                                FuncGroupController::routine.
                                (FuncGroupController::routine -> FuncGroupController::HandleIncomingMessage -> FuncGroupController::HandleStateRequests
                                -> FuncGroupController::HandleSetStateMessage -> ManifestFrontEnd::GetFuncGroupId -> FuncGroupData::GetFuncGroupId).

                        Expected logs::

                            - [CT_DEBUG] - FuncGroupController::HandleSetStateMessage() - FuncGroupData::GetFuncGroupId returned valid FG id

                    1.3 GetFuncGroupState method (GetFuncGroup_GetFuncGroupId_GetFuncGroupState_GetFuncGroupStateId)

                        **Test steps**

                            1. Make a unique_lock mutex testLock;
                            2. Register a dummy FuncGroup DummyFunctionGroups/DummyMachineFG;
                            3. Register a dummy FuncGroupState for the FuncGroup: /DummyFunctionGroups/DummyMachineFG/DummyStartup;
                            4. Register a dummy app instance: dummyAppInst;
                            5. Mock PipcMessage with SET_STATE message type;
                            6. Mock response PipcMessage with the FG id and FG state id assigned to the dummy FuncGroup;
                            7. Set expectation on mockFuncGroup for methods SetAppPropertiesAccessor & SetState to be called;
                            8. Set expectation on g_mockMappedPtr for method open to be called multiple times;
                            9. Set expectation on g_mockSocket for methods:
                                * open, 
                                * connect, 
                                * WaitForNewData, 
                                * tryReceive, 
                                * tryPeek,
                                * trySend,
                                * getOverflowFlag
                                to be called;
                            10. Set expectation on mockSpecialStateTransitionCheck for method CheckTransition to be called multiple times;
                            11. Call StartWaitingForRequests on funcGroupController;
                               | Expected result: Call returns StdReturnType::OK;
                            12. Wait for testLock to be released (and threads to finish processing);
                               | Expected result: FuncGroupController::routine processes the mocked requests. GetFuncGroupState method, implemented by ManifestFrontEnd (through FuncGroupData), is successfully executed
                                via FuncGroupController::NotificationHelper::ProcessNotifications and retrieves the FG state during the
                                request processing inside FuncGroupController::routine.
                                (FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
                                -> FuncGroupController::FuncGroupStateChanged -> FuncGroupRequest::FuncGroupStateChanged
                                -> FuncGroupRequest::FuncGroupStateChanged -> FuncGroupRequest::SendSetStateResponse
                                -> ManifestFrontEnd::GetFuncGroupState -> FuncGroupData::GetFuncGroupState).

                        Expected logs::

                            - [CT_DEBUG] - FuncGroupData::GetFuncGroupState successfully retrieved FG state

                    1.4 GetFuncGroupStateId method (GetFuncGroup_GetFuncGroupId_GetFuncGroupState_GetFuncGroupStateId)

                        **Test steps**

                            1. Make a unique_lock mutex testLock;
                            2. Register a dummy FuncGroup DummyFunctionGroups/DummyMachineFG;
                            3. Register a dummy FuncGroupState for the FuncGroup: /DummyFunctionGroups/DummyMachineFG/DummyStartup;
                            4. Register a dummy app instance: dummyAppInst;
                            5. Mock PipcMessage with SET_STATE message type;
                            6. Mock response PipcMessage with the FG id and FG state id assigned to the dummy FuncGroup;
                            7. Set expectation on mockFuncGroup for methods SetAppPropertiesAccessor & SetState to be called;
                            8. Set expectation on g_mockMappedPtr for method open to be called multiple times;
                            9. Set expectation on g_mockSocket for methods:
                                * open, 
                                * connect, 
                                * WaitForNewData, 
                                * tryReceive, 
                                * tryPeek,
                                * trySend,
                                * getOverflowFlag
                                to be called;
                            10. Set expectation on mockSpecialStateTransitionCheck for method CheckTransition to be called multiple times;
                            11. Call StartWaitingForRequests on funcGroupController;
                               | Expected result: Call returns StdReturnType::OK;
                            12. Wait for testLock to be released (and threads to finish processing);
                               | Expected result: FuncGroupController::routine processes the mocked requests. GetFuncGroupStateId method, implemented by ManifestFrontEnd (through FuncGroupData), is successfully executed
                                via FuncGroupController::HandleSetStateMessage and returns a valid FG state id during the request processing inside
                                FuncGroupController::routine.
                                (FuncGroupController::routine -> FuncGroupController::HandleIncomingMessage -> FuncGroupController::HandleStateRequests
                                -> FuncGroupController::HandleSetStateMessage -> ManifestFrontEnd::GetFuncGroupStateId -> FuncGroupData::GetFuncGroupStateId).

                        Expected logs::

                            - [CT_DEBUG] - FuncGroupData::GetFuncGroupStateId returned valid FG state id

            2. IAppInstPropertiesAccessor Interface

                **Test cases**
 
                    Input: real ManifestFrontEnd and FuncGroupController instances are created. Next, the real FuncGroupController instance
                    calls StartWaitingForRequests inside the test thread (which starts the FuncGroupController::routine). Mocked expectations
                    are set so that FuncGroupController::routine will process a SET_STATE request, going through all the methods from the
                    IFuncGroupUniqueIdTranslator interface along the way. The test thread is then blocked until either a timeout occurs (100ms),
                    or until the last EXPECT_CALL is satisfied (signifying that the test was successful).

                    2.1 GetAppInfo method (GetAppInfo)

                        **Test steps**

                            1. Make a unique_lock mutex testLock;
                            2. Register a dummy FuncGroup DummyFunctionGroups/DummyMachineFG;
                            3. Register a dummy FuncGroupState for the FuncGroup: /DummyFunctionGroups/DummyMachineFG/DummyStartup;
                            4. Register a dummy app instance: dummyAppInst;
                            5. Mock PipcMessage with GET_EXECUTION_ERROR message type;
                            6. Set expectation on g_mockSocket for methods:
                                * connect,
                                * create,
                                * tryPeek,
                                * getOverflowFlag,
                                * tryReceive,
                                * trySend,
                                * WaitForNewData,
                                * close
                                to be called;
                            7. Set expectation on mockSpecialStateTransitionCheck for method CheckTransition to be called multiple times;
                            8. Set expectation on mockFuncGroup for method GetExecutionError to be called;
                            9. Set expectation on g_mockConfigGetter for method GetAppInfo to be called;
                            10. Call StartWaitingForRequests on funcGroupController;
                               | Expected result: Call returns StdReturnType::OK;
                            11. Wait for testLock to be released (and threads to finish processing);
                               | Expected result: FuncGroupController::routine processes the mocked requests. GetAppInfo method, implemented by ManifestFrontEnd is successfully executed
                                 via FuncGroupController::HandleGetExecutionErrorMessage and retrieves the application info during the
                                 request processing inside FuncGroupController::routine.
                                 (FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages -> FuncGroupController::HandleStateRequests 
                                 -> FuncGroupController::HandleGetExecutionErrorMessage -> ManifestFrontEnd::GetAppInfo).

                        Expected logs::

                            - [CT_DEBUG] - ManifestFrontEnd::GetAppInfo successfully executed

            3. IResourceGroupData Interface

                **Test cases**
 
                    Input: real ManifestFrontEnd instance is created. ManifestFrontEnd::ResourceGroup_GetOrCreate is immediately
                    called by ManifestFrontEnd Ctor. ManifestFrontEnd::ResourceGroup_SetBudget is not currently called by any other EXM/external component. 

                    3.1 ResourceGroup_GetOrCreate method (ResourceGroup_GetOrCreate_ResourceGroup_SetBudget)

                        **Test steps**
                            1. ManifestFrontEnd object is created;
                              | Expected result: ResourceGroup_GetOrCreate method is called. ResourceGroup_GetOrCreate method, implemented by ManifestFrontEnd through ResourceGroupData
                                is successfully executed when ManifestFrontEnd instance is created.
                                (ManifestFrontEnd Ctor -> ManifestFrontEnd::ResourceGroup_GetOrCreate -> ResourceGroupData::ResourceGroup_GetOrCreate).

                        Expected logs::

                            - [CT_DEBUG] - ResourceGroupData::ResourceGroup_GetOrCreate successfully executed

                    3.2 ResourceGroup_SetBudget method (ResourceGroup_GetOrCreate_ResourceGroup_SetBudget)
 
                         **Test steps**
                            1. Set an expectation on g_mockSocket for method close to be called multiple times;
                            2. Make a ResourceGroupId object with ResourceGroupId::MACHINE_RESOURCEGROUP_ID;
                            3. Call ResourceGroup_SetBudget on manifestFrontEnd object;
                              | Expected result: The call returns StdReturnType::OK. ResourceGroup_SetBudget method, implemented by ManifestFrontEnd through ResourceGroupData
                                is successfully executed when called directly.
                                (ManifestFrontEnd::ResourceGroup_SetBudget -> ResourceGroupData::ResourceGroup_SetBudget).

                        Expected logs::

                            - [CT_DEBUG] - ResourceGroupData::ResourceGroup_SetBudget successfully executed

            4. IEarlyAppAccessor Interface

                **Test cases**
 
                    Input: real ManifestFrontEnd instance is created. ManifestFrontEnd::GetEmProcessConfig is not
                    currently called by any other EXM/external component. 

                    4.1 GetEmProcessConfig method (GetEmProcessConfig)

                        **Test steps**

                            1. Set an expectation on g_mockSocket for method close to be called multiple times;
                            2. Set an expectation on g_mockConfigGetter for method GetEmProcessConfig to be called;
                            3. Call GetEmProcessConfig on manifestFrontEnd directly;
                              | Expected result: call returns StdReturnType::OK. GetEmProcessConfig method, implemented by ManifestFrontEnd through ConfigGetter
                                is successfully executed when called directly.
                                (ManifestFrontEnd::GetEmProcessConfig -> ConfigGetter::GetEmProcessConfig).


.. test-file:: MFE_FGC_CT_report.xml
    :file: _ct/_test_reports/ct_reports/MFE_FGC_CT_report.xml
    :id: MFE_FGC_CT
    :auto_suites:
    :auto_cases:
