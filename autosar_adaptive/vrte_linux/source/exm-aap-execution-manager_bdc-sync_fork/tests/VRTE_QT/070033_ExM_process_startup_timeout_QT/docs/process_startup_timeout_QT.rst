070033_ExM_process_startup_timeout_QT
=====================================

.. test_spec:: 070033_ExM_process_startup_timeout_QT
   :id: TS_BT_process_startup_timeout
   :status: accepted
   :tests: SWS_EM_02259, SWS_EM_02543,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    This test checks the process startup timeout behavior when a process is spawned from the Execution Management.

    **Selected Test Case Elicitation Methods**
        - Requirements-based Test Definition
        - Interface Tests

    **Pre-conditions**

        **Configuration:**

            **Base configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/generic_platform/generic_platform_case.rst
                    ../../common_models/dummy_ExMConfig.rst

            **Additional configuration**
                - process_A
                    - enter timeout :  1000 ms
                        - Note: Base configuration setting is 10000ms. this configuration shall test [SWS_EM_02259]

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it wait for more than 1 second before reporting kRunning.
                    - NOTE: By not allowing process_A to return kRunning, process startup timeout will occur beyond the enter timeout value.
                - after more than 1 second wait, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_A deploys the file "process_A_running.txt" after reporting kRunning.
                - process_A shall implement graceful termination by catching the SIGTERM signal.
                - IMPORTANT:
                    - When the Execution Management detects a startup timeout for process_A, it forcibly terminate process_A.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to DefaultFG::On via StateClient API to start process_A.
                    - the return value from the StateClient API is kFailed.
                        - NOTE:The state transition to DefaultFG::On fails because process_A startup times out.
                - after state transition failed, stm_daemon_mock checks for ExecutionError via the StateClient API.
                    - the ExecutionError value is 1.
                - after 2 seconds, check if the file "process_A_running.txt" doesn't exists
                - the stm_daemon_mock requests the state transition to DefaultFG::Off via StateClient API.
                - the stm_daemon_mock requests the state transition to MachineFG::Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A, by state transition request to DefaultFG::On.

        However, the Execution Management detects start-up timeout of process_A and forcibly terminate process_A.

        The stm_daemon shall verify the function group state transition and state transition errors using StateClient API.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the MachineFG::Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns and starts stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that MachineFG::Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_02259: stm_daemon_mock requests the state transition to DefaultFG::On via the StateClient API, and therefore the process_A is started.

            **Expected Result:**

                * Verify that the Execution Management detects start-up timeout of process_A and forcibly terminate process_A in ExM log.
                * The return value from ara::exec::StateClient::SetState is kFailed.
                * Verify that the DefaultFG is now in an "Undefined Function Group State" in EXM log.
                * Verify that the process_A_running.txt does not exist.

        4. Testing SWS_EM_02259, SWS_EM_02543: stm_daemon_mock requests to get a ExecutionError via the StateClient API.

            **Expected Result:**

                * The ExecutionError error value is 1(default value).

        5. stm_daemon_mock requests the state transition to DefaultFG::Off via the StateClient API.

            **Expected Result:**

                * State transition to DefaultFG::Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        6. stm_daemon_mock must request the state transition to MachineFG::Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock is terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070033_ExM_process_startup_timeout_QT_report.xml
    :file: _test_reports/_bt_reports/070033_ExM_process_startup_timeout_QT_report.xml
    :id: BT_070033_process_startup_timeout_QT
    :auto_suites:
    :auto_cases: