080013_ExM_GetInitialMachineState_kFailed_QT
============================================

.. test_spec:: 080013_ExM_GetInitialMachineState_kFailed_QT
   :id: TS_BT_GetInitialMachineState_kFailed
   :status: accepted
   :tests: SWS_EM_02279,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, DD_STATE_TRANSITION_UNDEFINED_FGS, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    | This test shall check the return value of ara::exec::StateClient::GetInitialMachineStateTransitionResult.
    | The return value checked in this test is kFailed.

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
        - Interface Tests

    **Pre-conditions**

        **Configuration:**

            **Base configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/generic_platform/generic_platform_case.rst
                    ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

            **Additional configuration**

                - process_A
                    - /FunctionGroups/MachineFG/Startup
                        - Note: Mapping to multiple FGs is not acceptable, so the mapping to DefaultFG is removed for this test.
                     - Enter Time Out 2000 ms
                        - Note: Changed Enter Time out from Base configuration for verification of [SWS_EM_02279]

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it wait for more than 3 seconds before reporting kRunning.
                    - NOTE: Because process_A will delay reporting the kRunning to Execution Management daemon, process startup timeout will occur beyond the enter timeout value.
                - after more than 3 seconds wait, it has to report to the Execution Management daemon the kRunning via the ExecutionClient API.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started, it has to report to the Execution Management daemon the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning to the Execution Management daemon, it has to retrieve result of Machine State initial transition to Startup state via the StateClient API.
                    - IMPORTANT: the transition result cannot be retrieve until the process_A enter timeout.
                - after checking the result of the initial state transition, stm_daemon_mock checks for return value via the StateClient API.
                    - the return value from the StateClient API is kFailed.
                        - Note: kFailed occurs because the initial state transition to /FunctionGroups/MachineFG/Startup has not been completed.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself

    **Test Case Design**

        | The Execution Management daemon shall spawn and start the stm_daemon_mock and process_A.
        | After process_A starts it will wait for more than 3 seconds.
        | The Execution Management daemon detects startup timeout of process_A, thereby initial state transition fails.
        | The stm_daemon_mock shall verify the startup state transition using StateClient API.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock and process_A.
                * IMPORTANT: these result are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: These result are not to be tested as part of this QT.

        3. Testing SWS_EM_02279: stm_daemon_mock checks the retrieve result of Machine State initial transition to Startup state.

            **Expected Result:**

                * Verify that the process_A enter timeout in ExM log.
                * Verify that the MachineFG trasition to "Undefined Function Group State" in ExM log.
                    -  NOTE: The startup state transition fails because process_A does not report kRunning in time.
                * The return value from ara::exec::StateClient::GetInitialMachineStateTransitionResult is kFailed.

        4. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * Verify the stm_daemon_mock terminated.
                * IMPORTANT: stm_daemon_mock is stopped by a state transition from an Undefined Function Group State to MachineFG/Shutdown.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 080013_ExM_GetInitialMachineState_kFailed_QT_report.xml
    :file: _bt/_test_reports/bt_logs/080013_ExM_GetInitialMachineState_kFailed_QT_report.xml
    :id: BT_080013_ExM_GetInitialMachineState_kFailed_QT
    :auto_suites:
    :auto_cases: