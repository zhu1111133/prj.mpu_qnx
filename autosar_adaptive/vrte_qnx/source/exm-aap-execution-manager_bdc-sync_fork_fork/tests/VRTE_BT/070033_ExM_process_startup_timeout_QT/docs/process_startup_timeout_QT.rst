070033_ExM_process_startup_timeout_QT
=====================================

.. test_spec:: 070033_ExM_process_startup_timeout_QT
   :id: TS_BT_process_startup_timeout
   :status: accepted
   :tests: SWS_EM_02259, SWS_EM_02543, SWS_EM_02278,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks the process startup timeout behavior when a process is spawned from the Execution Management.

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
                - additional processes
                    - process_B

                - additional mappings
                    - process_B
                        - /FunctionGroups/DefaultFG/Verify

                - remove mappings
                    - process_A
                        - /FunctionGroups/DefaultFG/Verify

                - process_A
                    - enter timeout :  1000 ms
                        - Note: Base configuration setting is 10000ms. this configuration shall test [SWS_EM_02259]

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter timeout : not set
                    - exit timeout : 1000 ms
                    - RoundRobin, prio 1
                        - Note: this configuration shall test case of enter timeout is not set.

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it wait for more than 1 second before reporting kRunning.
                    - NOTE: By not allowing process_A to return kRunning, process startup timeout will occur beyond the enter timeout value.
                - after more than 1 second wait, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_A deploys the file "process_A_running.txt" after reporting kRunning.
                - process_A shall implement graceful termination by catching the SIGTERM signal.
                - IMPORTANT:
                    - When the Execution Management detects a startup timeout for process_A, it forcibly terminate process_A.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - NOTE: If EnterTimeout is unset, the default value of EnterTimeout will take effect, so ExM will wait 1000ms before Timeout.
                - process_B shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/Verify via StateClient API to start process_B.
                - after state transition success,  requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A.
                    - the return value from the StateClient API is kFailed.
                        - NOTE:The state transition to /FunctionGroups/DefaultFG/On fails because process_A startup times out.
                - after state transition failed, stm_daemon_mock checks for ExecutionError via the StateClient API.
                    - the ExecutionError value is 1.
                - after 2 seconds, check if the file "process_A_running.txt" doesn't exists
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A and process_B, by state transition request to /FunctionGroups/DefaultFG/On and /FunctionGroups/DefaultFG/Verify.

        State transition to /FunctionGroups/DefaultFG/Verify shall successfull. However, the Execution Management detects start-up timeout of process_A and forcibly terminate process_A.

        The stm_daemon shall verify the function group state transition and state transition errors using StateClient API.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns and starts stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_02259: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API, and therefore the process_B is started.

            **Expected Result:**
                * Verify that the current state is /FunctionGroups/DefaultFG/Verify in EXM log.
                * Verify that the process_B_running.txt does exist.
                * Verify that EnterTimeout value is set to 10000(Default Value) if EnterTimeout is not set in ARXML.

        4. Testing SWS_EM_02259, SWS_EM_02278: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_A is started.

            **Expected Result:**

                * Verify that the Execution Management detects start-up timeout of process_A and forcibly terminate process_A in ExM log.
                * The return value from ara::exec::StateClient::SetState is kFailed.
                * Verify that the DefaultFG is now in an "Undefined Function Group State" in EXM log.
                * Verify that the process_A_running.txt does not exist.

        5. Testing SWS_EM_02259, SWS_EM_02543: stm_daemon_mock requests to get a ExecutionError via the StateClient API.

            **Expected Result:**

                * The ExecutionError error value is 1(default value).

        6. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * State transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        7. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock is terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070033_ExM_process_startup_timeout_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070033_ExM_process_startup_timeout_QT_report.xml
    :id: BT_070033_process_startup_timeout_QT
    :auto_suites:
    :auto_cases: