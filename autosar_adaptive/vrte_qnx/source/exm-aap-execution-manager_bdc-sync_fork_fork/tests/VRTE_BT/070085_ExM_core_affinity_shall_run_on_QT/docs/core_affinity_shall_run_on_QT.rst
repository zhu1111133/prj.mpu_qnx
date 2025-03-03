070085_ExM_core_affinity_shall_run_on_QT
========================================

.. test_spec:: 070085_ExM_core_affinity_shall_run_on_QT
   :id: TS_BT_core_affinity_shall_run_on
   :status: accepted
   :tests: SWS_EM_02104,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    | This test check the Execution Management is configures Core affinity to check whether the main thread of a process is bound to specific core.
    | The behavior checked by this test shallRunOn.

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
                - additional Processes:
                    - process_B
                - additional mappings:
                    - process_B
                        - /FunctionGroups/DefaultFG/On
                - additional Processor:
                    - ProcessorQT
                        - ProcessorCore0
                        - ProcessorCore1

                - process_A
                    - shallRunOn : non configured
                        - Note: This base configuration. this configuration shall test [SWS_EM_02104]

                - process_B
                    - shallRunOn : ProcessorCore1
                        - Note This configuration shall test [SWS_EM_02104]
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Check that the setting Core affinity.
                    - Since shallRunOn is not specified, get the cpu mask value of the own process and confirm that all mask values are available.
                        - Note: How to get and check the cpu mask value depends on the platform.
                            For Linux: Get the CPU mask value with sched_getaffinity(). Use CPU_ISSET() to check the mask value.
                            For QNX: Get the CPU mask value with ThreadCtl(). Use RMSK_ISSET() to check the mask value.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Check that the setting Core affinity.
                    - Since ProcessorCore1 is specified for shallRunOn, get the cpu mask value of own process and confirm that it is the same mask value as ARXML.
                        - Note: How to get and check the cpu mask value the same as for process_A.
                - process_B shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A and process_B.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon spawns and starts process_A and process_B with a state transition request from stm_daemon_mock to /FunctionGroups/DefaultFG/On.
        | The Execution Management daemon binds the process main thread to the specified core according to the Core affinity configured in StartupConfig, making sure it is set correctly for each process.
        | Based on the core affinity values defined in ARXML, the cpu mask values for process_A and process_B are take effect.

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

                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.

        4. Testing SWS_EM_02104: verify the values of cpu mask that process_A and process_B.

            **Expected Result:**

                * Verify that process_A's CPU mask is set to all available processor cores.
                * Verify that Process_B's CPU mask sets only ProcessorCore1.

        5. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        6. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070085_ExM_core_affinity_shall_run_on_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070085_ExM_core_affinity_shall_run_on_QT_report.xml
    :id: BT_070085_ExM_core_affinity_shall_run_on_QT
    :auto_suites:
    :auto_cases: