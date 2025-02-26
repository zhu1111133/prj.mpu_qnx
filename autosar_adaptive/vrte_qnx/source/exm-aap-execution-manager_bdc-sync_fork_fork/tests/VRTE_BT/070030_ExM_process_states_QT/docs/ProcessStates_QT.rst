070030_ExM_process_states_QT
============================

.. test_spec:: 070030_ExM_process_states_QT
   :id: TS_BT_ProcessStates
   :status: accepted
   :tests: SWS_EM_01002, SWS_EM_01003, SWS_EM_01004, SWS_EM_01402, SWS_EM_01404, SWS_EM_01006,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall check how the Execution Management handles the "Process State" of a posix process internally (Execution Management business logic)
    during the completely life cycle of a posix process.

    .. note::
        The Execution States are the process-states from the posix process from the view of the posix process.
        The Process States represents how the Execution Management traces/mirrors internally the posix process state.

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
                - aditional Processes
                    - process_B
                - additional mappings:
                    - process_B
                        - /FunctionGroups/DefaultFG/On

                - process_B
                    - non-reporting process
                        - Note: this configuration shall test [SWS_EM_01402]
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

            .. uml:: diagrams/deployment.puml

            .. uml:: diagrams/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_A deploys the file "process_A_running.txt" after reporting kRunning.
                - process_A shall implement graceful termination by catching the SIGTERM signal,
                    - deployment of file "process_A_terminating.txt" after SIGTERM is received.

            - process_B business logic
                - after process_B is started deploys the file "process_B_running.txt".
                    - note: process_B is a non-reporting process, therefore no kRunning report via ExecutionClient API.
                - process_B shall implement graceful termination by catching the SIGTERM signal,
                    - deployment of file "process_B_terminating.txt" after SIGTERM is received.

            - stm_daemon_mock business logic
                - after started and sending the kRunning to the Execution Management, it waits 5 seconds and then shall request the state transition /FunctionGroups/DefaultFG/On via the StateClient API.
                    - the result of the transition is not relevant for this QT, since the current scope is the "process states" of process_A and process_B.
                    - verify the existence of the files: process_A_running.txt and process_B_running.txt
                - after 8 seconds, it shall request the state transition /FunctionGroups/DefaultFG/Off via the StateClient API.
                    - verify the existence of the files: process_A_terminating.txt and process_B_terminating.txt
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/MachineFG via the StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including stm_daemon_mock itself.


    **Test Case Design**

        The Execution Management daemon shall spawn, start and -during the next state transition- stop the process_A and process_B.

        The Execution Management shall properly internally trace the different "Process States" from process_A and process_B according to AUTOSAR specifications.


    **Test Steps**


        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns/starts stm_daemon_mock.
                * note: if stm_daemon_mock reports kRunning, or if /FunctionGroups/MachineFG/Startup is reached is not relevant for this QT.

        2. Testing SWS_EM_01002: the process_A and process_B are known by Execution Management, but not yet created.

            **Expected Result:**

                * Verify process_A status IDLE in EXM log
                * Verify that there is no posix process "process_A" running
                * Verify process_B status IDLE in EXM log
                * Verify that there is no posix process "process_B" running

        3. Testing SWS_EM_01003: stm_daemon_mock requests the /FunctionGroups/DefaultFG/On via the StateClient API, and therefore process_A and process_B will came to live.

            **Expected Result:**

                * Verify process_A status STARTING in EXM log
                * process_A is started by Execution Management.
                * Verify process_B status STARTING in EXM log
                * process_B is started by Execution Management.

        4. Testing SWS_EM_01402: for process_B, the Running state comes automatically, since is a non-reporting process

            **Expected Result:**

                * Verify existence of file: process_B_running.txt
                * Verify process_B status RUNNING in EXM log

        5. Testing SWS_EM_01004: process_A shall reach the Running process state.

            **Expected Result:**

                * Verify existence of file: process_A_running.txt
                * Verify process_A status RUNNING in EXM log

                note: if the /FunctionGroups/DefaultFG/On state is reached is not relevant for this QT.

        6. Testing SWS_EM_01404: stm_daemon_mock requests the /FunctionGroups/DefaultFG/Off via the StateClient API. Execution Management will request process_A and process_B to stop.

            **Expected Result:**

                * Verify existence of file: process_A_terminating.txt
                * Verify process_A status TERMINATING in EXM log
                * Verify existence of file: process_B_terminating.txt
                * Verify process_B status TERMINATING in EXM log

        7. Testing SWS_EM_01006: process_A and process_B shall terminate and the Execution Management shall recognize that.

            **Expected Result:**

                * Verify that posix process "process_A" does no longer exists
                * Verify process_A status TERMINATED in EXM log
                * Verify that posix process "process_B" does no longer exists
                * Verify process_B status TERMINATED in EXM log

                note: if the /FunctionGroups/DefaultFG/Off state is reached is not relevant for this QT.

        8. stm_daemon_mock must request the /FunctionGroups/MachineFG via the StateClient API

            **Expected Result:**

                * process_A, process_B and stm_daemon_mock itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.


    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 070030_ExM_process_states_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070030_ExM_process_states_QT_report.xml
    :id: BT_070030_process_states_QT
    :auto_suites:
    :auto_cases: