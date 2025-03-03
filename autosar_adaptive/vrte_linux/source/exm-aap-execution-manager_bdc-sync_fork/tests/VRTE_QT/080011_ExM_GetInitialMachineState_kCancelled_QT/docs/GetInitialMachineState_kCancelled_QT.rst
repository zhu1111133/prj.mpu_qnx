080011_ExM_GetInitialMachineState_kCancelled_QT
===============================================

.. test_spec:: 080011_ExM_GetInitialMachineState_kCancelled_QT
   :id: TS_BT_GetInitialMachineState_kCancelled_QT
   :status: draft
   :tests: SWS_EM_02279,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    | This test shall check the return value of ara::exec::StateClient::GetInitialMachineStateTransitionResult.
    | The return value checked in this test is kCancelled.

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

                - additional mappings:
                    - dlt
                        - MachineFG::Run
                    - stm_daemon_mock
                        - MachineFG::Run
                    - process_A
                        - MachineFG::Startup
                        - MachineFG::Run
                            - Note: Here instead of creating MachineFG::Run state and removing DefaultFG::On and DefaultFG::Verify you could use one of them to test your requirement.
                    - Note: Add MachineFG::Run from Base configuration for verification of [SWS_EM_02279]

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started, process_A will go to sleep.
                    - Note: the process will sleep because it is necessary to request a state transition to MachineFG::Run during the state transition to MachineFG::Startup.
                - after the sleep has ended, the process has to report it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after sending the kRunning to the Execution Management it shall request the state transition to MachineFG::Run via StateClient API.
                    - Note: state transition will be requested before process_A reports the kRunning to the Execution Management daemon.
                - after request the state transition to MachineFG::Run, it has to retrieve result of Machine State initial transition to Startup state via the StateClient API.
                    - verify the state transition to MachineFG::Startup is cancelled in EXM log.
                    - the return value from the StateClient API is kCancelled.
                - after checking the result of the initial state transition.
                    - verify the state transition to MachineFG::Run in EXM log.
                - the stm_daemon_mock requests the state transition to MachineFG::Shutdown via StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon shall spawn stm_daemon_mock and process_A.
        | While Process A delays sending ExecutionReport to ExM daemon, stm_damon_mock requests ExM daemon to transition to MachineFG::Run.
        | Since the MachineFG::Startup transition is interrupted by the MachineFG::Run transition, ara::exec::StateClient::GetInitialMachineStateTransitionResult executed by stm_daemon_mock should return kCancelled.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the MachineFG::Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns and starts stm_daemon_mock and process_A.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the execution management daemon and process_A waits a few seconds before reporting kRunning to the execution management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * NOTE: Process_A waits because it reports kRunning after requesting a state transition from stm_daemon_mock to MachineFG::Run.

        3. Testing SWS_EM_02279: stm_daemon_mock requests the state transition to MachineFG::Run and retrieve result of Machine State initial transition to Startup state via the StateClient API.

            **Expected Result:**

                * Verify the state transition to MachineFG::Startup is canceled in EXM log.
                * IMPORTANT: Result of Machine State initial transition to Startup state is not retrieve until process_A reports kRunning to the the Execution management daemon.

        4. Testing SWS_EM_02279: after process_A waiting is ended, it has process_A reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from process_A.
                * Verify the state transition to MachineFG::Run in EXM log.

        5. Testing SWS_EM_02279: stm_daemon_mock check the retrieve result of Machine State initial transition to Startup state.

            **Expected Result:**

                * The return value from ara::exec::StateClient::GetInitialMachineStateTransitionResult is kCancelled.

        6. stm_daemon_mock must request the state transition to MachineFG::Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock, process_A itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 080011_ExM_GetInitialMachineState_kCancelled_QT_report.xml
    :file: _test_reports/_bt_reports/080011_ExM_GetInitialMachineState_kCancelled_QT_report.xml
    :id: BT_080011_GetInitialMachineState_kCancelled_QT
    :auto_suites:
    :auto_cases: