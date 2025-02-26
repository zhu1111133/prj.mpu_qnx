070080_ExM_scheduling_policy_QT
===============================

.. test_spec:: 070080_ExM_scheduling_policy_QT
   :id: TS_BT_scheduling_policy
   :status: accepted
   :tests: SWS_EM_01014, SWS_EM_01041, SWS_EM_01042, SWS_EM_01043,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC,PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test check the Execution Management is setting according to the process scheduling policy defined in the execution manifest is configuration.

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
                    - process_C
                - additional mappings:
                    - process_B
                        - /FunctionGroups/DefaultFG/On
                    - process_C
                        - /FunctionGroups/DefaultFG/On

                - process_A
                    - Note: Base configuration setting is RoundRobin. this configuration shall test [SWS_EM_01014][SWS_EM_01042]

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - FIFO, prio 1
                        - Note This configuration shall test [SWS_EM_01014][SWS_EM_01041]

                - process_C
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - Other, prio is not configured
                        - Note This configuration shall test [SWS_EM_01014][SWS_EM_01043]

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Check the setting value of the scheduling policy.
                    - the scheduling policy value is SCHED_RR.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Check the setting value of the scheduling policy.
                    - the scheduling policy value is SCHED_FIFO.
                - process_B shall implement graceful termination by catching the SIGTERM signal.

            - process_C business logic
                - after process_C is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Check the setting value of the scheduling policy.
                    - the scheduling policy value is SCHED_OTHER.
                - IMPORTANT:
                    - In the case of QNX, SCHED_OTHER is treated as SCHED_RR, and SCHED_RR is returned as a value, so conditional branching by ifdef is performed.
                - process_C shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A, process_B and process_C.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon spawns and starts process_A, process_B, and process_C with a state transition request from stm_daemon_mock to /FunctionGroups/DefaultFG/On.
        | The Execution Management daemon identifies the process scheduling policy specified in StartupConfig and ensures that it is set correctly for each process.
        |    - The scheduling policy of Process_A is SCHED_RR.
        |    - The scheduling policy of Process_B is SCHED_FIFO.
        |    - The scheduling policy of Process_C is SCHED_OTHER.
                - Note In case QNX, SCHED_OTHER is treated as SCHED_RR, so the scheduling policy of Process_C should be SCHED_RR.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_A, process_B and process_C are started.

            **Expected Result:**

                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.

        4. Testing SWS_EM_01014, SWS_EM_01042: verify the values of scheduling policy when process_A is start.

            **Expected Result:**

                * process_A verifies its own scheduling policy is SCHED_RR.

        5. Testing SWS_EM_01014, SWS_EM_01041: verify the values of scheduling policy when process_B is start.

            **Expected Result:**

                * process_B verifies its own scheduling policy is SCHED_FIFO.

        6. Testing SWS_EM_01014, SWS_EM_01043: verify the values of scheduling policy when process_C is start.

            **Expected Result:**

                * process_C verifies its own scheduling policy is SCHED_OTHER.
                * IMPORTANT: In QNX case SCHED_RR will be returned.

        7. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        8. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070080_ExM_scheduling_policy_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070080_ExM_scheduling_policy_QT_report.xml
    :id: BT_070080_ExM_scheduling_policy_QT
    :auto_suites:
    :auto_cases: