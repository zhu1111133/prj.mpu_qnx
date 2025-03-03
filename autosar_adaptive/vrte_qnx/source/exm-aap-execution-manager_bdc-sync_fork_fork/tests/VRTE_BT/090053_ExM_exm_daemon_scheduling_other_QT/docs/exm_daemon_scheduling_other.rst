090053_ExM_exm_daemon_scheduling_other_QT
=========================================

.. test_spec:: 090053_ExM_exm_daemon_scheduling_other_QT
   :id: TS_BT_ExM_exm_daemon_scheduling_other
   :status: accepted
   :tests: SWS_EM_EXT_175205,SWS_EM_EXT_175206,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks that the scheduling configure to the Execution Management daemon and can be getting from the Execution Management daemon child processes.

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
                    ../../ExMConfigs/other_sched/docs/ExMConfig_other_sched.rst

            **Additional configuration**
                - process_A
                    - No change from Basis configuration.
                        - Note: this configuration shall test [SWS_EM_EXT_175205, SWS_EM_EXT_175206]

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Check the scheduling values of the Execution Management daemon.
                    - the scheduling policy value is SCHED_OTHER.
                    - the scheduling priority value is 0.
                    - Note: For QNX, SCHED_OTHER is mapping to SCHED_RR, so the scheduling priority value is 1.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon spawns and starts process_A with a state transition request from stm_daemon_mock to /FunctionGroups/DefaultFG/On.
        | process_A get the scheduling values set for the Execution Management daemon, and check that match ExMConfig.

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

                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.

        4. Testing SWS_EM_EXT_175205 SWS_EM_EXT_175206: process_A is get the Execution Management daemon Scheduling values.

            **Expected Result:**

                * Verify that the Execution Management daemon scheduling policy is SCHED_OTHER.
                * Verify that the Execution Management daemon scheduling priority is 0.
                * IMPORTANT: For QNX, the expected scheduling priority value is 1.

        5. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        6. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090053_ExM_exm_daemon_scheduling_other_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090053_ExM_exm_daemon_scheduling_other_QT_report.xml
    :id: BT_090053_ExM_exm_daemon_scheduling_other_QT
    :auto_suites:
    :auto_cases: