070070_ExM_process_argument_QT
==============================

.. test_spec:: 070070_ExM_process_argument_QT
   :id: TS_BT_process_argument_QT
   :status: accepted
   :tests: SWS_EM_01012, SWS_EM_01072, SWS_EM_01078, CONSTR_1769,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks the handling of arguments that set in ProcessArgument of StartupConfig.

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
                    - Process argument is not set (No change from Basis configuration)
                       - Note This configuration shall test [SWS_EM_01072]

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1
                    - Process arguments
                       - 1st argument : "1st"
                       - 2nd argument : "2nd"
                            - Note : This configuration shall test [SWS_EM_01012][SWS_EM_01078]

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Check the setting values of argumentcount and argumentvector.
                    - the argumentcount value is 1.
                    - the argumentvector0 value is the name of process_A executable file.[SWS_EM_01072]
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Check the setting values of argumentcount and argumentvector.
                    - the argumentcount value is 3.
                    - the argumentvector0 value is the name of process_B executable file.
                    - the argumentvector1 value is the 1st.[SWS_EM_01012][SWS_EM_01072]
                    - the argumentvector2 value is the 2nd.[SWS_EM_01012][SWS_EM_01072]
                - process_B shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A and process_B.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        The Execution Management daemon spawns and starts process_A and process_B with a state transition request to /FunctionGroups/DefaultFG/On.
        The Execution Management daemon does not pass the ProcessArgument to process_A, so the Argument for process_A is set to the name of the executable.
        The Execution Management daemon sets the ProcessArgument in StartupConfig.
            - In process_A, verify that there is no ProcessArgument settings in StartupConfig.
            - In process_B, verify that there are multiple ProcessArguments settings in StartupConfig.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_A and process_B is started.

            **Expected Result:**

                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.

        4. Testing SWS_EM_01072: verify the values of argumentcount and argumentvector when process_A is start.

            **Expected Result:**

                * Verify that the value of argumentcount is 1.
                * Verify that the executable file name is set at of argumentvector0.

        5. Testing SWS_EM_01012,SWS_EM_01078: verify the values of argumentcount and argumentvector when process_B is start.

            **Expected Result:**

                * Verify that the value of argumentcount ic 3.
                * Verify that the executable file name is set at of argumentvector0.
                * Verify that the "1st" is set at of argumentvector1.
                * Verify that the "2nd" is set at of argumentvector2.

        6. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        7. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070070_ExM_process_argument_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070070_ExM_process_argument_QT_report.xml
    :id: BT_070070_process_argument_QT
    :auto_suites:
    :auto_cases:
