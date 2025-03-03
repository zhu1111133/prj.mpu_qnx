LDR_EM_CT
*********
.. test_spec:: LDR_EM_CT
    :id: TS_COMPONENT_LDR_EM
    :status: accepted
    :tests: SC_EXM_LDR, SC_EXM_EM_FULL, SC_EXM_BASE, SC_EXM_LOG, SC_EXM_UTILS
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

            1. ILoaderControl Interface

            Description:

            Create the test class which consists of real objects represented by classes/interfaces related to the components under test.
            In the following test suite, real objects from the following components are integrated: ExecutionManagerFull and ExMConfig.
            The interface methods to be tested in this suite (get_em_sched and getISecurityPolicy) are implemented in the ExMConfig.
            ExMConfig is provided as a dummy configuration in the form of a shared library which is linked to the test binary.
            Mocked dependencies are used so that the test execution reaches the interface methods to be tested.
            The Setup and Teardown methods of the test class contain initializations or different pre-actions/post-actions of the tests.
                
                **Test steps**

                    1. Create a test fixture for the methods under test;
                    2. Set expectations on the mocked dependencies;
                    3. Initiate a method call (ExecutionManagerFull.start) which will (indirectly) trigger the methods under test;
                    4. Assert that the previous method call is successful and the expected logs are present in the test output.

                **Test cases**

                    Input: Note that this input applies to both test cases which follow.
                    A real ExecutionManagerFull instance is created and the start method (inherited from ExecutionManagerBase)
                    is called. The parameter of the ExecutionManagerFull.start method is a reference object to the ILoaderControl interface.
                    This reference object is obtained by calling the exm::ldr::getLoaderControl() method, which is implemented by the
                    dummy configuration ExMConfig (linked as a shared library to the test binary), which returns the realization of the
                    ILoaderControl interface (the interface realization is basically ExMConfig). In this way, the connection between
                    ExecutionManagerFull and the dummy configuration ExMConfig is established. Mocked expectations are set so that
                    ExecutionManagerFull.start is able to correctly go through its initialization steps (i.e., starting the threads
                    for the different member objects like MFE, PRD, FDS, etc., creating the MachineFGData mapped pointer, etc.).
                    While going through the initialization steps, ExecutionManagerFull.start will call ExecutionManagerBase::em_scheduling,
                    which, in turn, will call the get_em_sched method (method to be tested) of the ILoaderControl interface, implemented in
                    the dummy configuration ExMConfig. After this, when starting the PRD object, ExecutionManagerFull.start will call the
                    getISecurityPolicy method (method to be tested) of the ILoaderControl interface, implemented in the dummy configuration ExMConfig,
                    which will return a pointer (nullptr) to the security policy, which is then passed as the second parameter to the ProcessDriverBase::start method.

                    1.1 get_em_sched method (get_em_sched_getISecurityPolicy)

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
                                * Start (expected to be called during ExecutionManagerBase::start);
                                * cancel (expected to be called during ExecutionManagerBase::cancel);
                                * Join (expected to be called during ExecutionManagerBase::join);
                                * GetNew (expected to be called during StartupStateStarter::StartTransition);
                            5. Set expectations on mockTimeout for certain methods to be called:
                                * Start (expected to be called during StartupStateStarter::StartTransition);
                                * Cancel (expected to be called during StartupStateStarter::FuncGroupStateChanged);
                            6. Set expectations on g_mockFlatBufferParser for certain methods to be called:
                                * isOperational (expected to be repeatedly called before any operation involving FlatBufferParser);
                                * reloadConfiguration (expected to be called during the construction of Loader object);
                                * getMachineNode (expected to be called during the construction of Loader object);
                            7. Create MachineFG ShortName ("/MachineFG") and append it to a vector of ShortNames
                               which will be set later by an EXPECT_CALL of the mocked FlatBufferParser
                               (setting the ShortName is required by StartupStateStarter::StartTransition);
                            8. Set expectations on g_mockFlatBufferParser for getModeGroupARPaths method to be called
                               (this sets the ShortName mentioned above, called during ConfigLoader::ConfigureFuncGroups);
                            9. Create ModeGroup pointer pointing to an EXMFlatBuffer::ModeGroup (which is a mocked type)
                               (pointer will be returned later by an EXPECT_CALL of the mocked FlatBufferParser);
                            10. Set expectations on g_mockFlatBufferParser for getModeGroupNode method to be called
                                (this returns the pointer mentioned above, called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            11. Create a MockModeGroup object so that the static pointer s_mockModeGroup_p can point to it
                                (s_mockModeGroup_p is used to redirect any real method calls related to the
                                ModeGroup created above to MOCK_METHODs);
                            12. Create a pointer to an EXMFlatBuffer::FlatBufferVector of EXMFlatBuffer::ModeDeclaration*
                                with only one element (all are mocked types); This is required by the logic in
                                FlatCfgUtils::getModeDeclarationsOfModeGroup; The pointer needs to be valid so that
                                certain nullptr checks succeed, and the vector being pointed to needs to have
                                at least one element so the ArPath of the ModeDeclaration element can be set;
                                The ArPath which is set will be required later by StartupStateStarter::StartTransition;
                            13. Set expectations on s_mockModeGroup_p for modeDeclaration method to be repeatedly called
                                (will repeatedly return the EXMFlatBuffer::FlatBufferVector* created above,
                                called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            14. Create a MockModeDeclaration object so that the static pointer s_mockModeDeclaration_p can point to it
                                (s_mockModeDeclaration_p is used to redirect any real method calls related to the
                                ModeDeclaration element created above to MOCK_METHODs);
                            15. Create the ArPath mentioned previously ("/Startup");
                            16. Set expectations on s_mockModeDeclaration_p for autosarArPath method to be repeatedly called
                                (will repeatedly return ArPath created above, called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            17. Set expectations on g_mockFlatBufferParser for getProcessShortNames method to be called
                                (during ConfigLoader::ConfigureProcesses);
                            18. Call executionManagerFull->start;
                                    | Expected result: Method returns StdReturnType::OK and the get_em_sched method,
                                      implemented by ExMConfig, is successfully executed (also returning StdReturnType::OK) and gives
                                      ExecutionManagerFull the scheduling policy and parameters of the dummy configuration.
                                      The log message from below is expected to be present in the test output logs.
                            19. Call executionManagerFull->cancel;
                                    | Expected result: Method does not throw;
                            20. Call executionManagerFull->join;
                                    | Expected result: Method does not throw;
                            21. Deinitialize the memory pool in the test fixture TearDownTestSuite method;
                            22. Assign nullptr to the ExecutionManagerFull unique_ptr instance in the test fixture destructor.

                        Expected logs::

                            - [CT_DEBUG] - ExMConfig::get_em_sched successfully executed
                            
                    1.2 getISecurityPolicy method (get_em_sched_getISecurityPolicy)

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
                                * Start (expected to be called during ExecutionManagerBase::start);
                                * cancel (expected to be called during ExecutionManagerBase::cancel);
                                * Join (expected to be called during ExecutionManagerBase::join);
                                * GetNew (expected to be called during StartupStateStarter::StartTransition);
                            5. Set expectations on mockTimeout for certain methods to be called:
                                * Start (expected to be called during StartupStateStarter::StartTransition);
                                * Cancel (expected to be called during StartupStateStarter::FuncGroupStateChanged);
                            6. Set expectations on g_mockFlatBufferParser for certain methods to be called:
                                * isOperational (expected to be repeatedly called before any operation involving FlatBufferParser);
                                * reloadConfiguration (expected to be called during the construction of Loader object);
                                * getMachineNode (expected to be called during the construction of Loader object);
                            7. Create MachineFG AutosarArPath ("/MachineFG") and append it to a vector of AutosarArPath
                               which will be set later by an EXPECT_CALL of the mocked FlatBufferParser
                               (setting the AutosarArPath is required by StartupStateStarter::StartTransition);
                            8. Set expectations on g_mockFlatBufferParser for getModeGroupARPaths method to be called
                               (this sets the AutosarArPath mentioned above, called during ConfigLoader::ConfigureFuncGroups);
                            9. Create ModeGroup pointer pointing to an EXMFlatBuffer::ModeGroup (which is a mocked type)
                               (pointer will be returned later by an EXPECT_CALL of the mocked FlatBufferParser);
                            10. Set expectations on g_mockFlatBufferParser for getModeGroupNode method to be called
                                (this returns the pointer mentioned above, called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            11. Create a MockModeGroup object so that the static pointer s_mockModeGroup_p can point to it
                                (s_mockModeGroup_p is used to redirect any real method calls related to the
                                ModeGroup created above to MOCK_METHODs);
                            12. Create a pointer to an EXMFlatBuffer::FlatBufferVector of EXMFlatBuffer::ModeDeclaration*
                                with only one element (all are mocked types); This is required by the logic in
                                FlatCfgUtils::getModeDeclarationsOfModeGroup; The pointer needs to be valid so that
                                certain nullptr checks succeed, and the vector being pointed to needs to have
                                at least one element so the ArPath of the ModeDeclaration element can be set;
                                The ArPath which is set will be required later by StartupStateStarter::StartTransition;
                            13. Set expectations on s_mockModeGroup_p for modeDeclaration method to be repeatedly called
                                (will repeatedly return the EXMFlatBuffer::FlatBufferVector* created above,
                                called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            14. Create a MockModeDeclaration object so that the static pointer s_mockModeDeclaration_p can point to it
                                (s_mockModeDeclaration_p is used to redirect any real method calls related to the
                                ModeDeclaration element created above to MOCK_METHODs);
                            15. Create the ArPath mentioned previously ("/Startup");
                            16. Set expectations on s_mockModeDeclaration_p for autosarArPath method to be repeatedly called
                                (will repeatedly return ArPath created above, called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            17. Set expectations on g_mockFlatBufferParser for getProcessShortNames method to be called
                                (during ConfigLoader::ConfigureProcesses);
                            18. Call executionManagerFull->start;
                                    | Expected result: Method returns StdReturnType::OK and the getISecurityPolicy method,
                                      implemented by ExMConfig, is successfully executed, returning a pointer (nullptr) to the
                                      security policy of the dummy configuration.
                                      The log message from below is expected to be present in the test output logs.
                            19. Call executionManagerFull->cancel;
                                    | Expected result: Method does not throw;
                            20. Call executionManagerFull->join;
                                    | Expected result: Method does not throw;
                            21. Deinitialize the memory pool in the test fixture TearDownTestSuite method;
                            22. Assign nullptr to the ExecutionManagerFull unique_ptr instance in the test fixture destructor.

                        Expected logs::

                            - [CT_DEBUG] - ExMConfig::getISecurityPolicy successfully executed

            2. InstanceIf Interface

            Description:

            Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
            In the following test suite, a real ExecutionManagerFull object is integrated, which will be used to trigger all the methods under test.
            Further, mocked dependencies are included which ease the way to achieve the desired result.
            The Setup and Teardown methods of the test class contain initializations or different pre-/post-actions of each test.
                
                **Test steps**

                    1. Create a test fixture for the methods under test;
                    2. Set expectations on the mocked dependencies;
                    3. Initiate a method call (ExecutionManagerFull.StartEMUserMode) which will (indirectly) trigger the methods under test;
                    4. Assert that the previous method call is successful and the expected logs are present in the test output.

                **Test cases**

                    2.1 RemoveFromFunctionGroupState method

                        Input: Register a dummy app instance, initialize MachineFG, create the FuncGroup and then
                        create two FuncGroupStates (Startup, which allows the test to finish successfully, and
                        ToBeRemoved, which is expected to be removed once RemoveFromFunctionGroupState executes).
                        Lastly, add the dummy app instance to the FuncGroupState ToBeRemoved and install the instance.

                        **Test steps**

                            1. In the test fixture constructor, in order:
                                * Create an instance of the FlatBufferParser mock (unique_ptr);
                                * Expect that the following methods will be called when the MFE object is created
                                  (as part of the creation of ExecutionManagerFull): reloadConfiguration, isOperational, getMachineNode;
                                * Create an instance of the real ExecutionManagerFull (unique_ptr);
                            2. Initialize the memory pool in the test fixture SetUpTestSuite method, then continue with the actual test;
                            3. Inside the test, create the ILoaderRegistrar reference object;
                            4. Register a dummy app instance and initialize it;
                                    | Expected result: instance->init returns 0 (success);
                            5. Initialize MachineFG and create the FuncGroup (MachineFG) and the two FuncGroupStates;
                                    | Expected result: InitMachineFG returns StdReturnType::OK;
                                      FuncGroup_GetOrCreate returns a valid FuncGroupId;
                                      FuncGroupState_GetOrCreate returns valid FuncGroupStateIds for both of the created FuncGroupStates;
                            6. Add the previously created dummy app instance to the FuncGroupState ToBeRemoved;
                                    | Expected result: instance->AddToFunctionGroupState returns 0 (success);
                            7. Install the previously created dummy app instance;
                                    | Expected result: install_instance returns StdReturnType::OK;
                            8. Call executionManagerFull->ParseArguments with a specific set of arguments so that the
                               timeoutValue required by ExecutionManagerFull::StartEMUserMode is different than 0 (required for
                               StartEMUserMode to proceed);
                                    | Expected result: Method returns StdReturnType::OK;
                            9. Set expectations on mockTimeoutServer for certain methods to be called:
                                * GetNew (expected to be called during StartupStateStarter::StartTransition);
                            10. Set expectations on mockTimeout for certain methods to be called:
                                * Start (expected to be called during StartupStateStarter::StartTransition);
                                * Cancel (expected to be called during StartupStateStarter::FuncGroupStateChanged);
                            11. Set expectations on g_mockFlatBufferParser for certain methods to be called:
                                * isOperational (expected to be repeatedly called before any operation involving FlatBufferParser);
                                * reloadConfiguration (expected to be called during the construction of the real Loader object);
                                * getMachineNode (expected to be called during the construction of the real Loader object);
                            12. Create MachineFG AutosarArPath ("/MachineFG") and append it to a vector of AutosarArPath
                                which will be set later by an EXPECT_CALL of the mocked FlatBufferParser
                                (setting the AutosarArPath is required by StartupStateStarter::StartTransition);
                            13. Set expectations on g_mockFlatBufferParser for getModeGroupARPaths method to be called
                                (this sets the AutosarArPath mentioned above, called during ConfigLoader::ConfigureFuncGroups);
                            14. Create ModeGroup pointer pointing to an EXMFlatBuffer::ModeGroup (which is a mocked type)
                                (pointer will be returned later by an EXPECT_CALL of the mocked FlatBufferParser);
                            15. Set expectations on g_mockFlatBufferParser for getModeGroupNode method to be called
                                (this returns the pointer mentioned above, called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            16. Create a MockModeGroup object so that the static pointer s_mockModeGroup_p can point to it
                                (s_mockModeGroup_p is used to redirect any real method calls related to the
                                ModeGroup created above to MOCK_METHODs);
                            17. Create a pointer to an EXMFlatBuffer::FlatBufferVector of EXMFlatBuffer::ModeDeclaration*
                                with only one element (all are mocked types); This is required by the logic in
                                FlatCfgUtils::getModeDeclarationsOfModeGroup; The pointer needs to be valid so that
                                certain nullptr checks succeed, and the vector being pointed to needs to have
                                at least one element so the ArPath of the ModeDeclaration element can be set;
                                The ArPath which is set will be required later by StartupStateStarter::StartTransition;
                            18. Set expectations on s_mockModeGroup_p for modeDeclaration method to be repeatedly called
                                (will repeatedly return the EXMFlatBuffer::FlatBufferVector* created above,
                                called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            19. Create a MockModeDeclaration object so that the static pointer s_mockModeDeclaration_p can point to it
                                (s_mockModeDeclaration_p is used to redirect any real method calls related to the
                                ModeDeclaration element created above to MOCK_METHODs);
                            20. Create the ArPath mentioned previously ("/Startup");
                            21. Set expectations on s_mockModeDeclaration_p for autosarArPath method to be called 8 times,
                                which is required in order to reach ConfigLoader::RemoveSurplusStates
                                (will repeatedly return ArPath created above, called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            22. Set expectations on s_mockModeDeclaration_p for autosarArPath method to be called once
                                after the previous 8 valid calls, and this time have it return nullptr,
                                which is required in order to reach ManifestFrontEnd::UnlinkApplicationsFromState;
                            23. Set expectations on g_mockFlatBufferParser for getProcessShortNames method to be called
                                (during ConfigLoader::ConfigureProcesses);
                            24. Call executionManagerFull->StartEMUserMode;
                                    | Expected result: Method returns StdReturnType::OK and the RemoveFromFunctionGroupState method,
                                      implemented by Instance, is successfully executed (return value is discarded in the source code).
                                      The log message from below is expected to be present in the test output logs.
                            25. Call executionManagerFull->CancelEMUserMode;
                                    | Expected result: Method returns StdReturnType::OK;
                            26. Call executionManagerFull->JoinEMUserMode;
                                    | Expected result: Method returns StdReturnType::OK;
                            27. Deinitialize the memory pool in the test fixture TearDownTestSuite method;
                            28. Assign nullptr to the ExecutionManagerFull unique_ptr instance in the test fixture destructor.

                        Expected logs::

                            - Instance::RemoveFromFunctionGroupState successfully executed

                    2.2 isInstalled, get_dependency_cnt and get_dependency methods

                        Input: Register a dummy app instance and then another dummy app instance as a dependency to the previous one,
                        add the dependency between the previously-created instances and install them. Next, initialize MachineFG,
                        create the FuncGroup and the FuncGroupState (Startup). The main goal of this test is to reach DependencyVerifier::Verify,
                        which will call the isInstalled method, and DependencyVerifier::DependencyTraversal, which will call
                        the get_dependency_cnt and get_dependency methods.

                        **Test steps**

                            1. In the test fixture constructor, in order:
                                * Create an instance of the FlatBufferParser mock (unique_ptr);
                                * Expect that the following methods will be called when the MFE object is created
                                  (as part of the creation of ExecutionManagerFull): reloadConfiguration, isOperational, getMachineNode;
                                * Create an instance of the real ExecutionManagerFull (unique_ptr);
                            2. Initialize the memory pool in the test fixture SetUpTestSuite method, then continue with the actual test;
                            3. Inside the test, create the ILoaderRegistrar reference object;
                            4. Register a dummy app instance and initialize it;
                                    | Expected result: instance->init returns 0 (success);
                            5. Register another dummy app instance as a dependency to the previous one and initialize it;
                                    | Expected result: dependency->init returns 0 (success);
                            6. Add the dependency between the previously-created instances
                                    | Expected result: instance->add_dependency returns 0 (success);
                            7. Install the previously created dummy app instances;
                                    | Expected result: install_instance returns StdReturnType::OK for both instances;
                            8. Initialize MachineFG and create the FuncGroup (MachineFG) and the FuncGroupState (Startup);
                                    | Expected result: InitMachineFG returns StdReturnType::OK;
                                      FuncGroup_GetOrCreate returns a valid FuncGroupId;
                                      FuncGroupState_GetOrCreate returns a valid FuncGroupStateId;
                            9. Call executionManagerFull->ParseArguments with a specific set of arguments so that the
                               timeoutValue required by ExecutionManagerFull::StartEMUserMode is different than 0 (required for
                               StartEMUserMode to proceed);
                                    | Expected result: Method returns StdReturnType::OK;
                            10. Set expectations on mockTimeoutServer for certain methods to be called:
                                * GetNew (expected to be called during StartupStateStarter::StartTransition);
                            11. Set expectations on mockTimeout for certain methods to be called:
                                * Start (expected to be called during StartupStateStarter::StartTransition);
                                * Cancel (expected to be called during StartupStateStarter::FuncGroupStateChanged);
                            12. Set expectations on g_mockFlatBufferParser for certain methods to be called:
                                * isOperational (expected to be repeatedly called before any operation involving FlatBufferParser);
                                * reloadConfiguration (expected to be called during the construction of the real Loader object);
                                * getMachineNode (expected to be called during the construction of the real Loader object);
                            13. Create MachineFG AutosarArPath ("/MachineFG") and append it to a vector of AutosarArPath
                                which will be set later by an EXPECT_CALL of the mocked FlatBufferParser
                                (setting the AutosarArPath is required by StartupStateStarter::StartTransition);
                            14. Set expectations on g_mockFlatBufferParser for getModeGroupARPaths method to be called
                                (this sets the AutosarArPath mentioned above, called during ConfigLoader::ConfigureFuncGroups);
                            15. Create ModeGroup pointer pointing to an EXMFlatBuffer::ModeGroup (which is a mocked type)
                                (pointer will be returned later by an EXPECT_CALL of the mocked FlatBufferParser);
                            16. Set expectations on g_mockFlatBufferParser for getModeGroupNode method to be called
                                (this returns the pointer mentioned above, called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            17. Create a MockModeGroup object so that the static pointer s_mockModeGroup_p can point to it
                                (s_mockModeGroup_p is used to redirect any real method calls related to the
                                ModeGroup created above to MOCK_METHODs);
                            18. Create a pointer to an EXMFlatBuffer::FlatBufferVector of EXMFlatBuffer::ModeDeclaration*
                                with only one element (all are mocked types); This is required by the logic in
                                FlatCfgUtils::getModeDeclarationsOfModeGroup; The pointer needs to be valid so that
                                certain nullptr checks succeed, and the vector being pointed to needs to have
                                at least one element so the ArPath of the ModeDeclaration element can be set;
                                The ArPath which is set will be required later by StartupStateStarter::StartTransition;
                            19. Set expectations on s_mockModeGroup_p for modeDeclaration method to be repeatedly called
                                (will repeatedly return the EXMFlatBuffer::FlatBufferVector* created above,
                                called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            20. Create a MockModeDeclaration object so that the static pointer s_mockModeDeclaration_p can point to it
                                (s_mockModeDeclaration_p is used to redirect any real method calls related to the
                                ModeDeclaration element created above to MOCK_METHODs);
                            21. Create the ArPath mentioned previously ("/Startup");
                            22. Set expectations on s_mockModeDeclaration_p for autosarArPath method to be repeatedly called
                                (will repeatedly return ArPath created above, called during FlatCfgUtils::getModeDeclarationsOfModeGroup);
                            23. Create a ShortNames vector with the names of the previously installed instances, which will be used
                                to SetArgReferee on the argument of the getProcessShortNames EXPECT_CALL;
                            24. Set expectations on g_mockFlatBufferParser for getProcessShortNames method to be called
                                (during ConfigLoader::ConfigureProcesses) (the method's reference argument is set to be the same as the
                                ShortNames vector created in the previous step);
                            25. Create Process pointer pointing to an EXMFlatBuffer::Process (which is a mocked type)
                                (pointer will be returned later by an EXPECT_CALL of the mocked FlatBufferParser);
                            26. Set expectations on g_mockFlatBufferParser for getProcessNode method to be called
                                (this returns the pointer mentioned above, called during FlatCfgUtils::getProcessConfig
                                and FlatCfgUtils::getStartupConfigShortnamesOfProcess);
                            27. Create a MockProcess object so that the static pointer s_mockProcess_p can point to it
                                (s_mockProcess_p is used to redirect any real method calls related to the
                                Process created above to MOCK_METHODs);
                            28. Create ProcessSgid pointer pointing to an EXMFlatBuffer::ProcessSgid (which is a mocked type)
                                (pointer will be returned later by an EXPECT_CALL of the mocked FlatBufferParser);
                            29. Create a MockProcessSgid object so that the static pointer s_mockProcessSgid_p can point to it
                                (s_mockProcessSgid_p is used to redirect any real method calls related to the
                                ProcessSgid created above to MOCK_METHODs);
                            30. Create a pointer to an EXMFlatBuffer::FlatBufferVector of EXMFlatBuffer::ProcessSgid*
                                with only one element (all are mocked types); This is required by the logic in
                                FlatCfgUtils::getProcessConfigSecurityGroups and will be returned by an EXPECT_CALL later;
                            31. Create various string variables (vrtePath, exeName, exeVersion, coreMask, fcAffiliation, securityDetails)
                                which will be returned later by certain EXPECT_CALLs;
                            32. Set expectations on s_mockProcess_p for the following methods to be called:
                                * vrte_path (will return the corresponding previously created string variable);
                                * executable_name (will return the corresponding previously created string variable);
                                * executable_version (will return the corresponding previously created string variable);
                                * vrte_coremask (will return the corresponding previously created string variable);
                                * executable_reportingBehavior (will return ExecutionStateReportingBehaviorEnum::DoesNotReportExecutionState);
                                * functionClusterAffiliation (will return the corresponding previously created string variable);
                                * vrte_isSetUid (will return false);
                                * vrte_isSetGid (will return false);
                                * vrte_uid (will return 1);
                                * vrte_gid (will return 1);
                                * vrte_securityPolicyDetails (will return the corresponding previously created string variable);
                                * vrte_sgids (will return the previously created pointer to the FlatBufferVector of ProcessSgid*);
                                * startupConfig (will return nullptr);
                            33. Set expectations on s_mockProcessSgid_p for vrte_sgid method to be called (will return 1);
                            34. Call executionManagerFull->StartEMUserMode;
                                    | Expected result: Method returns StdReturnType::OK and the isInstalled, get_dependency_cnt and get_dependency methods,
                                      implemented by Instance, are successfully executed (once test execution reaches DependencyVerifier::Verify).
                                      The log messages from below are expected to be present in the test output logs.
                            35. Call executionManagerFull->CancelEMUserMode;
                                    | Expected result: Method returns StdReturnType::OK;
                            36. Call executionManagerFull->JoinEMUserMode;
                                    | Expected result: Method returns StdReturnType::OK;
                            37. Deinitialize the memory pool in the test fixture TearDownTestSuite method;
                            38. Assign nullptr to the ExecutionManagerFull unique_ptr instance in the test fixture destructor.

                        Expected logs::

                            - Instance::isInstalled - Instance is installed
                            - Instance::get_dependency_cnt successfully executed
                            - Instance::get_dependency successfully executed

                    2.3 init, GetResourceGroupId and IsAssignedMoreThanOneFg methods

                        Input: Initialize MachineFG, create the FuncGroup and the FuncGroupState (Startup).
                        Unlike test cases 2.1 and 2.2, don't register a dummy app instance at the beginning of the test,
                        instead have it be registered and configured internally during test execution (startup sequence).

                        **Test steps**

                            1. In the test fixture constructor, in order:
                                * Create an instance of the FlatBufferParser mock (unique_ptr);
                                * Expect that the following methods will be called when the MFE object is created
                                  (as part of the creation of ExecutionManagerFull): reloadConfiguration, isOperational, getMachineNode;
                                * Create an instance of the real ExecutionManagerFull (unique_ptr);
                            2. Initialize the memory pool in the test fixture SetUpTestSuite method, then continue with the actual test;
                            3. Initialize MachineFG and create the FuncGroup (MachineFG) and the FuncGroupState (Startup);
                                    | Expected result: InitMachineFG returns StdReturnType::OK;
                                      FuncGroup_GetOrCreate returns a valid FuncGroupId;
                                      FuncGroupState_GetOrCreate returns a valid FuncGroupStateId;
                            4. Call executionManagerFull->ParseArguments with a specific set of arguments so that the
                               timeoutValue required by ExecutionManagerFull::StartEMUserMode is different than 0 (required for
                               StartEMUserMode to proceed);
                                    | Expected result: Method returns StdReturnType::OK;
                            5. Set expectations on mockTimeoutServer for certain methods to be called:
                                * GetNew (expected to be called during StartupStateStarter::StartTransition);
                            6. Set expectations on mockTimeout for certain methods to be called:
                                * Start (expected to be called during StartupStateStarter::StartTransition);
                                * Cancel (expected to be called during StartupStateStarter::FuncGroupStateChanged);
                            7. Set expectations on g_mockFlatBufferParser for certain methods to be called:
                                * isOperational (expected to be repeatedly called before any operation involving FlatBufferParser);
                                * reloadConfiguration (expected to be called during the construction of the real Loader object);
                                * getMachineNode (expected to be called during the construction of the real Loader object);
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
                            18. Create a ShortNames vector with the name of the instance to be configured during startup, which will be used
                                to SetArgReferee on the argument of the getProcessShortNames EXPECT_CALL;
                            19. Set expectations on g_mockFlatBufferParser for getProcessShortNames method to be called
                                (during ConfigLoader::ConfigureProcesses) (the method's reference argument is set to be the same as the
                                ShortNames vector created in the previous step);
                            20. Create Process pointer pointing to an EXMFlatBuffer::Process (which is a mocked type)
                                (pointer will be returned later by an EXPECT_CALL of the mocked FlatBufferParser);
                            21. Set expectations on g_mockFlatBufferParser for getProcessNode method to be called
                                (this returns the pointer mentioned above, called during FlatCfgUtils::getProcessConfig
                                and FlatCfgUtils::getStartupConfigShortnamesOfProcess);
                            22. Create a MockProcess object so that the static pointer s_mockProcess_p can point to it
                                (s_mockProcess_p is used to redirect any real method calls related to the
                                Process created above to MOCK_METHODs);
                            23. Create ProcessSgid pointer pointing to an EXMFlatBuffer::ProcessSgid (which is a mocked type)
                                (pointer will be returned later by an EXPECT_CALL of the mocked FlatBufferParser);
                            24. Create a MockProcessSgid object so that the static pointer s_mockProcessSgid_p can point to it
                                (s_mockProcessSgid_p is used to redirect any real method calls related to the
                                ProcessSgid created above to MOCK_METHODs);
                            25. Create a pointer to an EXMFlatBuffer::FlatBufferVector of EXMFlatBuffer::ProcessSgid*
                                with only one element (all are mocked types); This is required by the logic in
                                FlatCfgUtils::getProcessConfigSecurityGroups and will be returned by an EXPECT_CALL later;
                            26. Create various string variables (vrtePath, exeName, exeVersion, coreMask, fcAffiliation, securityDetails, shortName)
                                which will be returned later by certain EXPECT_CALLs;
                            27. Create ProcessStartupConfig pointer pointing to an EXMFlatBuffer::ProcessStartupConfig (which is a mocked type)
                                (pointer will be pushed back into a FlatBufferVector in the next step);
                            28. Create a pointer to an EXMFlatBuffer::FlatBufferVector of EXMFlatBuffer::ProcessStartupConfig*
                                with only one element (the pointer from the previous step; all are mocked types); This is required by the logic in
                                FlatCfgUtils::getStartupConfigShortnamesOfProcess and will be returned by an EXPECT_CALL later;
                            29. Set expectations on s_mockProcess_p for the following methods to be called:
                                * vrte_path (will return the corresponding previously created string variable);
                                * executable_name (will return the corresponding previously created string variable);
                                * executable_version (will return the corresponding previously created string variable);
                                * vrte_coremask (will return the corresponding previously created string variable);
                                * executable_reportingBehavior (will return ExecutionStateReportingBehaviorEnum::DoesNotReportExecutionState);
                                * functionClusterAffiliation (will return the corresponding previously created string variable);
                                * vrte_isSetUid (will return false);
                                * vrte_isSetGid (will return false);
                                * vrte_uid (will return 1);
                                * vrte_gid (will return 1);
                                * vrte_securityPolicyDetails (will return the corresponding previously created string variable);
                                * vrte_sgids (will return the previously created pointer to the FlatBufferVector of ProcessSgid*);
                                * startupConfig (will return the previously created pointer to the FlatBufferVector of ProcessStartupConfig*);
                                * numberOfRestartAttempts (will return 0);
                            30. Set expectations on s_mockProcessSgid_p for vrte_sgid method to be called (will return 1);
                            31. Create a MockProcessStartupConfig object so that the static pointer s_mockProcessStartupConfig_p can point to it
                                (s_mockProcessStartupConfig_p is used to redirect any real method calls related to the
                                ProcessStartupConfig created above to MOCK_METHODs);
                            32. Set expectations on s_mockProcessStartupConfig_p for the following methods to be called:
                                * shortName (will return the corresponding previously created string variable);
                                * terminationBehavior (will return TerminationBehaviorEnum::ProcessIsSelfTerminating);
                                * functionGroupStateDependency (will return nullptr);
                                * executionDependency (will return nullptr);
                            33. Call executionManagerFull->StartEMUserMode;
                                    | Expected result: Method returns StdReturnType::OK and the init, GetResourceGroupId and IsAssignedMoreThanOneFg methods,
                                      implemented by Instance, are successfully executed (during the startup sequence when the dummy app instance is registered and configured).
                                      The log messages from below are expected to be present in the test output logs.
                            34. Call executionManagerFull->CancelEMUserMode;
                                    | Expected result: Method returns StdReturnType::OK;
                            35. Call executionManagerFull->JoinEMUserMode;
                                    | Expected result: Method returns StdReturnType::OK;
                            36. Deinitialize the memory pool in the test fixture TearDownTestSuite method;
                            37. Assign nullptr to the ExecutionManagerFull unique_ptr instance in the test fixture destructor.

                        Expected logs::

                            - Instance::init successfully executed
                            - ExecInstanceAttr::GetResourceGroupId successfully executed
                            - Instance::IsAssignedMoreThanOneFg successfully executed

                    2.4 setRoleAsEarlyProcess, setRoleAsECUCFG and SetResourceGroup methods

                        Input: Note - These methods are not called by any other EXM/external component, but a minimal test is
                        performed for each one as part of this test case.
                        Register two dummy app instances and set the respective roles using the setRoleAs methods, then check
                        that the roles have been set correctly. On one of the dummy app instances, call SetResourceGroup with
                        a random ResourceGroupId and then check that the Id has been correctly set.

                        **Test steps**

                            1. In the test fixture constructor, in order:
                                * Create an instance of the FlatBufferParser mock (unique_ptr);
                                * Expect that the following methods will be called when the MFE object is created
                                  (as part of the creation of ExecutionManagerFull): reloadConfiguration, isOperational, getMachineNode;
                                * Create an instance of the real ExecutionManagerFull (unique_ptr);
                            2. Initialize the memory pool in the test fixture SetUpTestSuite method, then continue with the actual test;
                            3. Inside the test, create the ILoaderRegistrar reference object;
                            4. Register a dummy app instance and initialize it;
                                    | Expected result: instance->init returns 0 (success);
                            5. Call setRoleAsEarlyProcess on the instance created in the previous step;
                                    | Expected result: Role is correctly set, approle member of the instance is equal to AppRole::EarlyProcess;
                            6. Register another dummy app instance and initialize it;
                                    | Expected result: dependency->init returns 0 (success);
                            7. Call setRoleAsECUCFG on the instance created in the previous step;
                                    | Expected result: Role is correctly set, approle member of the instance is equal to AppRole::EcuCfg;
                            8. On one of the previously created dummy app instances, call SetResourceGroup with a random ResourceGroupId;
                                    | Expected result: Id is correctly set, calling GetResourceGroupId on the same instance returns the previously set Id;
                            9. Deinitialize the memory pool in the test fixture TearDownTestSuite method;
                            10. Assign nullptr to the ExecutionManagerFull unique_ptr instance in the test fixture destructor.

.. test-file:: LDR_EM_CT_report.xml
    :file: _ct/_test_reports/ct_reports/LDR_EM_CT_report.xml
    :id: CT_LDR_EM
    :auto_suites:
    :auto_cases:
