070020_ExM_execution_states_QT
==============================

.. test_spec:: 070020_ExM_execution_states_QT
   :id: TS_BT_SIGTERM_handling
   :status: accepted
   :tests: SWS_EM_01055, SWS_EM_01314, SWS_EM_02278, SWS_EM_02298,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall check that the Execution Management daemon is able to send the SIGTERM signal to running child-processes under different situations.
    Since one important situation is to terminate a process even if it has not yet completely started (see [SWS_EM_01314]), and since terminating
    processes by the Execution Management happens only during state transitions, this means, that the state transition A shall be cancelled by the
    state transition B (see [SWS_EM_02298]).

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

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1
                - process_C
                    - reporting process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1
                    - Note: this configuration shall test [SWS_EM_01314], since no explicit ARXML configuration for "non-self terminating process".

            .. uml:: diagrams/deployment.puml

            .. uml:: diagrams/state_machines.puml

        **Business logic for applications**

            - stm_daemon_mock business logic
                - after started and sending the kRunning to the Execution Management it shall request the state transition /FunctionGroups/DefaultFG/On via the StateClient API.
                - the result of the transition is not relevant for this QT, since the current scope is the "execution state". See also note below.
                - after 5 seconds, it shall request the state transition /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/MachineFG via the StateClient API.
                    - this is mandatory in order to stop all processes from the minimal_platform, including the stm_daemon_mock itself.

            - process_A business logic
                - after process_A is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement graceful termination by catching the SIGTERM signal (see [SWS_EM_01055]),
                    - deployment of file "process_A_terminating.txt" after SIGTERM is received.

            - process_B business logic
                - after process_B is started, process_B does not report kRunning to the Execution Management.
                    - NOTE:since process_B does not report kRunning to the Execution Management, the state transition will remain in transition.
                    - deployment of the file "process_B_initializing.txt" after process_B is started.
                - process_B shall implement graceful termination by catching the SIGTERM signal,
                    - deployment of the file "process_B_terminating.txt" after SIGTERM is received.

            - process_C business logic
                - after process_C is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_C shall implement graceful termination by catching the SIGTERM signal (see [SWS_EM_01314]),
                    - deployment of the file "process_C_terminating.txt" after SIGTERM is received.


    **Test Case Design**

        In order to test the SIGTERM signal sent by the Execution Management, at least one state transition is needed, in order to first start
        process_A, process_B and process_C in scope of a FunctionGroup state, and then stop them, when transferring to another FunctionGroup state.

        The Execution Management daemon shall use the SIGTERM signal in order to request the process_A, process_B and process_C to gracefully stop.
        After that, those processes should terminate by themselves without any errors.

        .. note::
            the series of test cases within the ExM_execution_states_QT tests are at "Execution State" scope, which means, the states of the
            posix process, from the point of view of the posix process itself.

    **Test Steps**


        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns/starts stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests /FunctionGroups/DefaultFG/On to the Execution Management via the StateClient API.

            **Expected Result:**

                * process_A, process_B and process_C shall be started.
                * check existence of files: process_B_initializing.txt
                * no error shall be returned via the ExecutionClient API to process_A and process_C.

                .. note::
                    the reporting of the kRunning towards Execution Management as well as reaching the /FunctionGroups/DefaultFG/On successfully is out of scope of this QT.
                    the process_B is expected to never send the kRunning, and therefore the /FunctionGroups/DefaultFG/On state shall never be reached.

        4. Testing SWS_EM_01055, SWS_EM_01314, SWS_EM_02278, SWS_EM_02298: stm_daemon_mock requests /FunctionGroups/DefaultFG/Off to the Execution Management via the StateClient API.

            **Expected Result:**
                * SWS_EM_02298: the current state transition /FunctionGroups/DefaultFG/On was successfully cancelled.
                    * SWS_EM_02278: Test that the StateClient gets the return value kCancelled for /FunctionGroups/DefaultFG/On.
                * process_A, process_B and process_C shall be terminated by Execution Management.
                    * check existence of files:
                        * SWS_EM_01055: process_A_terminating.txt, process_B_terminating.txt
                        * SWS_EM_01314: process_C_terminating.txt

        5. stm_daemon_mock must request the /FunctionGroups/MachineFG via the StateClient API

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

    - cleaning all deployed files.
    - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 070020_ExM_execution_states_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070020_ExM_execution_states_QT_report.xml
    :id: BT_070020_execution_states_QT
    :auto_suites:
    :auto_cases: