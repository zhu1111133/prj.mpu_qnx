070064_ExM_stm_SWS_EM_02314_QT
==============================

.. test_spec:: 070064_ExM_stm_SWS_EM_02314_QT
   :id: TS_BT_ExM_stm_SWS_EM_02314
   :status: accepted
   :tests: SWS_EM_02314,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    This test checks the behavior of state transitions when an unexpected termination occurs during process termination.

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
                        - DefaultFG::Verify
                    - process_A
                        - DefaultFG::On
                            - Note: Remove DefaultFG::Verify from Basis configuration for verification of [SWS_EM_02314]
                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A catches the SIGTERM signal, terminate with EXIT_FAILURE.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                     - process_B deploys the file "process_B_running.txt" after reporting kRunning.
                - process_B shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to DefaultFG::On via StateClient API to start process_A.
                - after the process_A is started and the tests are performed stm_daemon_mock requests the state transition to DefaultFG::Verify via the StateClient API.
                    - Process A terminates with unexpected termination.
                    - Process B does not rely on the abnormal termination of process A, so it starts normally.
                - the stm_daemon_mock requests the state transition to DefaultFG::Off via StateClient API.
                - the stm_daemon_mock requests the state transition to MachineFG::Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A, by state transition request to DefaultFG::On.
        Execution Management daemon shall transition to DefaultFG::Verify,process_A stops with unexpected termination. which happens after receiving the SIGTERM.
        The Execution Management daemon shall spawn and start the process_B, by state transition request to DefaultFG::Verify.
        The state transition to DefaultFG::Verify complete successfully.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the MachineFG::Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that MachineFG::Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to DefaultFG::On via the StateClient API, and therefore the process_A is started.

            **Expected Result:**
                * The return value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that the current state is DefaultFG::On in EXM log.

        4. Testing SWS_EM_02314: stm_daemon_mock requests the state transition to DefaultFG::Verify via the StateClient API, and therefore the process_B is started.

            **Expected Result:**

                * The return value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that process_A is stopped with unexpected termination.
                * Verify that the process_B_running.txt exists
                * Verify that the current state is DefaultFG::Verify in EXM log.

        5. stm_daemon_mock requests the state transition to DefaultFG::Off via the StateClient API.

            **Expected Result:**

                * The return value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that the current state is DefaultFG::Off in EXM log.

        6. stm_daemon_mock must request the state transition to MachineFG::Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070064_ExM_stm_SWS_EM_02314_QT_report.xml
    :file: _test_reports/_bt_reports/070064_ExM_stm_SWS_EM_02314_QT_report.xml
    :id: BT_070064_stm_SWS_EM_02314_QT
    :auto_suites:
    :auto_cases: