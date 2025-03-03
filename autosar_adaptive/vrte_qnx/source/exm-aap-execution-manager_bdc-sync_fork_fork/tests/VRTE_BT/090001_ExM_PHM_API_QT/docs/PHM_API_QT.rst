090001_ExM_PHM_API_QT
=====================

.. test_spec:: 090001_ExM_PHM_API_QT
   :id: TS_BT_ExM_PHM_API_QT
   :status: accepted
   :tests: SWS_EM_EXT_100152, SWS_EM_EXT_100156, SWS_EM_EXT_100157, SWS_EM_EXT_100158, SWS_EM_EXT_100101, SWS_EM_EXT_100102, SWS_EM_EXT_100110, SWS_EM_EXT_100106, SWS_EM_EXT_100105, SWS_EM_EXT_100107, SWS_EM_EXT_100108, SWS_EM_EXT_100109, SWS_EM_EXT_100161, SWS_EM_EXT_100165, SWS_EM_EXT_100168, SWS_EM_EXT_100159,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, SB_LIB_XAAP-PSC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall verify if:

        - Execution Management creates and writes the ProcessDataBase in the shared memory and if a spawned process by Execution Management(PHM for example) has access to the shared memory of Execution Management, in order to read the ProcessDataBase from it, using the provided shared library by EXM.
        - Execution Management creates a socket and sends process state updates through it and if a spawned process by Execution Management(PHM for example) has access to the socket and can retrieve the process state updates from it, using the provided shared library by EXM.

    **Test Environment**
        The script `bt_setup.py` is used to build the binary tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `bt_run.py` to handle test execution.
        The build artifacts are the test executables and various dynamic and static libraries and generated files from ARXML.
        The target image for the Binary tests downloads the required libraries from the conan packages.

    **Test Preparation**
        The Binary Tests are run via the script `bt_run.py`. The tests are built and copied over to the QEMU machine.
        Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
        The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

    **Selected Test Case Elicitation Methods**
        - Requirements-based Test Definition

    **Pre-conditions**

        **Configuration:**

            **Base configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/generic_platform/generic_platform_case.rst
                    ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

            **Additional configuration**
                - PHMMock
                    - process_A configuration was used from the minimal platform and we just renamed "process_A" to "PHMMock"
                    - FUNCTION-CLUSTER-AFFILIATION set to PLATFORM_HEALTH_MANAGEMENT

                - additional Processes
                    - process_B
                    - process_C
                    - process_D
                    - process_E
                - additional mappings:
                    - process_B
                        - /FunctionGroups/MachineFG/Startup
                    - process_C
                        - /FunctionGroups/DefaultFG/On
                    - process_D
                        - /FunctionGroups/MachineFG/Startup
                    - process_E
                        - /FunctionGroups/MachineFG/Startup

                - process_B
                    - non-reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

                - process_C
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 20000 ms
                    - RoundRobin, prio 1

                - process_D
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 15000 ms
                    - RoundRobin, prio 1
                
                - process_E
                    - reporting process
                    - self terminating process
                    - enter and exit timeout : 15000 ms
                    - RoundRobin, prio 1

                .. uml:: diagrams/deployment/deployment.puml
                .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - stm_daemon_mock business logic
                - after started and sending the kRunning
                - stm_daemon_mock should request a state transition to /FunctionGroups/DefaultFG/On state via the StateClient API and wait until some tests are finish
                - stm_daemon_mock should request a state transition to /FunctionGroups/DefaultFG/Off state via the StateClient API and wait until some tests are finish
                - stm_daemon_mock should wait until all other tests are performed and then request /FunctionGroups/MachineFG via the StateClient API.
                - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.
                - IMPORTANT:
                    - this will asure that Execution Management transitions to /FunctionGroups/MachineFG. The positive result of the transition
                        assures that the Checker will kill Execution Management and finish the QT successfully.


            - PHMMock business logic
                - after PHMMock is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - PHMMock is initializing the ProcessDataBaseClient class
                - PHMMock is using the ProcessDataBaseClient class to retrieve the id of the "/xaap/Processes/PHMMock" ARPath
                - PHMMock is creating a ara::core::Vector<String> states and is pushing some ARPaths into it
                - PHMMock is using the ProcessDataBaseClient class to retrieve the ids of the ARPaths from states vector
                - PHMMock is creating a ara::core::Vector<String> names and is pushing some ARPaths into it
                - PHMMock is using the ProcessDataBaseClient class to retrieve the ids of the ARPaths from names vector
                - PHMMock is initializing the ProcessStateClient class
                - PHMMock is pulling data directly from the socket created by Execution Management
                - PHMMock is creating a ara::core::Vector<exm::psc::PosixStruct> expectedUpdates and is pushing some process state updates
                  that PHMMock is expecting to get through the socket that Execution Management created
                - PHMMock retrieves process state updates from the socket and verifies them with the content from expectedUpdates vector
                - PHMMock shall implement graceful termination by catching the SIGTERM signal.

            - process_B business logic
                - after process_B is started, it is not reporting anything to the Execution Management.
                - process_B shall implement graceful termination by catching the SIGTERM signal.

            - process_C business logic
                - after process_C is started, it reports to the Execution Management the kRunning via the ExecutionClient API.
                - process_C shall implement graceful termination by catching the SIGTERM signal.

            - process_D business logic
                - after process_D is started, it reports to the Execution Management the kRunning via the ExecutionClient API.
                - process_D shall implement graceful termination by catching the SIGTERM signal.

            - process_E business logic
                - after process_E is started, it reports to the Execution Management the kRunning via the ExecutionClient API.
                - process_A then waits 2 seconds and self terminates.

    **Test Case Design**

        The Execution Management daemon shall spawn and start the PHMMock.
        PHMMock should mimick the way of how the PHM will use the shared library to read the ProcessDataBase created by Execution Management and retrieve process state updates from the socket also created by Execution Management

        NOTES:

            - Verifying SWS_EM_EXT_100156, SWS_EM_EXT_100157, SWS_EM_EXT_100158, SWS_EM_EXT_100165, SWS_EM_EXT_100167, SWS_EM_EXT_100168 results in indirectly verifying SWS_EM_EXT_100101, SWS_EM_EXT_100102, SWS_EM_EXT_100106, SWS_EM_EXT_100105, SWS_EM_EXT_100107, SWS_EM_EXT_100108, SWS_EM_EXT_100109.
            - The initialization of ProcessDataBaseClient and ProcessStateClient verifies automatically SWS_EM_EXT_100152 and SWS_EM_EXT_100161 requirements

    **Test Steps**


        1. Testing SWS_EM_EXT_100101: Execution Management daemon is started. It parses the configuration, it creates the ProcessDataBase in shared memory and the /FunctionGroups/MachineFG/Startup state transition is started.

            **Expected Result:**
                * Execution Management daemon creates in the shared memory the ProcessDataBase which will contain ARPaths, of the Function Group States and processes, an the ids that Execution Management daemon asign to the ARPaths.


        2. Testing SWS_EM_EXT_100107 and SWS_EM_EXT_100108: Execution Management is starting transitioning to /FunctionGroups/MachineFG/Startup and also initializing the socket of the ProcessStateNotifier.

             **Expected Result:**
                * The Execution Management daemon initialize the socket of the ProcessStateNotifier, also starting Process_D and Process_E.
                * Execution Management sends to the socket the following process state updates:
                    - stm_daemon_mock INITIALIZING in /FunctionGroups/MachineFG/Startup
                    - PHMMock INITIALIZING in /FunctionGroups/MachineFG/Startup
                    - Process_D INITIALIZING in /FunctionGroups/MachineFG/Startup
                    - Process_E INITIALIZING in /FunctionGroups/MachineFG/Startup
                    - stm_daemon_mock RUNNING in /FunctionGroups/MachineFG/Startup
                * NOTE: We will not get process state updates for process_B because is a non-reporting process.


        3. PHMMock reports kRunning to the Execution Management daemon.

                    **Expected Result:**

                        * The Execution Management daemon receives the kRunning from PHMMock.
                        * Test that no error value returned to PHMMock returned via ExecutionClient API.
                        * Execution Management sends to the socket the following process state update:
                            - PHMMock RUNNING in /FunctionGroups/MachineFG/Startup

        4. /FunctionGroups/MachineFG/Startup processes start (Process D and Process_E) and report kRunning to the Execution Management daemon.

                    **Expected Result:**

                        * The Execution Management daemon receives the kRunning from Process_E.
                        * Test that no error value returned to PHMMock returned via ExecutionClient API.
                        * Execution Management sends to the socket the following process state update:
                            - Process_D RUNNING in /FunctionGroups/MachineFG/Startup
                            - Process_E RUNNING in /FunctionGroups/MachineFG/Startup

        5. Process_E terminates after a set time.

                    **Expected Result:**

                        * After 2 seconds Process_E self terminates. Execution Managemet sends to the socket the following process state update:
                            - Process_E TERMINATED in /FunctionGroups/MachineFG/Startup


        6. Testing SWS_EM_EXT_100152, SWS_EM_EXT_100156 and SWS_EM_EXT_100101 : PHMMock should initialize the ProcessDataBaseClient in order to retrieve data from the shared memory of Execution Management daemon.
                    **Expected Result:**
                        * ProcessDataBaseClient is constructed in memory.
                        * The two maps inside the ProcessDataBaseClient are filled with the data from the shared memory of Execution Management daemon.
                        * NOTE: The contents of the two maps are verified by the steps 5, 6, 7, 8, 9 ,10.

        7. Testing SWS_EM_EXT_100159 and SWS_EM_EXT_100106 : PHMMock should use the ProcessDataBaseClient in order to retrieve the id of the "/xaap/Processes/PHMMock" ARPath.
                    **Expected Result:**
                        * PHMMock gets a ara::core::Result, with a value, and no errors.
                        * PHMMock Result contains the id 2 for "/xaap/Processes/PHMMock" ARPath.

        8. Testing SWS_EM_EXT_100110 : PHMMock should use the ProcessDataBaseClient in order to try to retrieve the id of the "/xaap/Processes/process_B" ARPath.
                    **Expected Result:**
                        * PHMMock gets a ara::core::Result, with a value, and no errors.
                        * PHMMock Result contains the "-1" value because "/xaap/Processes/process_B" ARPath should not appear in the ProcessDataBase.

        9. PHMMock creates a ara::core::Vector<String> which contains all the ARPath of the FunctionGroupStates defined in the ARXML configuration.
                    **Expected Result:**
                        * ara::core::Vector<String> states is created and contains the following FunctionGroupStates ARPath
                            - /FunctionGroups/MachineFG/Shutdown
                            - /FunctionGroups/MachineFG/Startup
                            - /FunctionGroups/MachineFG/Restart
                            - /FunctionGroups/MachineFG/Off
                            - /FunctionGroups/MachineFG/Restart
                            - /FunctionGroups/DefaultFG/Off
                            - /FunctionGroups/DefaultFG/On
                            - /FunctionGroups/DefaultFG/Verify

        10. Testing SWS_EM_EXT_100157 and SWS_EM_EXT_100105 : PHMMock should use the ProcessDataBaseClient in order to retrieve the ids of the FunctionGroupStates ARPath from the ara::core::Vector<String>
                    **Expected Result:**
                        * PHMMock gets a ara::core::Vector<int16_t> with the correct ids of the ARPaths( /FunctionGroups/MachineFG/Startup will have id 6, /FunctionGroups/MachineFG/Shutdown will have id 3, /FunctionGroups/MachineFG/Off will have id 0, /FunctionGroups/MachineFG/Restart will have id 1, /FunctionGroups/DefaultFG/Off will have id 2, /FunctionGroups/DefaultFG/On will have id 4, /FunctionGroups/DefaultFG/Verify will have id 7).

        11. PHMMock creates a ara::core::Vector<String> which contains all the ARPath of the process names defined in the ARXML configuration.
                    **Expected Result:**
                    * ara::core::Vector<String> without errors, with names is created and contains the following processes ARPath
                            - /xaap/Processes/stm_daemon_mock
                            - /xaap/Processes/PHMMock
                            - /xaap/Processes/process_C
                            - /xaap/Processes/process_D
                            - /xaap/Processes/process_E

        12. Testing SWS_EM_EXT_100158 and SWS_EM_EXT_100106 : PHMMock should use the ProcessDataBaseClient in order to retrieve the ids of the processes ARPath from the ara::core::Result<ara::core::Vector<String>>
                    **Expected Result:**
                        * PHMMock gets a ara::core::Result<ara::core::Vector<int16_t>> without errors (xaap/Processes/PHMMock will have id 1, /xaap/Processes/stm_daemon_mock will have id 0, /xaap/Processes/process_C will have id 4, /xaap/Processes/process_D will have id 2, /xaap/Processes/process_E will have id 5).

        13. Testing SWS_EM_EXT_100161, SWS_EM_EXT_100107 and SWS_EM_EXT_100165: PHMMock should initialize the ProcessStateClient in order to have access to the socket created by Execution Management daemon.
                    **Expected Result:**
                        * ProcessStateClient is constructed in memory.
                        * PHMMock check if it has succsesfully connect to the socket created by Execution Management daemon.

        14. PHMMock creates a ara::core::Vector<exm::psc::PosixStruct> which contains some process state updates that we are expecting to get from Execution Management daemon through the socket.
                    **Expected Result:**
                    * ara::core::Vector<String> expectedUpdates is created and contains the following expected updates
                            - PHMMock INITIALIZING in /FunctionGroups/MachineFG/Startup
                            - stm_daemon_mock RUNNING in /FunctionGroups/MachineFG/Startup
                            - PHMMock RUNNING in /FunctionGroups/MachineFG/Startup
                            - process_C INITIALIZING in /FunctionGroups/DefaultFG/On
                            - process_D INITIALIZING in /FunctionGroups/MachineFG/Startup
                            - process_E INITIALIZING in /FunctionGroups/MachineFG/Startup
                            - process_C RUNNING in /FunctionGroups/DefaultFG/On
                            - process_D RUNNING in /FunctionGroups/MachineFG/Startup
                            - process_E RUNNING in /FunctionGroups/MachineFG/Startup
                            - process_C TERMINATING in /FunctionGroups/DefaultFG/On
                            - process_D TERMINATING in /FunctionGroups/MachineFG/Startup
                            - process_C TERMINATED in /FunctionGroups/DefaultFG/On
                            - process_D TERMINATED in /FunctionGroups/MachineFG/Startup
                            - process_E TERMINATED in /FunctionGroups/MachineFG/Startup
                        * NOTE: Execution Management daemon sends all the process state updates that are occuring until the end of the quality test through the socket, but because sometimes PHMMock doesn't have time to pull all the updates from the socket before getting the SIGTERM signal, the updates that we are getting when we are transitioning to the /FunctionGroups/MachineFG/Shutdown are not mandatory expected by PHMMock.

        15. Testing SWS_EM_EXT_100108 and SWS_EM_EXT_100109: stm_daemon_mock must request the DefaultFG::On via the StateClient API
                    **Expected Result:**
                        * process_C starts and is reporting kRunning to the Execution Management daemon
                        * Execution Management daemon sends to the socket the following process state update:
                            - process_C INITIALIZING in DefaultFG::On
                            - process_C RUNNING in DefaultFG::On

        16. Testing SWS_EM_EXT_100108 and SWS_EM_EXT_100109: stm_daemon_mock must request the /FunctionGroups/DefaultFG/Off via the StateClient API
                    **Expected Result:**
                        * process_C and process_D are stopped by the Execution Management daemon
                        * Execution Management daemon sends to the socket the following process state update:
                            - process_C TERMINATING in DefaultFG::On
                            - process_C TERMINATED in DefaultFG::On

        17. Testing SWS_EM_EXT_100168, SWS_EM_EXT_100110, SWS_EM_EXT_100108 and SWS_EM_EXT_100109: PHMMock should will pull any update that is present on the socket until it gets the SIGTERM signal from Execution Management daemon.
                    **Expected Result:**
                        * Expected process state updates that we are expecting to retrieve from the socket:
                            - PHMMock INITIALIZING in /FunctionGroups/MachineFG/Startup
                            - stm_daemon_mock RUNNING in /FunctionGroups/MachineFG/Startup
                            - PHMMock RUNNING in /FunctionGroups/MachineFG/Startup
                            - process_C INITIALIZING in /FunctionGroups/DefaultFG/On
                            - process_D INITIALIZING in /FunctionGroups/MachineFG/Startup
                            - process_E INITIALIZING in /FunctionGroups/MachineFG/Startup
                            - process_C RUNNING in /FunctionGroups/DefaultFG/On
                            - process_D RUNNING in /FunctionGroups/MachineFG/Startup
                            - process_E RUNNING in /FunctionGroups/MachineFG/Startup
                            - process_C TERMINATING in /FunctionGroups/DefaultFG/On
                            - process_D TERMINATING in /FunctionGroups/MachineFG/Startup
                            - process_C TERMINATED in /FunctionGroups/DefaultFG/On
                            - process_D TERMINATED in /FunctionGroups/MachineFG/Startup
                            - process_E TERMINATED in /FunctionGroups/MachineFG/Startup
                        * We should not get any update of the process_B state
                        * NOTE: PHMMock will pull process state updates also while stm_daemon_mock will request state transitions to
                          /FunctionGroups/DefaultFG/On and /FunctionGroups/DefaultFG/Off

        18. Testing SWS_EM_EXT_100110, SWS_EM_EXT_100108 and SWS_EM_EXT_100109: PHMMock checks if he got any update of process_B state from Execution Management daemon.
                    **Expected Result:**
                        * No update of process_B state was retrieved from the socket


        19. stm_daemon_mock must request the /FunctionGroups/MachineFG via the StateClient API

            **Expected Result:**

                * PHMMock, process_B and stm_daemon_mock itself are terminated by the Execution Management daemon.
                * During the termination  of the processes more PosixProcesses will be stored by Execution Management daemon for the TERMINATING and TERMINATED for stm-daemon_mock and PHMMock.
                * Since the correct communication of the library was tested using /FunctionGroups/MachineFG/Startup, /FunctionGroups/DefaultFG/On and /FunctionGroups/DefaultFG/Off, this step will no more tested.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090001_ExM_PHM_API_QT_report.xml
    :file:  _bt/_test_reports/bt_logs/090001_ExM_PHM_API_QT_report.xml
    :id: BT_090001_PHM_API_QT
    :auto_suites:
    :auto_cases:
