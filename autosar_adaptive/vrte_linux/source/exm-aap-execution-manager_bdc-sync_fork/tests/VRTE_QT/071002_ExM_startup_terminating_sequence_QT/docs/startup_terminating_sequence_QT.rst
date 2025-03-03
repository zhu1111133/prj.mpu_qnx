071002_ExM_startup_terminating_sequence_QT
==========================================

.. test_spec:: 071002_ExM_startup_terminating_sequence_QT
   :id: TS_BT_ExM_startup_terminating_sequence
   :status: accepted
   :tests: SWS_EM_01050, SWS_EM_01051, SWS_EM_01000, SWS_EM_02245,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    This test checks the behavior of starting and terminating processes with dependency during a function group state transition.

    **Selected Test Case Elicitation Methods**
        - Requirements-based Test Definition

    **Pre-conditions**

        **Configuration:**

            **Base configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/generic_platform/generic_platform_case.rst
                    ../../common_models/dummy_ExMConfig.rst

            **Additional configuration**

                - additional Processes
                    - process_B

                - additional mappings:
                    - process_B
                        - DefaultFG::On
                        - Dependency:: Process_A Running
                            - Note: this configuration shall test [SWS_EM_01050, SWS_EM_01051, SWS_EM_01000, SWS_EM_02245]

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - after process_A is started, it sleeps for a bit time before reporting kRunning.
                        - Note: this is to check that process_B is not started early due to dependency.
                    - after sleeping, process_A checks that the file "process_B_running.txt" doesn't exist.
                    - process_A deploys the file "process_A_running.txt" after reporting kRunning.
                - process_A shall implement graceful termination by catching the SIGTERM signal.
                    - after catching the SIGTERM signal, process_A sleeps for a bit time.
                        - Note: this is usually not required, but allows for processing delays in file deployment.
                    - process_A checks that the file "process_B_terminating.txt" exists after SIGTERM is received.
                    - process_A deploys the file "process_A_terminating.txt" after SIGTERM is received.

            - process_B business logic
                - after process_B is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - after process_B is started, it sleeps for a bit time before reporting kRunning.
                        - Note: this is to wait for processing of process_A. it is also for processing commonality with process_A.
                    - after sleeping, process_B checks that the file "process_A_running.txt" exist.
                    - process_B deploys the file "process_B_running.txt" after reporting kRunning.
                - process_B shall implement graceful termination by catching the SIGTERM signal.
                    - after catching the SIGTERM signal, process_B sleeps for a bit time.
                        - Note: this is to check that process_A is not terminated early due to dependency.
                    - process_B checks that the file "process_A_terminating.txt" doesn't exist after sleeping.
                    - process_B deploys the file "process_B_terminating.txt" after sleeping.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after started and sending the kRunning to the Execution Management it shall request the state transition DefaultFG::On via the StateClient API.
                - after request the state transition to DefaultFG::On it shall request the state transition DefaultFG::Off via the StateClient API.
                - the stm_daemon_mock shall wait until all other tests are performed and then request MachineFG::Shutdown via the StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A and process_B, by state transition request to DefaultFG::On.
        Since process_B has a dependency on process_A, process_B will start after process_A has started.
        The Execution Management daemon shall stop the process_A and process_B, by state transition request to DefaultFG::Off.
        Having startup dependency reverses the order on exit, so process_A terminates after process_B has terminated.
        Each processes deploys a file on startup and termination. Confirm that the start/stop order is correct by checking whether the file exists.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the MachineFG::Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that MachineFG::Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_01050, SWS_EM_01000, SWS_EM_02245: stm_daemon_mock requests the state transition to DefaultFG::On via the StateClient API, and process_A shall be started.

            **Expected Result:**

                * Process_A verifies that the process_B_running.txt does not exist.
                * Process_A verifies that the process_A_running.txt exists after deployed.

        4. Testing SWS_EM_01050, SWS_EM_01000, SWS_EM_02245: process_B shall be started and functionGroupState should be reached successfully.

            **Expected Result:**

                * Process_B verifies that the process_A_running.txt exists.
                * Process_B verifies that the process_B_running.txt exists after deployed.
                * The return value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that state transition to DefaultFG::On is successful in EXM log.

        5. Testing SWS_EM_01051, SWS_EM_01000: stm_daemon_mock requests the state transition to DefaultFG::Off via the StateClient API, which should terminate process_B.

            **Expected Result:**

                * Process_B verifies that the process_A_terminating.txt does not exist.

        6. Testing SWS_EM_01051, SWS_EM_01000: process_A should terminate and functionGroupState should be reached successfully.

            **Expected Result:**

                * Process_A verifies that the process_B_terminating.txt exists.
                * stm_daemon_mock verifies that the process_A_terminating.txt and process_B_terminating.txt exist after deployed.
                * The return value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that state transition to DefaultFG::Off is successful in EXM log.

        7. stm_daemon_mock must request the state transition to MachineFG::Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 071002_ExM_startup_terminating_sequence_QT_report.xml
    :file: _test_reports/_bt_reports/071002_ExM_startup_terminating_sequence_QT_report.xml
    :id: BT_071002_startup_terminating_sequence_QT
    :auto_suites:
    :auto_cases: