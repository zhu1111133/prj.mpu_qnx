090050_ExM_default_scheduling_config_QT
=======================================

.. test_spec:: 090050_ExM_default_scheduling_config_QT
   :id: TS_BT_default_scheduling_config_QT
   :status: accepted
   :tests: SWS_EM_EXT_184466, SWS_EM_EXT_184467, SWS_EM_EXT_184468, SWS_EM_01014, SWS_EM_01041, SWS_EM_01015, SWS_EM_EXT_216707,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks that the Execution Management daemon schedule is inherited if no (or partial) scheduling is configured in the process StartUpConfigration.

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
                    ../../ExMConfigs/round_robin_sched/docs/ExMConfig_round_robin_sched.rst

            **Additional configuration**
                - additional Processes
                    - process_B
                    - process_C
                    - process_D
                - additional mappings:
                    - process_B
                        - /FunctionGroups/DefaultFG/On
                    - process_C
                        - /FunctionGroups/DefaultFG/On
                    - process_D
                        - /FunctionGroups/DefaultFG/On

                - process_A
                    - FIFO, prio 20
                        - Note This configuration shall test [SWS_EM_01014][SWS_EM_01041][SWS_EM_01015]

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 30000 ms
                    - policy and prio is not configured
                        - Note This configuration shall test [SWS_EM_EXT_184466][SWS_EM_EXT_184467]

                - process_C
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 30000 ms
                    - FIFO, prio is not configured
                        - Note This configuration shall test [SWS_EM_EXT_184466][SWS_EM_EXT_184468]

                - process_D
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 30000 ms
                    - policy is not configured, prio 20
                        - Note This configuration shall test [SWS_EM_EXT_184467][SWS_EM_EXT_184468]

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Check the setting values of the scheduling followings.
                    - the scheduling policy value is SCHED_FIFO.
                    - the scheduling priority value is 20.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - process_[B-D] business logic
                - after process_[B-D] is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Check the setting values of the scheduling followings.
                    - the scheduling policy value is SCHED_RR.
                    - the scheduling priority value is 99.
                - process_[B-D] shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A and process_B.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon spawns and starts process_[A-D] with a state transition request from stm_daemon_mock to /FunctionGroups/DefaultFG/On.
        | The Execution Management daemon makes confirm to inherit the scheduling settings of the The Execution Management daemon if no process scheduling policy or priority is set.
        |   - The scheduling configuration set by process_[A-D] is followings.
        |       - process_A: It works with the scheduling configured in the startup configuration.
        |       - process_B: Since no scheduling is configured in the startup configuration, it inherits the Execution Management daemon's scheduling.
        |       - process_C: It inherits the scheduling of the Execution Management daemon because only the scheduling policy is configured in the startup configuration.
        |       - process_D: It inherits the Execution Management daemon's scheduling because only the scheduling priority is configured in the startup configuration.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_[A-D] are started.

            **Expected Result:**

                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.

        4. Testing SWS_EM_01014, SWS_EM_01041, SWS_EM_01015: verify the values of the scheduling policy and priority when process_A is started.

            **Expected Result:**

                * Verify that the scheduling policy of process_A is SCHED_FIFO.
                * Verify that the scheduling priority of process_A is 20.

        5. Testing SWS_EM_EXT_184466, SWS_EM_EXT_184467: verify the values of the scheduling policy and priority when process_B is started.

            **Expected Result:**

                * Verify that the scheduling policy of process_B is SCHED_RR.
                * Verify that the scheduling priority of process_B is 99.

        6. Testing SWS_EM_EXT_184466, SWS_EM_EXT_184468: verify the values of the scheduling policy and priority when process_C is started.

            **Expected Result:**

                * Verify that the scheduling policy of process_C is SCHED_RR.
                * Verify that the scheduling priority of process_C is 99.

        7. Testing SWS_EM_EXT_184467, SWS_EM_EXT_184468: verify the values of the scheduling policy and priority when process_D is started.

            **Expected Result:**

                * Verify that the scheduling policy of process_D is SCHED_RR.
                * Verify that the scheduling priority of process_D is 99.

        8. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        9. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090050_ExM_default_scheduling_config_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090050_ExM_default_scheduling_config_QT_report.xml
    :id: BT_090050_default_scheduling_config_QT
    :auto_suites:
    :auto_cases:
