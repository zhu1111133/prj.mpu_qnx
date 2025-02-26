090002_ExM_PHM_API_overflow_QT
==============================

.. test_spec:: 090002_ExM_PHM_API_overflow_QT
   :id: TS_BT_ExM_PHM_API_overflow_QT
   :status: accepted
   :tests:  SWS_EM_EXT_100168,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, SB_LIB_XAAP-PSC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall verify if PHM will actually know if a overflow occured on the socket of ProcessStateClient.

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

                - aditional Processes
                    - process_B
                    - process_[C-J]
                - additional mappings:
                    - process_B
                        - /FunctionGroups/MachineFG/Startup
                    - process_[C-J]
                        - /FunctionGroups/DefaultFG/On

                - process_B
                    - non-reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

                - process_[C-J]
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

                .. uml:: diagrams/deployment/deployment.puml
                .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - stm_daemon_mock business logic
                - after started and sending the kRunning
                - stm_daemon_mock should request multiple state transitions to /FunctionGroups/DefaultFG/On state and /FunctionGroups/DefaultFG/Off via the StateClient API.
                    - this will assure that Execution Management daemon will push process state updates until it overflows
                - stm_daemon_mock should wait until all other tests are performed and then request /FunctionGroups/MachineFG via the StateClient API.
                - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.
                - IMPORTANT:
                    - this will assure that Execution Management transitions to /FunctionGroups/MachineFG. The positive result of the transition
                        assures that the Checker will kill Execution Management and finish the QT successfully.


            - PHMMock business logic
                - after PHMMock is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - PHMMock is initializing the ProcessStateClient class
                - PHMMock is checking if overflow occured on the socket created by Execution Management daemon
                - PHMMock shall implement graceful termination by catching the SIGTERM signal.


    **Test Case Design**

        The Execution Management daemon shall spawn and start the processes that are defined in the /FunctionGroups/MachineFG/Startup state.
        stm_daemon_mock should do multiple request multiple state tranzitions to /FunctionGroups/DefaultFG/On state and /FunctionGroups/DefaultFG/Off state. This will make the Execution Management to push process state updates on the socket until it overflows it.
        PHMMock should check if an overflow occured on the socket

    **Test Steps**


        1. Execution Management is starting transitioning to /FunctionGroups/MachineFG/Startup and also initializing the socket of the ProcessStateNotifier.

             **Expected Result:**
                * The Execution Management daemon initialize the socket of the ProcessStateNotifier.
                * The Execution Management daemon spawns/starts PHMMock, stm_daemon_mock and process_B.
                * The Execution Management sends the first process state updates on the socket.
                * NOTE: We will not get process state updates for process_B because is a non-reporting process.


        2. PHMMock reports kRunning to the Execution Management daemon.

                    **Expected Result:**

                        * The Execution Management daemon receives the kRunning from PHMMock.
                        * Test that no error value returned to PHMMock returned via ExecutionClient API.

        3. stm_daemon_mock reports kRunning to the Execution Management daemon.

                    **Expected Result:**

                        * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                        * Test that no error value returned to stm_daemon_mock returned via ExecutionClient API.

        4. stm_daemon_mock must request multiple state transitions to /FunctionGroups/DefaultFG/On state and /FunctionGroups/DefaultFG/On state  via the StateClient API
                    **Expected Result:**
                        * stm_daemon_mock will request for multiple times the state transition to /FunctionGroups/DefaultFG/On state and /FunctionGroups/DefaultFG/On
                        * process_[C-J] will start and report kRunning to the Execution Management daemon and then they will be stopped
                        * Execution Management daemon will send multiple process state updates of the process_[C-J] on the socket until it overflows


        5. Testing SWS_EM_EXT_100168: PHMMock checks if overflow occurred on the socket.
                    **Expected Result:**
                        * The return value will be "true" which means that overflow occurred on the ProcessStateClient socket

        5. Testing SWS_EM_EXT_100168: Checker should check if an error log was generated when Execution Management daemon was trying to push process state updates on the socket.
                    **Expected Result:**
                        * Checker finds the following log generated by Execution Management daemon : "Failed to queue posix process"


        6. stm_daemon_mock must request the /FunctionGroups/MachineFG via the StateClient API

            **Expected Result:**

                * PHMMock, process_B and stm_daemon_mock itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090002_ExM_PHM_API_overflow_QT_report.xml
    :file:  _bt/_test_reports/bt_logs/090002_ExM_PHM_API_overflow_QT_report.xml
    :id: BT_090002_PHM_API_overflow_QT
    :auto_suites:
    :auto_cases: