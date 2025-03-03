STATE_CLIENT_FGCLT_CT
*********************
.. test_spec:: STATE_CLIENT_FGCLT_CT
    :id: TS_COMPONENT_STATE_CLIENT_FGCLT
    :status: accepted
    :tests:  SC_EXM_STATE_CLIENT, SC_EXM_FGCLT, SC_ARA_EXEC_STATE_CLIENT, SC_EXM_LOG, SC_EXM_UTILS
    :tags: test_interface, test_equi_class, test_fault_inj

        **Test Environment**

            The script `ct_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `test_CTs.py` to handle test execution.
            There is no arxml configuration needed, typically the build artifacts are the test executables and various dynamic and static libraries.

        **Test Case Design**

            Verify that Execution Management has a correct communication between its internal components.
            The internal components are represented by real objects within the CT. Where possible other helper or dependency classes are mocked in order to facilitate the desired flow of the program for testing the proper interaction with interfaces.
            The interface methods, regardless of their implementation class, are called via real objects with the purpose of validating that the functional aspects of each component are working as expected.

            Create the test class which consists of the real object represented by classes/interfaces related to the components under test.
            In the following test suite, real objects from the following components are integrated: StateClient and FuncGroupClient
            The GTest simulates a STM that calls the State Client's interfaces because StateClient component is used by STM, 
            and also sends valid response message via PipcChannelSTM on behalf of FuncGroupController

            The testing technique is based on:
                - GTest for running the tests and asserting the correct results;
                - GMock for setting expectations on mock interfaces/objects;
                - CMake to ensure a correct inclusion/linking when creating the test target.

        **Test Preparation**

            The Component Tests are run via the script `test_CTs.py`. The tests are built and copied over to the QEMU machine. The test collection is broken in batches, then each batch is run.
            Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
            The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

        **Test suites**

            1. IStateClient Interface and FuncGroupClient Interface
                
                Description:
                    The test class contains equivalence class test for the IStateClient and FuncGroupClient Interface.
                    For each method, there are test cases to cover the fail case, and success case.
                    The IStateClient interface methods are called via the StateClient object 
                    and FuncGroupClient Interface methods are called by StateClient object. 

                    **Test cases**


                        1.1 SetState method failed because FuncGroupClient::SetState returns CHANNEL_ERROR 

                            Input: Valid FunctionGroupState, no EXE_CLIENT_ENV_VAR set.

                            **Test steps**

                               1. Create a socket "FGM_STM";
                               2. Create a real stateClient object;
                               3. Create a FunctionGroup "DefaultFG" with a state "On";
                               4. Call SetState with the "On" state on stateClient;
                                 | Expected result: SetState method returns the error ara::exec::ExecErrc::kCommunicationError.

                            Expected logs::
                                
                                - [WARN]  - FuncGroupClient::SetState communication error.

                        1.2 GetInitialMachineStateTransitionResult method failed because FuncGroupClient::GetState returns CHANNEL_ERROR 

                            Input: Valid FunctionGroupState, no EXE_CLIENT_ENV_VAR set.

                            **Test steps**

                                1. Create a real stateClient object;
                                2. Create a shared memory "MachineFGData";
                                3. Call GetInitialMachineStateTransitionResult on stateClient;
                                  | Expected result: GetInitialMachineStateTransitionResult method returns the error ara::exec::ExecErrc::kCommunicationError.

                            Expected logs::
                                
                                - [WARN]  - FuncGroupClient::GetState communication error.

                        1.3 GetExecutionError method failed because FuncGroupClient::GetExecutionError returns CHANNEL_ERROR 

                            Input: Valid FunctionGroupState, PipcChannelSTM is not initialized.

                            **Test steps**

                               1. Set environment variable EXE_CLIENT to "-1"
                               2. Create a real stateClient object;
                               3. Create a FunctionGroup "DefaultFG";
                               4. Call GetExecutionError on stateClient;
                                 | Expected result: GetExecutionError method returns the error ara::exec::ExecErrc::kCommunicationError.

                            Expected logs::
                                
                                - [ERROR] - PipcChannelSTM::Connect - Failed to connect client socket
                                - [ERROR] - FuncGroupClient::DoInit: Failed to create the pipc channel!
                                - [WARN]  - FuncGroupClient::GetExecutionError communication error.

                        1.4 SetState method success 

                            Input: Valid FunctionGroupState

                            **Test steps**

                               1. Create a socket "EXM_STM";
                               2. Create a real stateClient object;
                               3. Create a FunctionGroup "DefaultFG" with a state "On";
                               4. Call SetState on stateClient;
                               5. Send `::bosch::vrte::exm::StateClientResult::OK` on "EXM_STM" socket;
                                 | Expected result: SetState method successfully finished.

                        1.5 GetInitialMachineStateTransitionResult method success 

                            Input: Valid FunctionGroupState

                            **Test steps**

                                1. Create a real stateClient object;
                                2. Create a shared memory "MachineFGData";
                                3. Call GetInitialMachineStateTransitionResult on stateClient;
                                4. Send `::bosch::vrte::exm::StateClientResult::OK` on "EXM_STM" socket;
                                  | Expected result: GetInitialMachineStateTransitionResult method successfully finished.

                        1.6 GetExecutionError method success 

                            Input: Valid FunctionGroupState

                            **Test steps**

                                1. Create Thread "MyThread";
                                2. Call method WaitForNewData on socket_EXM;
                                  | Expected result: The call returns StdReturnType::OK;
                                3. Call method ReadNextMEssage on socket_EXM;
                                  | Expected result: The call returns StdReturnType::OK;
                                4. Set environment variable EXE_CLIENT to "-1"
                                5. Create a response of type GET_EXECUTION_ERROR_RESPONSE;
                                6. Send the response by calling SendMessage on socket_EXM;
                                  | Expected result: The send is returning StdReturnType::OK;
                                7. Start the thread by calling join on it;
                                  | Expected result: GetExecutionError method successfully finished.


            2. CallbackStateClient Interface

                Description:
                
                    CallbackStateClient Interface are called by Execution Client component's routine method when retrieved process state update from EXM.
                    Send process state update message from test code and call CallbackStateClient Interface AnyExecErrorEventChanged and GetNextChangedExecErrorEvent
    
                    **Test cases**
    
                        2.1 ExecErrorEventChanged
    
                            Input: None

                            **Test steps**

                               1. Create a real stateClient object;
                               2. Call trySend on socket_FGM with char array "MachineFG";
                               3. Wait for 200ms;
                                 | Expected result: AnyExecErrorEventChanged and GetNextChangedExecErrorEvent are called.



.. test-file:: STATE_CLIENT_FGCLT_CT_report.xml
    :file: _ct/_test_reports/ct_reports/STATE_CLIENT_FGCLT_CT_report.xml
    :id: CT_STATE_CLIENT_FGCLT
    :auto_suites:
    :auto_cases:
