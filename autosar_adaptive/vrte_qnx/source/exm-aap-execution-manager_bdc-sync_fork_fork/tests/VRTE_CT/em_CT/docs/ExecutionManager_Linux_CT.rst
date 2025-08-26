ExecutionManager_Linux_CT
*************************
.. test_spec:: ExecutionManager_Linux_CT
    :id: TS_COMPONENT_ExecutionManager_Linux
    :status: accepted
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

            1. ExecutionManagerBase Interface

            Description:

            The methods from the ExecutionManagerBase interface are called inside the main function.
            Calling the main function directly within the test is possible by changing its name using a #define directive.
            Some time after main starts executing, ExecutionManagerBase::start will create the other EXM-related threads
            (i.e., APW, PRD, FGCTRL, etc.). These threads, along with ExecutionManagerBase, will eventually start their
            respective routines, where they will wait for signals/messages. This CT will not send any mocked or real
            signals/messages to the threads (processing signals/messages is not of interest here, what is of interest is that
            the ExecutionManagerBase methods correctly perform their actions), therefore, without any other input, the threads will wait forever.
            To prevent this, and to allow the CT to continue and test ExecutionManagerBase::cancel and ExecutionManagerBase::join,
            the CT functions as follows: inside the actual test, two std::thread-s are started, they perform their respective actions,
            and are finally joined at the end of the test.

            * One thread is responsible for:

                - Setting the expectations on the mocks;
                - Setting and passing certain arguments to main, which are relevant for ExecutionManagerBase::ParseArguments;
                - Getting the ID of the thread where main is running (which will be used for killing it later);
                - Setting a boolean variable and signalling the condition variable, thus unblocking the other thread at the expected time;
                - Calling main.

            * The other thread is responsible for:

                - Waiting until the execution of main reaches a certain point, namely the
                  getProcessShortNames call (tied to FlatBufferParser) from ConfigLoader::ConfigureProcesses (ExecutionManagerFull::StartEMUserMode).
                  This call is mocked and the respective EXPECT_CALL will set a boolean value which will
                  unblock this thread; this is achieved by using a condition variable with a timeout.
                - Killing main (running in the other thread) after the aforementioned boolean value is set
                  (and the threads started by ExecutionManagerBase::start are waiting).
                  If the timeout fires on the condition variable, it means the execution of main did not
                  reach the expected point and the test will fail (but will allow the test threads to still be joined).

            Lastly, mocked dependencies are included to ease the way of achieving the desired result.

                **Test steps**

                    1. Create a test fixture for the methods under test;
                    2. On one thread, set expectations on the mocked dependencies and initiate a call to main which will trigger the methods under test;
                    3. On another thread, wait for the ExecutionManagerBase methods to perform their actions and then kill main (running in the other thread);
                    4. Assert that main exited successfully and the expected logs are present in the test output.

                **Test cases**

                    1.1 start, cancel, join, ParseArguments, getILogStaticDataAccessor and getIFuncGroupUniqueIdTranslator methods

                        Input: Expectations on the mocked dependencies are set and main is called.

                        **Test steps**

                            1. In the test fixture constructor, create an instance of the FlatBufferParser mock (unique_ptr);
                            2. Inside the actual test, create two std::thread-s (one for setting the mocked expectations and
                               calling the main function, the other for killing the main thread after a certain point is reached),
                               start the threads, assign them with the functions they will execute and join them at the end of the test;
                                    | Expected result: Threads are started and joined successfully.
                            3. Set expectations on g_mockFlatBufferParser for certain methods to be called:
                                * isOperational (expected to be repeatedly called before any operation involving FlatBufferParser;
                                  will also set the Severity LogLevel to CT_DEBUG);
                                * reloadConfiguration (expected to be called during the construction of Loader object);
                                * getMachineNode (expected to be called during the construction of Loader object);
                            4. Create Process pointer pointing to an EXMFlatBuffer::Process (which is a mocked type)
                               (pointer will be returned later by an EXPECT_CALL of the mocked FlatBufferParser);
                            5. Create a MockProcess object so that the static pointer s_mockProcess_p can point to it
                               (s_mockProcess_p is used to redirect any real method calls related to the
                               Process created above to MOCK_METHODs);
                            6. Set expectations on g_mockFlatBufferParser for getEmProcessNode method to be called
                               (called during ExecutionManagerBase::start, will return the Process pointer created previously);
                            7. Set expectations on s_mockProcess_p for certain methods to be called:
                                * gracefulTermination (called during ExecutionManagerBase::start);
                                * maxPollingTime (called during ExecutionManagerBase::start);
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
                            18. Set expectations on mockFuncGroupUniqueIdTranslator for GetFuncGroupState to be called
                                (during StartupStateStarter::StartTransition);
                            19. Set expectations on g_mockFlatBufferParser for getProcessShortNames method to be called
                                (during ConfigLoader::ConfigureProcesses, will set the boolean variable and signal the other thread to wake up);
                            20. On one thread, call the main function;
                                    | Expected result: Method returns EXIT_SUCCESS and the start, cancel, join, ParseArguments,
                                      getILogStaticDataAccessor and getIFuncGroupUniqueIdTranslator methods,
                                      implemented by ExecutionManagerBase, are successfully executed.
                                      The log messages from below are expected to be present in the test output logs.
                            21. On the other thread, kill the thread running main (the one from the previous point) after a certain point is reached
                                (getProcessShortNames call, tied to FlatBufferParser, from ConfigLoader::ConfigureProcesses);
                                    | Expected result: Thread running main is killed successfully, test proceeds further and is able to finish.
                            22. Assign nullptr to the mocked FlatBufferParser unique_ptr instance in the test fixture destructor.

                        Expected logs::

                            - ExecutionManagerBase::start successfully executed
                            - ExecutionManagerBase::cancel successfully executed
                            - ExecutionManagerBase::join successfully executed
                            - ExecutionManagerBase::ParseArguments executed
                            - ExecutionManagerBase::getILogStaticDataAccessor successfully executed
                            - ExecutionManagerBase::getIFuncGroupUniqueIdTranslator successfully executed

.. test-file:: ExecutionManager_Linux_CT_report.xml
    :file: _ct/_test_reports/ct_reports/ExecutionManager_Linux_CT_report.xml
    :id: CT_Linux_ExecutionManager
    :auto_suites:
    :auto_cases:
