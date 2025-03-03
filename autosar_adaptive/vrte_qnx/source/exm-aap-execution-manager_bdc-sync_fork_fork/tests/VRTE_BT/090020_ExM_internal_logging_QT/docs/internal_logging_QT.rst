090020_ExM_internal_logging_QT
==============================

.. test_spec:: 090020_ExM_internal_logging_QT
   :id: TS_BT_internal_logging_QT
   :status: accepted
   :tests:  SWS_EM_EXT_181284, SWS_EM_EXT_181285,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    | This test checks that the Execution Manager logs internal events via ara::log and has the defined log severity.
    | Check the log severities used by the execution manager: DEBUG, INFO, WARN, ERROR.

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
                - Execution Management daemon
                    - log level is set to "VERBOSE" from Basis configuration
                - process_A
                    - set incorrect executable path
                       - Note: This is to output log severity "ERROR". This configuration shall test [SWS_EM_EXT_181285]
                    - not set scheduling policy and priority
                       - Note: This is to output log severity "WARN". This configuration shall test [SWS_EM_EXT_181285]

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_A deploys the file "process_A_running.txt" after reporting kRunning.
                - process_A shall implement graceful termination by catching the SIGTERM signal.
                - IMPORTANT:
                    - Because executable path is incorrect process will not spawn and start.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process.
                    - NOTE:The state transition to /FunctionGroups/DefaultFG/On fails because Process_A is configured incorrect executable path.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon spawns and starts process_A with a state transition request to /FunctionGroups/DefaultFG/On.
        | However, process_A has an incorrect executable path set, so execution management detects the process spawn failure and FG state transition fails.
        | With the above processing, execution management outputs logs with four types of severity.
        |     - Since the process is configured, a log with severity "DEBUG" is output.
        |     - Since the STM is configured, a log with severity "INFO" is output.
        |     - Since process_A is scheduling policy and priority not configured, a log with severity "WARN" is output.
        |     - Since process_A is configured incorrect executable path , a log with severity "ERROR" is output.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_A is started.

            **Expected Result:**

                * Verify that the DefaultFG is now in an "Undefined Function Group State" in EXM log.
                * Verify that the process_A_running.txt does not exist

        4. Testing SWS_EM_EXT_181284, SWS_EM_EXT_181285: verify the Execution Manager internal logs.

            **Expected Result:**

                * Verify that the Logger_type is set to AraLog in EXM log.
                * Verify that the internal log of severity "DEBUG" is output in EXM log.
                * Verify that the internal log of severity "INFO" is output in EXM log.
                * Verify that the internal log of severity "WARN" is output in EXM log.
                * Verify that the internal log of severity "ERROR" is output in EXM log.

        5. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Verify that succeed to transition to DefaultFG/Off.

        6. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090020_ExM_internal_logging_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090020_ExM_internal_logging_QT_report.xml
    :id: BT_090020_internal_logging_QT
    :auto_suites:
    :auto_cases:
