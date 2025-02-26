070062_ExM_state_management_machinefg_off_QT
============================================

.. test_spec:: 070062_ExM_state_management_machinefg_off_QT
   :id: TS_BT_state_management_machinefg_off
   :status: accepted
   :tests: SWS_EM_01067, SWS_EM_02278, SWS_EM_02549,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall check the Function Group state transition behavior via the StateClient API.
    Also, this test check the error behavior for state transition request to MachineFG:Off.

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

            **Basis configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/generic_platform/generic_platform_case.rst
                    ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

            **Additional configuration**
                - none

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A.
                - after the state transition to /FunctionGroups/DefaultFG/On, stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Off via the StateClient API.
                    - the return value from the StateClient API is kInvalidTransition.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API to terminate process_A.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A, by state transition request to /FunctionGroups/DefaultFG/On.
        Also, the Execution Management shall refuse state transition request to /FunctionGroups/MachineFG/Off.
        Verify from the EXM daemon log messages that each functional group's state transition was successful and the current state was set properly.
        The stm_daemon shall verify the function group state transition and state transition errors using StateClient API.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon starts stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_01067: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_A is started.

            **Expected Result:**
                * The return value from the ara::exec::StateClient::SetState shall not contain any error.

        4. Testing SWS_EM_02278, SWS_EM_02549: stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Off via the StateClient API.

            **Expected Result:**

                * The return value from ara::exec::StateClient::SetState is kInvalidTransition.

        5. Testing SWS_EM_01067: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API, and therefore the process_A is terminated.

            **Expected Result:**

                * The return value from the ara::exec::StateClient::SetState shall not contain any error.

        6. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself is terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.


    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 070062_ExM_state_management_machinefg_off_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070062_ExM_state_management_machinefg_off_QT_report.xml
    :id: BT_070062_state_management_machinefg_off_QT
    :auto_suites:
    :auto_cases: