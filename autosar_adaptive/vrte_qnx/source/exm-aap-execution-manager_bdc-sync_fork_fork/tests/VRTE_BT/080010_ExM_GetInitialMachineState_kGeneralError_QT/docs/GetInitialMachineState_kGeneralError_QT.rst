080010_ExM_GetInitialMachineState_kGeneralError_QT
==================================================

.. test_spec:: 080010_ExM_GetInitialMachineState_kGeneralError_QT
   :id: TS_BT_GetInitialMachineState_kGeneralError
   :status: accepted
   :tests: SWS_EM_02279,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall check the return value of ara::exec::StateClient::GetInitialMachineStateTransitionResult.
    The return value checked in this test is kGeneralError.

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

                - stm_daemon_mock
                    - Enter Time Out 100000 ms
                        - Note: Changed Enter Time out from Base configuration for verification of [SWS_EM_02279]

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement graceful termination by catching the SIGTERM signal.
                    - Note: This test does not transition to /FunctionGroups/DefaultFG/On, so process_A is not spawned and started.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started, it has to retrieve result of Machine State initial transition to Startup state via the StateClient API.
                    - IMPORTANT:the transition result cannot be retrieve until the Machine State initial transition to Startup state timed out.
                        - this timeout is caused by stm_daemon_mock not notifying report to the Execution Management.
                    - verify that the state transition to /FunctionGroups/MachineFG/Startup timed out in EXM log.
                    - the return value from the StateClient API is kGeneralError.
                - after checking the result of the initial transition result, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself

    **Test Case Design**

        The Execution Management daemon shall spawn stm_daemon_mock.
        After starting stm_daemon_mock, check the return value of startup state transition failed.
        The transition of /FunctionGroups/MachineFG/Startup timed out and return kGeneralError.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these result are not to be tested as part of this QT.

        2. Testing SWS_EM_02279: stm_daemon_mock retrieve result of Machine State initial transition to Startup state via the StateClient API.

            **Expected Result:**

                * Verify that the state transition to /FunctionGroups/MachineFG/Startup timed out in EXM log.
                * The return value from ara::exec::StateClient::GetInitialMachineStateTransitionResult is kGeneralError.

        3. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: These result are not to be tested as part of this QT.

        4. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: These result are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 080010_ExM_GetInitialMachineState_kGeneralError_QT_report.xml
    :file: _bt/_test_reports/bt_logs/080010_ExM_GetInitialMachineState_kGeneralError_QT_report.xml
    :id: BT_080010_GetInitialMachineState_kGeneralError_QT
    :auto_suites:
    :auto_cases: