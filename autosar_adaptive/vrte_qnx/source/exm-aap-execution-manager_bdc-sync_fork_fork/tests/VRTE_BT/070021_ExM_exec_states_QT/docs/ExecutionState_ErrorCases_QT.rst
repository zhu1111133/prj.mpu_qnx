070021_ExM_exec_states_QT
==============================

.. test_spec:: 070021_ExM_exec_states_QT
   :id: TS_BT_ExecutionState_ErrorCases
   :status: accepted
   :tests: SWS_EM_02243, SWS_EM_01403, SWS_EM_01401,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall check that the Execution Management daemon can interact with the spawned processes via the ExecutionClient API.
    No state transition needed.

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
        - Interface Test: ExecutionClient API

    **Pre-conditions**

        **Configuration:**

            **Base configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/minimal_platform/minimal_platform_case.rst
                    ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

            **Additional configuration**
                - aditional Processes
                    - process_B
                - additional mappings:
                    - process_B
                        - /FunctionGroups/MachineFG/Startup

                - process_B
                    - non-reporting process
                        - Note: this configuration shall test [SWS_EM_01403]
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

            .. uml:: diagrams/deployment.puml

            .. uml:: diagrams/state_machines.puml

        **Business logic for applications**

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/MachineFG via the StateClient API.
                    - this is mandatory in order to stop all processes from the minimal_platform, including the stm_daemon_mock itself.

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - the return value from the ExecutionClient API shall not contain any error.
                    - IMPORTANT:
                        - ExecutionClient API doesn't give any other option than to allow the process to send info only about its ExecutionState.
                        - therefore, SWS_EM_01401 is tested indirectly.
                - after 2 seconds, process_A shall report again kRunning to the Execution Management.
                    - an error return value via the ExecutionClient API is expected.
                    - this shall test SWS_EM_02243

            - process_B business logic
                - after process_B is started by Execution Management it shall wait 3 seconds and report kRunning via the ExecutionClient API.
                    - since this is a non-reporting processes, this shall test SWS_EM_01403


    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A and process_B.

        Since process_B is a non-reporting process, at the moment that it is spawned, it shall be considered by the Execution Management as running.
        So that whenever the process_A reports the kRunning the state transition /FunctionGroups/MachineFG/Startup shall be reached successfully.

        After the both processes will send the kRunning using the ExecutionClient API (second time for process_A and first time for process_B).
        In both cases a different reaction and return value from the Execution Management is expected.


    **Test Steps**


        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns/starts process_A, process_B and stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. Testing SWS_EM_01401: process_A reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * Explicit test of return value from ExecutionClient API or verify existence of the file process_A_running_1.txt
                * Verify the the /FunctionGroups/MachineFG/Startup was reached.

        3. Testing SWS_EM_02243: The process_A shall report again kRunning via the ExecutionClient API.

            **Expected Result:**

                * Since process_A is no longer in Process-State "Starting",
                * Execution Management shall return kInvalidTransition via ara::exec::ExecutionClient::ReportExecutionState

        4. Testing SWS_EM_01403: The process_B shall report kRunning via the ExecutionClient API.

            **Expected Result:**

                * Since process_B is a non-reporting process,
                * Execution Management shall return kCommunicationError via ara::exec::ExecutionClient::ReportExecutionState

        5. stm_daemon_mock must request the /FunctionGroups/MachineFG via the StateClient API

            **Expected Result:**

                * process_A, process_B and stm_daemon_mock itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070021_ExM_exec_states_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070021_ExM_exec_states_QT_report.xml
    :id: BT_070021_exec_states_QT
    :auto_suites:
    :auto_cases: