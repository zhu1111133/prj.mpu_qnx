090006_ExM_CleanProcessDatabase_QT
==================================

.. test_spec:: 090006_ExM_CleanProcessDatabase_QT
   :id: TS_BT_ExM_CleanProcessDatabase_QT
   :status: accepted
   :tests: SWS_EM_EXT_100104, SWS_EM_EXT_181286, SWS_EM_EXT_100001, SWS_EM_EXT_100003, SWS_EM_EXT_100004,
           SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, SB_LIB_XAAP-PSC, PUB_ARA_EXM_UCMTRIGGER, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall verify if Execution Manager is cleaning the ProcessDataBase and creating a new one when it's loading a new configuration.
    To achieve the loading of the new configuration we will use the UCM trigger.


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

        **Configurations:**

            **Configuration 1**

                **Base configuration**
                    .. toctree::
                        :maxdepth: 1

                        ../../common_models/minimal_platform/minimal_platform_case.rst
                        ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

                **Additional configuration**

                        - aditional Processes
                            - PHMMock

                        - PHMMock
                            - process_A configuration was used from the minimal platform and we just renamed "process_A" to "PHMMock"
                            - FUNCTION-CLUSTER-AFFILIATION set to PLATFORM_HEALTH_MANAGEMENT


                    .. uml:: diagrams/first/deployment/minimal_platform.puml
                    .. uml:: diagrams/first/state/minimal_platform.puml

            **Configuration 2**

                **Base configuration**
                    .. toctree::
                        :maxdepth: 1

                        ../../common_models/generic_platform/generic_platform_case.rst
                        ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

                **Additional configuration**

                        - aditional Processes
                            - PHMMock
                            - process_B

                        - additional mappings:
                            - process_B
                                - /FunctionGroups/DefaultFG/On

                        - PHMMock
                            - process_A configuration was used from the minimal platform and we just renamed "process_A" to "PHMMock"
                            - FUNCTION-CLUSTER-AFFILIATION set to PLATFORM_HEALTH_MANAGEMENT

                        - process_B
                            - reporting process
                            - non-self terminating process
                            - enter and exit timeout : 10000 ms
                            - RoundRobin, prio 1


                    .. uml:: diagrams/second/deployment/deployment.puml
                    .. uml:: diagrams/second/state/state_machines.puml

        **Business logic for applications**

            - stm_daemon_mock business logic
                - after stm-daemon_mock is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - stm_daemon_mock should wait until all other tests are performed and then request /FunctionGroups/MachineFG via the StateClient API.
                - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.
                - IMPORTANT:
                    - this will asure that Execution Management transitions to /FunctionGroups/MachineFG. The positive result of the transition
                        assures that the Checker will kill Execution Management and finish the QT successfully.


            - PHMMock business logic
                - after PHMMock is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - PHMMock is initializing the ProcessDataBaseClient class
                - PHMMock is verifying the the content of the ProcessDataBase created and shared by Execution Management
                - PHMMock is waiting until Execution Manager is reloading the configuration
                    - NOTES:
                        - Execution Manager will reload its configuration when it will received the UCM trigger
                        - When the reloading is happening, Execution Management should also clean the existing ProcessDataBase and populate it again with the ARPaths of the new configuration
                - PHMMock is verifying again the content of the ProcessDataBase shared by Execution Management
                    - NOTE: On the second verification the content of the ProcessDataBase should be updated with ARPaths from the new configuration that Execution Manager has loaded
                - PHMMock shall implement graceful termination by catching the SIGTERM signal.

            - process_A business logic
                - after process_A is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A should delete the Execution Manager configuration and put a new one instead
                - process_A should trigger the UcmTrigger
                    - NOTE: This trigger should make Execution Manager to reload its configuration
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - process_B business logic
                - after process_B is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_B shall implement graceful termination by catching the SIGTERM signal.


    **Test Case Design**

        Execution Management spawns the PHMMock and process_A.
        Process_A will change the first configuration with the second configuration of the Execution Management and trigger the UcmTrigger.
        PHMMock will verify the ProcessDataBase two times:

            - first time the ProcessDataBase should contain ARPaths from the first configuration
            - second time the ProcessDataBase should contain ARPaths from the second configuration


    **Test Steps**


        1. Execution Management daemon is started. It parses the configuration, it creates the ProcessDataBase in shared memory and the /FunctionGroups/MachineFG/Startup state transition is started.

            **Expected Result:**

                * Execution Management daemon creates in the shared memory the ProcessDataBase which will contain ARPath of the Function Group States and processes definde in the first configuration and the ids that Execution Management daemon asign to the ARPaths.
                * The Execution Management daemon spawns/starts PHMMock, stm_daemon_mock and process_A.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * Test that no error value returned to stm_daemon_mock returned via ExecutionClient API.

        3. PHMMock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from PHMMock.
                * Test that no error value returned to PHMMock returned via ExecutionClient API.

        4. PHMMock should initialize the ProcessDataBaseClient in order to retrieve data from the shared memory of Execution Management daemon.
                    **Expected Result:**
                        * ProcessDataBaseClient is constructed in memory.

        5. PHMMock creates a ara::core::Vector<String> which contains all the ARPath of the FunctionGroupStates defined in the first ARXML configuration.

            **Expected Result:**

                * ara::core::Vector<String> states is created and contains the following FunctionGroupStates ARPath
                    * /FunctionGroups/MachineFG/Shutdown
                    * /FunctionGroups/MachineFG/Startup
                    * /FunctionGroups/MachineFG/Restart
                    * /FunctionGroups/MachineFG/Off
                    * /FunctionGroups/MachineFG/Restart

        6. Testing SWS_EM_EXT_100104: PHMMock should use the ProcessDataBaseClient in order to check if the ids of the FunctionGroupStates ARPath are present in the ProcessDataBase

            **Expected Result:**

                * PHMMock gets a ara::core::Vector<int16_t> with the correct ids of the ARPaths(this means that no negative values are found in the vector).

        7. PHMMock creates a ara::core::Vector<String> which contains all the ARPath of the process names defined in the first the ARXML configuration.

            **Expected Result:**

                * ara::core::Vector<String> names is created and contains the following processes ARPath

                    * /xaap/Processes/stm_daemon_mock
                    * /xaap/Processes/PHMMock
                    * /xaap/Processes/process_A

        8. Testing SWS_EM_EXT_100104: PHMMock should use the ProcessDataBaseClient in order to check if the ids of the processes ARPath are present in the ProcessDataBase

            **Expected Result:**

                * PHMMock gets a ara::core::Vector<int16_t> with the correct ids of the ARPath(this means that no negative values are found in the vector).

        9. process_A reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from process_A.
                * Test that no error value returned to process_A returned via ExecutionClient API.

        10. process_A should delete the current Execution Management configuration and put a new one instead

            **Expected Result:**

                * First configuration get's replaced by the second configuration

        11. process_A should initialize the EXM_Client from UCM

            **Expected Result:**

                * EXM_Client is initialized

        12. process_A is using the EXM_Client to send a UcmTrigger request to the Execution Management

            **Expected Result:**

                * Execution Management should receive the UcmTrigger request


        13. Testing SWS_EM_EXT_100001, SWS_EM_EXT_100104, SWS_EM_EXT_181286, SWS_EM_EXT_100003: Execution Management should perform a reload of its configuration when he receives the the UcmTrigger request from process_A

            **Expected Result:**

                * log "UCM IPC event arrived in callback" is generated by Execution Management
                * log "ConfigLoader::ConfigureFuncGroups - Checking for function groups that have to be removed after reloading the configuration" is generated by Execution Management
                * log "ConfigLoader::ConfigureProcesses - Checking for processes that have to be removed after reloading the configuration" is generated by Execution Management
                * Execution Management loads the new configuration
                * ProcessDataBase is cleaned and build up again with the data from the new configuration

        14. Testing SWS_EM_EXT_100004: Execution Management shall return a value, regardless of the result, to the UCM request of process_A

            **Expected Result:**

                * process_A receives a value from the Execution Management after doing the request

        15. PHMMock should initialize again the ProcessDataBase, in order to get the updated version from Execution Management

            **Expected Result:**

                * PHMMock creates again on their side the ProcessDataBase with the updated version from Execution Management.

        16. PHMMock should push in the vector from the step 5 the new FunctionGroupStates ARPath from the second configuration

            **Expected Result:**

                * ara::core::Vector<String> states is updated and contains the following FunctionGroupStates ARPath
                    * /FunctionGroups/MachineFG/Shutdown
                    * /FunctionGroups/MachineFG/Startup
                    * /FunctionGroups/MachineFG/Restart
                    * /FunctionGroups/MachineFG/Off
                    * /FunctionGroups/MachineFG/Restart
                    * /FunctionGroups/DefaultFG/Off
                    * /FunctionGroups/DefaultFG/On
                    * /FunctionGroups/DefaultFG/Verify

        17. Testing SWS_EM_EXT_100104, SWS_EM_EXT_100003: PHMMock should use again the ProcessDataBaseClient in order to check if the ids of the FunctionGroupStates ARPath are present in the ProcessDataBase

            **Expected Result:**

                * PHMMock gets a ara::core::Vector<int16_t> with the correct ids of the ARPaths(this means that no negative values are found in the vector).

        18. PHMMock should push in the vector from the step 7 the new processes ARPath from the second configuration

            **Expected Result:**

                * ara::core::Vector<String> names is created and contains the following processes ARPath

                    * /xaap/Processes/stm_daemon_mock
                    * /xaap/Processes/PHMMock
                    * /xaap/Processes/process_A
                    * /xaap/Processes/process_B

        19. Testing SWS_EM_EXT_100104, SWS_EM_EXT_100003: PHMMock should use again the ProcessDataBaseClient in order to check if the ids of the processes ARPath are present in the ProcessDataBase

            **Expected Result:**

                * PHMMock gets a ara::core::Vector<int16_t> with the correct ids of the ARPath(this means that no negative values are found in the vector).

        20. stm_daemon_mock must request the /FunctionGroups/MachineFG via the StateClient API

            **Expected Result:**

                * PHMMock, process_A and stm_daemon_mock itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090006_ExM_CleanProcessDatabase_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090006_ExM_CleanProcessDatabase_QT_report.xml
    :id: BT_090006_CleanProcessDatabase_QT
    :auto_suites:
    :auto_cases: