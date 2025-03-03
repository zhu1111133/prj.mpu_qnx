070032_ExM_termination_timeout_QT
=================================

.. test_spec:: 070032_ExM_termination_timeout_QT
   :id: TS_BT_termination_timeout
   :status: accepted
   :tests: SWS_EM_01065, SWS_EM_02255, SWS_EM_02258,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    This test checks the Execution Management timeout monitoring behavior on process shutdown.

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

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter timeout : 10000 ms
                    - exit timeout : 2000 ms
                      - Note: this configuration shall test [SWS_EM_01065]
                    - RoundRobin, prio 1

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after catching the SIGTERM signal, process_B waits 3 seconds for a forced termination from the Execution Management.
                    - process_B deploys the file "process_B_SIGTERM.txt" after catching the SIGTERM signal.
                    - IMPORTANT: When the Execution Management detects a termination timeout for process_B, it forcibly terminates process_B(SWS_EM_02255 is tested).

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to DefaultFG::On via StateClient API to start process_A and process_B.
                    - Monitor the files in "/proc" to verify that posix process "process_A" and "process_B" are running.
                    - NOTE: the file structure to be checked differs depending on the platform.
                        - Linux: "/proc/(pid)/status"
                        - QNX: "/proc/(pid)/exefile"
                - the stm_daemon_mock requests the state transition to DefaultFG::Off via StateClient API to terminate process_A and process_B.
                - after state transition request to DefaultFG::Off, stm_daemon_mock waits until process_B receives SIGTERM signal.
                - when process_B receives SIGTERM, stm_daemon_mock waits 5 seconds for process_B to be forcibly terminated by the Execution Management.
                    - to check whether process_B received the SIGTERM signal, verify the existence of the file "process_B_SIGTERM.txt".
                    - verify that posix process "process_A" does no longer exists.
                    - verify that posix process "process_B" is still running.
                - after 2 seconds wait, stm_daemon_mock checks that process_B is forcibly terminated(SWS_EM_01065 is tested).
                    - verify that posix process "process_B" does no longer exists.
                - the stm_daemon_mock requests the state transition to MachineFG::Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.


    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A and process_B, by state transition request to DefaultFG::On.
        The Execution Management daemon shall shutdown process_A and process_B, by state transition request to DefaultFG::Off.
        At the state transition of Function Group, process_A and process_B catch the SIGTERM signal from the Execution Management and terminate own processes.
        However, after catch the SIGTERM signal, process_B is forcibly terminated by the Execution Management, because the process_B expires the exit timeout value set in the configuration.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the MachineFG::Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that MachineFG::Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to DefaultFG::On via the StateClient API, and therefore the process_A and process_B are started.

            **Expected Result:**

                * Verify that posix process "process_A" running.
                * Verify that posix process "process_B" running.
                * Verify that the current state is DefaultFG::On in EXM log.

        4. Testing SWS_EM_01065: stm_daemon_mock requests the state transition to DefaultFG::Off via the StateClient API, and therefore the process_A and process_B are stopped.

            **Expected Result:**

                * Verify existence of file: "process_B_SIGTERM.txt.
                    * "process_B_SIGTERM.txt" is deployed when process_B receives the SIGTERM signal.
                * Verify that posix process "process_A" does no longer exists.
                * Verify that posix process "process_B" is still running.

                .. note::
                    process_B does not terminate immediately because it waits for forced termination from the Execution Management.
                    Wait until process_B receives SIGTERM, for verify the Execution Management exit timer timeout behavior.

        5. Testing SWS_EM_01065, SWS_EM_02255, SWS_EM_02258: after 2 seconds wait, stm_daemon_mock checks that process_B is forcibly terminated.

            **Expected Result:**

                * Verify that posix process "process_B" does no longer exists.
                * Verify that the current state is DefaultFG::Off in EXM log.
                * Verify that the process_B termination timeout detection in EXM log.

        6. stm_daemon_mock must request the state transition to MachineFG::Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.


    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070032_ExM_termination_timeout_QT_report.xml
    :file: _test_reports/_bt_reports/070032_ExM_termination_timeout_QT_report.xml
    :id: BT_070032_termination_timeout_QT
    :auto_suites:
    :auto_cases: