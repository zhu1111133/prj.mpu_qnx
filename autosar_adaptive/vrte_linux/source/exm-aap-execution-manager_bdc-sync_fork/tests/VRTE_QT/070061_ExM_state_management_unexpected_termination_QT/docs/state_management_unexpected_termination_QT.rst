070061_ExM_state_management_unexpected_termination
==================================================

.. test_spec:: 070061_ExM_state_management_unexpected_termination
   :id: TS_BT_ExM_state_management_unexpected_termination
   :status: accepted
   :tests: SWS_EM_02313, SWS_EM_02543, SWS_EM_02541,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    This test checks the error handling from Execution Management towards State Management if an unexpected termination of a process occurs during a state transition.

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

                - additional Processes
                    - process_B

                - additional mappings:
                    - process_B
                        - DefaultFG2::On
                        - ExecutionError 2
                            - Note: this configuration shall test [SWS_EM_02541]

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

                - additional function groups:
                    - DefaultFG2

                - DefaultFG2
                    - claimedFunctionGroup for SoftwareCluster SWCL_ExM_QT
                    - states
                        - Off
                        - On
                        - Verify
                    - referenced by FunctionGroupSet QT_AM_FunctionGroupSet

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started, terminate with EXIT_FAILURE.

            - process_B business logic
                - after process_B is started, terminate with EXIT_FAILURE.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after started and sending the kRunning to the Execution Management it shall request the state transition DefaultFG::On via the StateClient API.
                    - check the result of SetState is kFailedUnexpectedTerminationOnEnter.
                        - This shall test SWS_EM_02313.
                    - check ExecutionError FunctionGroup "DefaultFG".
                        - This shall test SWS_EM_02543, Since default value shall be 1.
                - after get error of state transition DefaultFG, stm_daemon_mock shall request the state transition DefaultFG2::On via the StateClient API.
                    - check the result of SetState is kFailedUnexpectedTerminationOnEnter.
                    - check ExecutionError FunctionGroup "DefaultFG2".
                        - Testing SWS_EM_02313 with configured ExecutionError (SWS_EM_02541)
                - the stm_daemon_mock shall wait until all other tests are performed and then request MachineFG::Shutdown via the StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A and process_B.
            - process_A is spawned and started with a state transition to DefaultFG::On.
            - process_B is spawned and started with a state transition to DefaultFG2::On.
        Both process_A and process_B terminate unexpectedly after spawning by Execution Management.
        process_A terminates unexpectedly, SetState API fails and ExecutionError is set to 1(default value, SWS_EM_02543).
        process_B terminates unexpectedly, SetState API fails and ExecutionError is set to 2(configured value, SWS_EM_02313, SWS_EM_02541).

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the MachineFG::Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that MachineFG::Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_02313: stm_daemon_mock requests the state transition to DefaultFG::On via the StateClient API, and process_A terminates unexpectedly during startup.

            **Expected Result:**
                * Verify process_A terminated unexpectedly in EXM log.
                * The return value from ara::exec::StateClient::SetState is kFailedUnexpectedTerminationOnEnter.

        4. Testing SWS_EM_02543: stm_daemon_mock requests to get a ExecutionError via the StateClient API.

            **Expected Result:**

                * The ExecutionError error value is 1(default value).

        5. Testing SWS_EM_02313: stm_daemon_mock requests the state transition to DefaultFG2::On via the StateClient API, and process_B terminates unexpectedly during startup.

            **Expected Result:**
                * Verify process_B terminated unexpectedly in EXM log.
                * The return value from ara::exec::StateClient::SetState is kFailedUnexpectedTerminationOnEnter.

        6. Testing SWS_EM_02313 and SWS_EM_02541: stm_daemon_mock requests to get a ExecutionError via the StateClient API.

            **Expected Result:**

                * The ExecutionError error value is 2.

        7. stm_daemon_mock must request the state transition to MachineFG::Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 070061_ExM_state_management_unexpected_termination_QT_report.xml
    :file: _test_reports/_bt_reports/070061_ExM_state_management_unexpected_termination_QT_report.xml
    :id: BT_070061_state_management_unexpected_termination_QT
    :auto_suites:
    :auto_cases: