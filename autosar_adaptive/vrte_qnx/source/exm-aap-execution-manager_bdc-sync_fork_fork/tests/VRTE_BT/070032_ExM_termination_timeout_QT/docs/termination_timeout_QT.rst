070032_ExM_termination_timeout_QT
=================================

.. test_spec:: 070032_ExM_termination_timeout_QT
   :id: TS_BT_termination_timeout
   :status: accepted
   :tests: SWS_EM_01065, SWS_EM_02255, SWS_EM_02258,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks the Execution Management timeout monitoring behavior on process shutdown.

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
                        - /FunctionGroups/DefaultFG/On

                - process_A
                    - exit timeout : not set

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter timeout : 10000 ms
                    - exit timeout : 2000 ms
                      - Note: this configuration shall test [SWS_EM_01065]
                    - RoundRobin, prio 1

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after catching the SIGTERM signal, process_B waits 3 seconds for a forced termination from the Execution Management.
                    - process_B deploys the file "process_B_SIGTERM.txt" after catching the SIGTERM signal.
                    - IMPORTANT: When the Execution Management detects a termination timeout for process_B, it forcibly terminates process_B(SWS_EM_02255 is tested).

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A and process_B.
                    - Monitor the files in "/proc" to verify that posix process "process_A" and "process_B" are running.
                    - NOTE: the file structure to be checked differs depending on the platform.
                        - Linux: "/proc/(pid)/status"
                        - QNX: "/proc/(pid)/exefile"
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API to terminate process_A and process_B.
                - after state transition request to /FunctionGroups/DefaultFG/Off, stm_daemon_mock waits until process_B receives SIGTERM signal.
                - when process_B receives SIGTERM, stm_daemon_mock waits 5 seconds for process_B to be forcibly terminated by the Execution Management.
                    - to check whether process_B received the SIGTERM signal, verify the existence of the file "process_B_SIGTERM.txt".
                    - verify that posix process "process_A" does no longer exists.
                    - verify that posix process "process_B" is still running.
                - after 2 seconds wait, stm_daemon_mock checks that process_B is forcibly terminated(SWS_EM_01065 is tested).
                    - verify that posix process "process_B" does no longer exists.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.


    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A and process_B, by state transition request to /FunctionGroups/DefaultFG/On.
        The Execution Management daemon shall shutdown process_A and process_B, by state transition request to /FunctionGroups/DefaultFG/Off.
        At the state transition of Function Group, process_A and process_B catch the SIGTERM signal from the Execution Management and terminate own processes.
        However, after catch the SIGTERM signal, process_B is forcibly terminated by the Execution Management, because the process_B expires the exit timeout value set in the configuration.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_A and process_B are started.

            **Expected Result:**

                * Verify that posix process "process_A" running.
                * Verify that ExitTimeout value is set to 10000(Default Value) if ExitTimeout is not set in ARXML.
                * Verify that posix process "process_B" running.
                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.

        4. Testing SWS_EM_01065: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API, and therefore the process_A and process_B are stopped.

            **Expected Result:**

                * Verify existence of file: "process_B_SIGTERM.txt.
                    * "process_B_SIGTERM.txt" is deployed when process_B receives the SIGTERM signal.
                * Verify that posix process "process_A" does no longer exists.
                * Verify that posix process "process_B" is still running.

                .. note::
                    process_B does not terminate immediately because it waits for forced termination from the Execution Management.
                    Wait until process_B receives SIGTERM, for verify the Execution Management exit timer timeout behavior.

        5. Testing SWS_EM_01065, SWS_EM_02255, SWS_EM_02258: after 2 seconds wait, stm_daemon_mock checks that process_B is forcibly terminated.

            **Expected Result:**

                * Verify that posix process "process_B" does no longer exists.
                * Verify that the current state is /FunctionGroups/DefaultFG/Off in EXM log.
                * Verify that the process_B termination timeout detection in EXM log.

        6. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.


    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070032_ExM_termination_timeout_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070032_ExM_termination_timeout_QT_report.xml
    :id: BT_070032_termination_timeout_QT
    :auto_suites:
    :auto_cases: