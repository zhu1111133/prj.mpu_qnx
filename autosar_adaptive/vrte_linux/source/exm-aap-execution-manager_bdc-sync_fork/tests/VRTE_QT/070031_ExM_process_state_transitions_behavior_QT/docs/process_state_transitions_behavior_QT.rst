070031_ExM_process_state_transitions_behavior_QT
================================================

.. test_spec:: 070031_ExM_process_state_transitions_behavior_QT
   :id: TS_BT_process_state_transitions_behavior_QT
   :status: accepted
   :tests: SWS_EM_01060, SWS_EM_02251, SWS_EM_01066,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    This test checks the process start and stop behavior in the state transition of the Function Group.
    Also, for processes with multiple different StartupConfigs set, check the process restart behavior due to the state transition of the Function Group.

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
                        - StateDependentStartupConfig(1)
                            - DefaultFG::On
                            - StartupConfig1
                                - Argument = "1st"
                        - StateDependentStartupConfig(2)
                            - DefaultFG::Verify
                            - StartupConfig2
                                - Argument = "2nd"
                        - Note: this configuration shall test [SWS_EM_02251]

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
                    - process_A deploys the file "process_A_running.txt" after reporting kRunning.
                - process_A shall implement graceful termination by catching the SIGTERM signal.
                    - deployment of file "process_A_terminating.txt" after SIGTERM is received.

            - process_B business logic
                - after process_B is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_B deploys the file "process_B_running_1st.txt" after reporting kRunning if the argument set in StartupConfig is "1st".
                    - process_B deploys the file "process_B_running_2nd.txt" after reporting kRunning if the argument set in StartupConfig is "2nd".
                - process_B shall implement graceful termination by catching the SIGTERM signal.
                    - deployment of file "process_B_terminating_1st.txt" after SIGTERM is reveived if the argument set in StartupConfig is "1st".
                    - deployment of file "process_B_terminating_2nd.txt" after SIGTERM is reveived if the argument set in StartupConfig is "2nd".

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after started and sending the kRunning to the Execution Management it shall request the state transition DefaultFG::On via the StateClient API.
                    - Verify existence of file "process_A_running.txt" and "process_B_running_1st.txt".
                - after request the state transition to DefaultFG::On it shall request the state transition DefaultFG::Verify via the StateClient API.
                    - Verify existence of file "process_B_terminating_1st.txt" and "process_B_running_2nd.txt".
                - after request the state transition to DefaultFG::Verify it shall request the state transition DefaultFG::Off via the StateClient API.
                    - Verify existence of file "process_A_terminating.txt" and "process_B_terminating_2nd.txt".
                - the stm_daemon_mock shall wait until all other tests are performed and then request MachineFG::Shutdown via the StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A and process_B, by state transition request to DefaultFG::On.
        The Execution Management daemon shall stop the process_B, by state transition request to DefaultFG::Verify.
        However, process_B restarts because it is required in DefaultFG::Verify, but with a different StartupConfig".
        The Execution Management daemon shall stop the process_A and process_B, by state transition request to DefaultFG::Off.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the MachineFG::Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns and starts stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that MachineFG::Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_01066: stm_daemon_mock requests the DefaultFG::On via the StateClient API.

            **Expected Result:**

                * process_A and process_B shall be started.
                * Verify existence of file: "process_A_running.txt" and "process_B_running_1st.txt".

        4. Testing SWS_EM_02251: stm_daemon_mock requests the DefaultFG::Verify via the StateClient API.

            **Expected Result:**

                * process_B shall be stoped and restarted.
                * Verify existence of file: "process_B_terminating_1st.txt" and "process_B_running_2nd.txt".
                * Verify doesn't existence of file: "process_A_terminating.txt".

        5. Testing SWS_EM_01060: stm_daemon_mock requests the DefaultFG::Off via the StateClient API.

            **Expected Result:**

                * process_A and process_B shall be stoped.
                * Verify existence of file: "process_A_terminating.txt" and "process_B_terminating_2nd.txt".

        6. stm_daemon_mock must request the state transition to MachineFG::Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself is terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070031_ExM_process_state_transitions_behavior_QT_report.xml
    :file: _test_reports/_bt_reports/070031_ExM_process_state_transitions_behavior_QT_report.xml
    :id: BT_070031_process_state_transitions_behavior
    :auto_suites:
    :auto_cases: