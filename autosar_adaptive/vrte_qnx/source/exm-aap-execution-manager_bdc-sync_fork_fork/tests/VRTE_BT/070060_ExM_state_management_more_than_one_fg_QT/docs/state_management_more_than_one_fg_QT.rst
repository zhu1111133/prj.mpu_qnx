070060_ExM_state_management_more_than_one_fg_QT
===============================================

.. test_spec:: 070060_ExM_state_management_more_than_one_fg_QT
   :id: TS_BT_state_management_more_than_one_fg
   :status: accepted
   :tests: SWS_EM_02254, SWS_EM_02543, SWS_EM_02278,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall check the error behavior when there is a mistake in the configuration regarding function group state transitions.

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
                - additional Processes
                    - process_B
                - additional mappings:
                    - process_A
                        - exclusion of /FunctionGroups/DefaultFG/Verify
                    - process_B
                        - /FunctionGroups/DefaultFG/Verify
                        - /FunctionGroups/MachineFG/Restart
                            - Note: this configuration shall test [SWS_EM_02254]

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1
                        - Note: no ExecutionError configured, in order to test [SWS_EM_02543]

            .. uml:: diagrams/deployment.puml

            .. uml:: diagrams/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement graceful termination by catching the SIGTERM signal,

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_B deploys the file "process_B_running.txt" after reporting kRunning.
                - process_B shall implement graceful termination by catching the SIGTERM signal,
                - IMPORTANT:
                    - process_B is assigned to more than one functional groups, it is not expected to be spawned nor started.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A.
                - after the process_A is started and the tests are performed stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API.
                    - the return value from the StateClient API is kFailed.
                    - process_B is not started, due to state transition request error.
                - after state transition request error, stm_daemon_mock checks for ExecutionError configured for the state of the requested function group via the StateClient API.
                    - the ExecutionError value is 1(SWS_EM_02543 is tested).
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API to terminate process_A.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.


    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A, by state transition request to /FunctionGroups/DefaultFG/On.
        The Execution Management daemon shall not spawn and start the process_B, by state transition request to /FunctionGroups/DefaultFG/Verify.
        That is because process_B is referenced by more than one Function Group(DefaultFG, MachineFG).
        The stm_daemon shall verify the function group state transition and state transition errors using StateClient API.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_02254: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_A is started.

            **Expected Result:**
                * The return value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.

        4. Testing SWS_EM_02254, SWS_EM_02278: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API.

            **Expected Result:**

                * The return value from ara::exec::StateClient::SetState is kFailed.
                * process_B is not started by Execution Management.
                * Verify that the process_B_running.txt does not exist.
                * Verify that the EXM log reporting that the DefaultFG is now in an "Undefined Function Group State".

        5. Testing SWS_EM_02254, SWS_EM_02543: stm_daemon_mock requests to get a ExecutionError via the StateClient API.

            **Expected Result:**

                * The ExecutionError error value is 1(default value - see SWS_EM_02543).

        6. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * process_A is terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

        7. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.


    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 070060_ExM_state_management_more_than_one_fg_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070060_ExM_state_management_more_than_one_fg_QT_report.xml
    :id: BT_070060_state_management_more_than_one_fg_QT
    :auto_suites:
    :auto_cases: