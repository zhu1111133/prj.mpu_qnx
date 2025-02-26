FGCTRL_FGM_EM_CT
****************
.. test_spec:: FGCTRL_FGM_EM_CT
    :id: TS_COMPONENT_FGCTRL_FGM_EM
    :status: accepted
    :tests: SC_EXM_FGCTRL, SC_EXM_FGM, SC_EXM_EM_FULL, SC_EXM_BASE, SC_EXM_LOG, SC_EXM_UTILS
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

            1. FuncGroupController Interface

            Description:

            Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
            In the following test suite, a real ExecutionManagerFull object is integrated, which will be used to trigger all the methods under test.
            Further, mocked dependencies are included which ease the way to achieve the desired result.
            The Setup and Teardown methods of the test class contain initializations or different pre-/post-actions of each test.
                
                **Test steps**

                    1. Create a test fixture for the methods under test;
                    2. Set expectations on the mocked dependencies;
                    3. Initiate method calls (ExecutionManagerFull.Start-/Cancel-/JoinEMUserMode) which will trigger the methods under test;
                    4. Assert that the previous method calls are successful and the expected logs are present in the test output.

                **Test cases**

                    1.1 StartWaitingForRequests, Cancel and Join methods

                        Input: Initialize MachineFG, create the FuncGroup (MachineFG) and the FuncGroupState (Startup).

                        **Test steps**

                            1. In the test fixture constructor, in order:
                                * Create an instance of the FlatBufferParser mock (unique_ptr);
                                * Expect that the following methods will be called when the MFE object is created
                                  (as part of the creation of ExecutionManagerFull): reloadConfiguration, isOperational, getMachineNode;
                                * Create an instance of the real ExecutionManagerFull (unique_ptr);
                            2. Initialize the memory pool in the test fixture SetUpTestSuite method, then continue with the actual test;
                            3. Call executionManagerFull->ParseArguments with a specific set of arguments so that the
                               timeoutValue required by ExecutionManagerFull::StartEMUserMode is different than 0 (required for
                               StartEMUserMode to proceed);
                                    | Expected result: Method returns StdReturnType::OK;
                            4. Set expectations on mockTimeoutServer for certain methods to be called:
                                * GetNew (expected to be called during StartupStateStarter::StartTransition);
                            5. Set expectations on mockTimeout for certain methods to be called:
                                * Start (expected to be called during StartupStateStarter::StartTransition);
                                * Cancel (expected to be called during StartupStateStarter::FuncGroupStateChanged);
                            6. Initialize MachineFG and create the FuncGroup (MachineFG) and the FuncGroupState (Startup);
                                    | Expected result: InitMachineFG returns StdReturnType::OK;
                                      FuncGroup_GetOrCreate returns a valid FuncGroupId;
                                      FuncGroupState_GetOrCreate returns a valid FuncGroupStateId;
                            7. Set expectations on g_mockFlatBufferParser for certain methods to be called:
                                * isOperational (expected to be repeatedly called before any operation involving FlatBufferParser);
                                * reloadConfiguration (expected to be called during the construction of Loader object);
                                * getMachineNode (expected to be called during the construction of Loader object);
                            8. Create MachineFG AutosarArPath ("/MachineFG") and append it to a vector of AutosarArPath
                               which will be set later by an EXPECT_CALL of the mocked FlatBufferParser
                               (setting the AutosarArPath is required by StartupStateStarter::StartTransition);
                            9. Set expectations on g_mockFlatBufferParser for getModeGroupARPaths method to be called
                               (this sets the AutosarArPath mentioned above, called during ConfigLoader::ConfigureFuncGroups);
                            10. Create ModeGroup pointer pointing to an EXMFlatBuffer::ModeGroup (which is a mocked type)
                                (pointer will be returned later by an EXPECT_CALL of the mocked FlatBufferParser);
                            11. Set expectations on g_mockFlatBufferParser for getModeGroupNode method to be called
                                (this returns the pointer mentioned above, called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            12. Create a MockModeGroup object so that the static pointer s_mockModeGroup_p can point to it
                                (s_mockModeGroup_p is used to redirect any real method calls related to the
                                ModeGroup created above to MOCK_METHODs);
                            13. Create a pointer to an EXMFlatBuffer::FlatBufferVector of EXMFlatBuffer::ModeDeclaration*
                                with only one element (all are mocked types); This is required by the logic in
                                FlatCfgUtils::getModeDeclarationsOfModeGroup; The pointer needs to be valid so that
                                certain nullptr checks succeed, and the vector being pointed to needs to have
                                at least one element so the ArPath of the ModeDeclaration element can be set;
                                The ArPath which is set will be required later by StartupStateStarter::StartTransition;
                            14. Set expectations on s_mockModeGroup_p for modeDeclaration method to be repeatedly called
                                (will repeatedly return the EXMFlatBuffer::FlatBufferVector* created above,
                                called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            15. Create a MockModeDeclaration object so that the static pointer s_mockModeDeclaration_p can point to it
                                (s_mockModeDeclaration_p is used to redirect any real method calls related to the
                                ModeDeclaration element created above to MOCK_METHODs);
                            16. Create the ArPath mentioned previously ("/Startup");
                            17. Set expectations on s_mockModeDeclaration_p for autosarArPath method to be repeatedly called
                                (will repeatedly return ArPath created above, called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            18. Set expectations on g_mockFlatBufferParser for getProcessShortNames method to be called
                                (during ConfigLoader::ConfigureProcesses);
                            19. Call executionManagerFull->StartEMUserMode;
                                    | Expected result: Method returns StdReturnType::OK and the StartWaitingForRequests method,
                                      implemented by FuncGroupController, is successfully executed (also returning StdReturnType::OK).
                                      The log message from below is expected to be present in the test output logs.
                            20. Call executionManagerFull->CancelEMUserMode;
                                    | Expected result: Method returns StdReturnType::OK and the Cancel method,
                                      implemented by FuncGroupController, is successfully executed.
                                      The log message from below is expected to be present in the test output logs.
                            21. Call executionManagerFull->JoinEMUserMode;
                                    | Expected result: Method returns StdReturnType::OK and the Join method,
                                      implemented by FuncGroupController, is successfully executed (also returning StdReturnType::OK).
                                      The log message from below is expected to be present in the test output logs.
                            22. Deinitialize the memory pool in the test fixture TearDownTestSuite method;
                            23. Assign nullptr to the real ExecutionManagerFull and mocked FlatBufferParser unique_ptr instances in the test fixture destructor.

                        Expected logs::

                            - FuncGroupController::StartWaitingForRequests successfully executed
                            - FuncGroupController::Cancel successfully executed
                            - FuncGroupController::Join successfully executed

.. test-file:: FGCTRL_FGM_EM_CT_report.xml
    :file: _ct/_test_reports/ct_reports/FGCTRL_FGM_EM_CT_report.xml
    :id: CT_FGCTRL_FGM_EM
    :auto_suites:
    :auto_cases:
