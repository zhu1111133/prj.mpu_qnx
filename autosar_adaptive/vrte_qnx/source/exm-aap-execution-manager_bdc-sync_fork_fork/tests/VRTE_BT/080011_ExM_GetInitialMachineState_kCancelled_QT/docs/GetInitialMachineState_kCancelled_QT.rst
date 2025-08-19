080011_ExM_GetInitialMachineState_kCancelled_QT
===============================================

.. test_spec:: 080011_ExM_GetInitialMachineState_kCancelled_QT
   :id: TS_BT_GetInitialMachineState_kCancelled_QT
   :status: accepted
   :tests: SWS_EM_02279,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    | This test shall check the return value of ara::exec::StateClient::GetInitialMachineStateTransitionResult.
    | The return value checked in this test is kCancelled.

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

                - additional mappings:
                    - dlt
                        - /FunctionGroups/MachineFG/Run
                    - stm_daemon_mock
                        - /FunctionGroups/MachineFG/Run
                    - process_A
                        - /FunctionGroups/MachineFG/Startup
                        - /FunctionGroups/MachineFG/Run
                            - Note: Here instead of creating /FunctionGroups/MachineFG/Run state and removing /FunctionGroups/DefaultFG/On and /FunctionGroups/DefaultFG/Verify you could use one of them to test your requirement.
                    - Note: Add /FunctionGroups/MachineFG/Run from Base configuration for verification of [SWS_EM_02279]

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started, process_A will go to sleep.
                    - Note: the process will sleep because it is necessary to request a state transition to /FunctionGroups/MachineFG/Run during the state transition to /FunctionGroups/MachineFG/Startup.
                - after the sleep has ended, the process has to report it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after sending the kRunning to the Execution Management it shall request the state transition to /FunctionGroups/MachineFG/Run via StateClient API.
                    - Note: state transition will be requested before process_A reports the kRunning to the Execution Management daemon.
                - after request the state transition to /FunctionGroups/MachineFG/Run, it has to retrieve result of Machine State initial transition to Startup state via the StateClient API.
                    - verify the state transition to /FunctionGroups/MachineFG/Startup is cancelled in EXM log.
                    - the return value from the StateClient API is kCancelled.
                - after checking the result of the initial state transition.
                    - verify the state transition to /FunctionGroups/MachineFG/Run in EXM log.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG via StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon shall spawn stm_daemon_mock and process_A.
        | While Process A delays sending ExecutionReport to ExM daemon, stm_damon_mock requests ExM daemon to transition to /FunctionGroups/MachineFG/Run.
        | Since the /FunctionGroups/MachineFG/Startup transition is interrupted by the /FunctionGroups/MachineFG/Run transition, ara::exec::StateClient::GetInitialMachineStateTransitionResult executed by stm_daemon_mock should return kCancelled.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns and starts stm_daemon_mock and process_A.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the execution management daemon and process_A waits a few seconds before reporting kRunning to the execution management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * NOTE: Process_A waits because it reports kRunning after requesting a state transition from stm_daemon_mock to /FunctionGroups/MachineFG/Run.

        3. Testing SWS_EM_02279: stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Run and retrieve result of Machine State initial transition to Startup state via the StateClient API.

            **Expected Result:**

                * Verify the state transition to /FunctionGroups/MachineFG/Startup is canceled in EXM log.
                * IMPORTANT: Result of Machine State initial transition to Startup state is not retrieve until process_A reports kRunning to the the Execution management daemon.

        4. Testing SWS_EM_02279: after process_A waiting is ended, it has process_A reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from process_A.
                * Verify the state transition to /FunctionGroups/MachineFG/Run in EXM log.

        5. Testing SWS_EM_02279: stm_daemon_mock check the retrieve result of Machine State initial transition to Startup state.

            **Expected Result:**

                * The return value from ara::exec::StateClient::GetInitialMachineStateTransitionResult is kCancelled.

        6. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock, process_A itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 080011_ExM_GetInitialMachineState_kCancelled_QT_report.xml
    :file: _bt/_test_reports/bt_logs/080011_ExM_GetInitialMachineState_kCancelled_QT_report.xml
    :id: BT_080011_GetInitialMachineState_kCancelled_QT
    :auto_suites:
    :auto_cases: