070034_ExM_process_startup_timeout_restart_QT
=============================================

.. test_spec:: 070034_ExM_process_startup_timeout_restart_QT
   :id: TS_BT_process_startup_timeout_restart
   :status: accepted
   :tests: SWS_EM_02312, SWS_EM_02253, SWS_EM_02260, SWS_EM_02280, SWS_EM_02310,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks that when a process startup timeout occurs, it restarts as configured in ARXML(enterTimeout and numberOfRestartAttempts).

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

                - additional processes
                    - process_B
                    - process_C
                    - process_D

                - additional mappings
                    - process_A
                        - exclusion of /FunctionGroups/DefaultFG/Verify
                    - process_B
                        - /FunctionGroups/DefaultFG/On
                        - Dependency : process_A Running
                            - Note: this configuration shall test [SWS_EM_02312]
                    - process_C
                        - /FunctionGroups/DefaultFG/Verify
                    - process_D
                        - /FunctionGroups/DefaultFG/Verify
                        - Dependency : process_C Terminated
                            - Note: this configuration shall test [SWS_EM_02312, SWS_EM_02280]

                - process_A
                    - number of restart attempts : 2
                        - Note: this configuration shall test [SWS_EM_02260]
                    - enter timeout : 2000 ms
                        - Note: this configuration shall test [SWS_EM_02253]

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

                - process_C
                    - reporting process
                    - self terminating process
                    - number of restart attempts : 1
                        - Note: this configuration shall test [SWS_EM_02260, SWS_EM_02310]
                    - enter timeout : 2000 ms
                    - exit timeout : 10000 ms
                    - RoundRobin, prio 1

                - process_D
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started, it writes the number of times process_A was started to the file "process_A.txt".
                - when process_A is started for the first and second time, it waits for 3 seconds(1 second longer than enter timeout value) before reporting kRunning.
                    - waiting shall cause the startup timeout and restart.
                - when process_A is started for the third time, it waits for 1 second(1 second shorter than enter timeout value) before reporting kRunning.
                    - since the wait time is less than the enter timeout value, the startup timeout shall not occur.
                    - after waiting, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - process_B business logic
                - after process_B is started, it writes the number of times process_B was started to the file "process_B.txt".
                - verify number of times process_A was started from the files "process_A.txt".
                    - process_A shall be started three times.
                    - NOTE: checking if dependencies with process_A are working correctly on restart.
                - it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_B shall implement graceful termination by catching the SIGTERM signal.

            - process_C business logic
                - after process_C is started, it writes the number of times process_C was started to the file "process_C.txt".
                - when process_C is started, it waits for 3 seconds before reporting kRunning.
                    - waiting shall cause the startup timeout and restarts.
                - after waiting, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - the startup timeout occurs every time, so it doesn't report kRunning and receives termination request by the operating system from Execution Management.

            - process_D business logic
                - after process_D is started, it writes the number of times process_D was started to the file "process_D.txt".
                    - NOTE: process_D is not started because an startup timeout occurs every time in process_C, which configured to terminated dependencies.
                - it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_D shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A and process_B.
                    - verify number of times process_[A,B] was started from the files "process_[A,B].txt".
                        - process_A shall be started three times.
                        - process_B shall be started one time.
                - after the state transition to /FunctionGroups/DefaultFG/On, requests the state transition to /FunctionGroups/DefaultFG/Verify via StateClient API to start process_C and process_D.
                    - verify number of times process_[C,D] was started from the files "process_[C,D].txt".
                        - process_C shall be started two times.
                        - process_D shall not be started.
                    - verify that the process_C is forcibly terminated and does not exist by the files in "/proc.
                        - NOTE: the file structure to be checked differs depending on the platform.
                            - Linux: "/proc/(pid)/status"
                            - QNX: "/proc/(pid)/exefile"
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon shall spawn and start the process_A and process_B, by state transition request to /FunctionGroups/DefaultFG/On.
        | The Execution Management daemon restarts process_A twice due to startup timeout.
        | Only the third time process_A successfully transitions to the RUNNING state without timeout. Then process_B configured to running dependencies with process_A is started.
        | The Execution Management daemon shall spawn and start the process_C and process_D, by state transition request to /FunctionGroups/DefaultFG/Verify.
        | The Execution Management daemon restarts process_C once due to startup timeout.
        | process_C fails transition to the RUNNING state with timeout every time.
        | process_C is not graceful terminated, so process_D configured to terminated dependencies with process_C is not started.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns and starts stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_02312, SWS_EM_02253, SWS_EM_02260: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_A and process_B are started.

            **Expected Result:**

                * Verify that when process_B is started, the process_A has been started for the three times in file "process_A.txt".
                * Verify that the process_B has been started for one time in file "process_B.txt".
                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.
                    .. note::
                        | process_A reports kRunning without timeout only on the third start, so after restarting twice, it successfully transitions to the RUNNING state.
                        | process_B, which has a running dependency on process_A, is started after that.

        4. Testing SWS_EM_02312, SWS_EM_02260, SWS_EM_02280, SWS_EM_02310: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API, and therefore the process_C is started.

            **Expected Result:**

                * Verify that the process_C has been started for the two times in file "process_C.txt".
                * Verify that the process_C is forcibly terminated and does not exist.
                * Verify that the process_D has not been started by the absence of "process_D.txt" file.
                * Verify that state transition to /FunctionGroups/DefaultFG/Verify failed in EXM log.
                    .. note::
                        | process_C reports kRunning every time after a delay, so after restarting once, state transition to /FunctionGroups/DefaultFG/Verify fails.
                        | process_D, which has a terminated dependency on process_C, is not started.

        5. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * State transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        6. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070034_ExM_process_startup_timeout_restart_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070034_ExM_process_startup_timeout_restart_QT_report.xml
    :id: BT_070034_process_startup_timeout_restart_QT
    :auto_suites:
    :auto_cases: