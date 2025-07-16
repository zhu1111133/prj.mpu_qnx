070031_ExM_process_state_transitions_behavior_QT
================================================

.. test_spec:: 070031_ExM_process_state_transitions_behavior_QT
   :id: TS_BT_process_state_transitions_behavior_QT
   :status: accepted
   :tests: SWS_EM_01060, SWS_EM_02251, SWS_EM_01066, SWS_EM_EXT_239968, TPS_MANI_01334,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based, test_boundary

    This test checks the process start and stop behavior in the state transition of the Function Group.
    Also, for processes with multiple different StartupConfigs set, check the process restart behavior due to the state transition of the Function Group.
    This test also checks the process can spawn up when the number of startup configuration is maximum respectively.

    **Test Environment**
        The script `bt_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `bt_run.py` to handle test execution.
        The build artifacts are the test executables and various dynamic and static libraries and generated files from ARXML.
        The target image for Binary tests downloads the required libralies form conan pacakge.

    **Test Preparation**
        The Binary Tests are run via the script `bt_run.py`. The tests are built and copied over to the QEMU machine.
        Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
        The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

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

                - additional Processes
                    - process_B

                - additional mappings:
                    - process_B
                        - StateDependentStartupConfig(1)
                            - /FunctionGroups/DefaultFG/On
                            - StartupConfig1
                                - Argument = "1st"
                        - StateDependentStartupConfig(2)
                            - /FunctionGroups/DefaultFG/Verify
                            - StartupConfig2
                                - Argument = "2nd"
                        - StateDependentStartupConfig(3)
                            - /FunctionGroups/DefaultFG/Verify2
                            - StartupConfig3
                                - Argument = "3rd"
                        - StateDependentStartupConfig(4)
                            - /FunctionGroups/DefaultFG/Verify3
                            - StartupConfig4
                                - Argument = "4th"
                        - StateDependentStartupConfig(5)
                            - /FunctionGroups/DefaultFG/Verify4
                            - StartupConfig5
                                - Argument = "5th"
                        - StateDependentStartupConfig(6)
                            - /FunctionGroups/DefaultFG/Verify5
                            - StartupConfig6
                                - Argument = "6th"
                        - StateDependentStartupConfig(7)
                            - /FunctionGroups/DefaultFG/Verify6
                            - StartupConfig7
                                - Argument = "7th"
                        - StateDependentStartupConfig(8)
                            - /FunctionGroups/DefaultFG/Verify7
                            - StartupConfig8
                                - Argument = "8th"
                        - StateDependentStartupConfig(9)
                            - /FunctionGroups/DefaultFG/Verify8
                            - StartupConfig9
                                - Argument = "9th"
                        - StateDependentStartupConfig(10)
                            - /FunctionGroups/DefaultFG/Verify9
                            - StartupConfig10
                                - Argument = "10th"
                        - Note: this configuration shall test [SWS_EM_02251] and [SWS_EM_EXT_239968]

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
                    - process_B deploys the file "process_B_running_3rd.txt" after reporting kRunning if the argument set in StartupConfig is "3rd".
                    - process_B deploys the file "process_B_running_4th.txt" after reporting kRunning if the argument set in StartupConfig is "4th".
                    - process_B deploys the file "process_B_running_5th.txt" after reporting kRunning if the argument set in StartupConfig is "5th".
                    - process_B deploys the file "process_B_running_6th.txt" after reporting kRunning if the argument set in StartupConfig is "6th".
                    - process_B deploys the file "process_B_running_7th.txt" after reporting kRunning if the argument set in StartupConfig is "7th".
                    - process_B deploys the file "process_B_running_8th.txt" after reporting kRunning if the argument set in StartupConfig is "8th".
                    - process_B deploys the file "process_B_running_9th.txt" after reporting kRunning if the argument set in StartupConfig is "9th".
                    - process_B deploys the file "process_B_running_10th.txt" after reporting kRunning if the argument set in StartupConfig is "10th".
                - process_B shall implement graceful termination by catching the SIGTERM signal.
                    - deployment of file "process_B_terminating_1st.txt" after SIGTERM is reveived if the argument set in StartupConfig is "1st".
                    - deployment of file "process_B_terminating_2nd.txt" after SIGTERM is reveived if the argument set in StartupConfig is "2nd".
                    - deployment of file "process_B_terminating_3rd.txt" after SIGTERM is reveived if the argument set in StartupConfig is "3rd".
                    - deployment of file "process_B_terminating_4th.txt" after SIGTERM is reveived if the argument set in StartupConfig is "4th".
                    - deployment of file "process_B_terminating_5th.txt" after SIGTERM is reveived if the argument set in StartupConfig is "5th".
                    - deployment of file "process_B_terminating_6th.txt" after SIGTERM is reveived if the argument set in StartupConfig is "6th".
                    - deployment of file "process_B_terminating_7th.txt" after SIGTERM is reveived if the argument set in StartupConfig is "7th".
                    - deployment of file "process_B_terminating_8th.txt" after SIGTERM is reveived if the argument set in StartupConfig is "8th".
                    - deployment of file "process_B_terminating_9th.txt" after SIGTERM is reveived if the argument set in StartupConfig is "9th".
                    - deployment of file "process_B_terminating_10th.txt" after SIGTERM is reveived if the argument set in StartupConfig is "10th".

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after started and sending the kRunning to the Execution Management it shall request the state transition /FunctionGroups/DefaultFG/On via the StateClient API.
                    - Verify existence of file "process_A_running.txt" and "process_B_running_1st.txt".
                - after request the state transition to /FunctionGroups/DefaultFG/On it shall request the state transition /FunctionGroups/DefaultFG/Verify via the StateClient API.
                    - Verify existence of file "process_B_terminating_1st.txt" and "process_B_running_2nd.txt".
                - after request the state transition to /FunctionGroups/DefaultFG/Verify it shall request the state transition /FunctionGroups/DefaultFG/Verify2 via the StateClient API.
                    - Verify existence of file  "process_A_terminating.txt", "process_B_terminating_2nd.txt" and "process_B_running_3rd.txt".
                - after request the state transition to /FunctionGroups/DefaultFG/Verify2 it shall request the state transition /FunctionGroups/DefaultFG/Verify3 via the StateClient API.
                    - Verify existence of file "process_B_terminating_3rd.txt" and "process_B_running_4th.txt".
                - after request the state transition to /FunctionGroups/DefaultFG/Verify3 it shall request the state transition /FunctionGroups/DefaultFG/Verify4 via the StateClient API.
                    - Verify existence of file "process_B_terminating_4th.txt" and "process_B_running_5th.txt".
                - after request the state transition to /FunctionGroups/DefaultFG/Verify4 it shall request the state transition /FunctionGroups/DefaultFG/Verify5 via the StateClient API.
                    - Verify existence of file "process_B_terminating_5th.txt" and "process_B_running_6th.txt".
                - after request the state transition to /FunctionGroups/DefaultFG/Verify5 it shall request the state transition /FunctionGroups/DefaultFG/Verify6 via the StateClient API.
                    - Verify existence of file "process_B_terminating_6th.txt" and "process_B_running_7th.txt".
                - after request the state transition to /FunctionGroups/DefaultFG/Verify6 it shall request the state transition /FunctionGroups/DefaultFG/Verify7 via the StateClient API.
                    - Verify existence of file "process_B_terminating_7th.txt" and "process_B_running_8th.txt".
                - after request the state transition to /FunctionGroups/DefaultFG/Verify7 it shall request the state transition /FunctionGroups/DefaultFG/Verify8 via the StateClient API.
                    - Verify existence of file "process_B_terminating_8th.txt" and "process_B_running_9th.txt".
                - after request the state transition to /FunctionGroups/DefaultFG/Verify8 it shall request the state transition /FunctionGroups/DefaultFG/Verify9 via the StateClient API.
                    - Verify existence of file "process_B_terminating_9th.txt" and "process_B_running_10th.txt".
                - after request the state transition to /FunctionGroups/DefaultFG/Verify9 it shall request the state transition /FunctionGroups/DefaultFG/Off via the StateClient API.
                    - Verify existence of file "process_B_terminating_10th.txt".
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/MachineFG via the StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon shall spawn and start the process_A and process_B, by state transition request to /FunctionGroups/DefaultFG/On.
        | The Execution Management daemon shall stop the process_B, by state transition request to /FunctionGroups/DefaultFG/Verify.
        | However, process_B restarts because it is required in /FunctionGroups/DefaultFG/Verify, but with a different StartupConfig".
        | The Execution Management daemon shall spawn and start the process_B, by state transition request to /FunctionGroups/DefaultFG/Verify[2-9].
        |    - Verify that process_B is able to spawn when the number of startup configuration is maximum.
        | The Execution Management daemon shall stop the process_A and process_B, by state transition request to /FunctionGroups/DefaultFG/Off.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns and starts stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_01066: stm_daemon_mock requests the /FunctionGroups/DefaultFG/On via the StateClient API.

            **Expected Result:**

                * process_A and process_B shall be started.
                * Verify existence of file: "process_A_running.txt" and "process_B_running_1st.txt".

        4. Testing SWS_EM_02251 and SWS_EM_EXT_239968: stm_daemon_mock requests the /FunctionGroups/DefaultFG/Verify via the StateClient API.

            **Expected Result:**

                * process_B shall be stoped and restarted.
                * Verify existence of file: "process_B_terminating_1st.txt" and "process_B_running_2nd.txt".
                * Verify doesn't existence of file: "process_A_terminating.txt".

        5. Testing SWS_EM_01060 and SWS_EM_EXT_239968: stm_daemon_mock requests the /FunctionGroups/DefaultFG/Verify2 via the StateClient API.

            **Expected Result:**

                * process_A shall be stopped.
                * process_B shall be stoped and restarted.
                * Verify existence of file: "process_A_terminating.txt", "process_B_terminating_2nd.txt" and "process_B_running_3rd.txt".

        6. Testing SWS_EM_01060 and SWS_EM_EXT_239968: stm_daemon_mock requests the /FunctionGroups/DefaultFG/Verify[2-9] via the StateClient API.

            **Expected Result:**

                * process_B shall be stoped and restarted.
                * Verify existence of file: "process_B_terminating_[3rd-9th].txt" and "process_B_running_[4th-10th].txt".

        7. Testing SWS_EM_01060: stm_daemon_mock requests the /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * process_B shall be stoped.
                * Verify existence of file: "process_B_terminating_10th.txt".

        8. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself is terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070031_ExM_process_state_transitions_behavior_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070031_ExM_process_state_transitions_behavior_QT_report.xml
    :id: BT_070031_process_state_transitions_behavior
    :auto_suites:
    :auto_cases: