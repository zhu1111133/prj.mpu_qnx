070065_ExM_machine_configuration_QT
===================================

.. test_spec:: 070065_ExM_machine_configuration_QT
   :id: TS_BT_machine_configuration
   :status: accepted
   :tests: SWS_EM_01107, SWS_EM_01013, SWS_EM_01033, SWS_EM_01110,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall check the execution of a specific Modelled Process according to the FunctionGroup and FunctionGroupState configurations defined in the Execution Manifest.
    Also, this test check the off state as initial FunctionGroupState.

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
                        - /FunctionGroups/DefaultFG/Verify

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml
        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_A deploys the file "process_A_running.txt" after reporting kRunning.
                - process_A shall implement graceful termination by catching the SIGTERM signal.
                    - deployment of file "process_A_terminating.txt" after SIGTERM is received.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_B deploys the file "process_B_running.txt" after reporting kRunning.
                - process_B shall implement graceful termination by catching the SIGTERM signal.
                    - deployment of file "process_B_terminating.txt" after SIGTERM is received.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A.
                    - verify existence of file "process_A_running.txt".
                    - verify no existence of file "process_B_running.txt".
                - after the state transition to /FunctionGroups/DefaultFG/On, stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API to start process_B.
                    - verify existence of file "process_B_running.txt".
                    - verify no existence of file "process_A_terminating.txt".
                - after the state transition to /FunctionGroups/DefaultFG/Verify, stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API to terminates process_A and process_B.
                    - verify existence of file "process_A_terminating.txt".
                    - verify existence of file "process_B_terminating.txt".
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/MachineFG via the StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.


    **Test Case Design**

        Verify the process starts and stops according to the FunctionGroup and FunctionGroupState configurations and state transitions defined in the Execution Manifest.
        To verify this case, we are using process_A and process_B defined in FunctionGroup DefaultFG.
        Also, in the initial transition of the Execution Manager, we verify that the initial state of DefaultFG is the Off state, since process_A and process_B are not started.

    **Test Steps**


        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached and is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_01110: verify current state of DefaultFG.

            **Expected Result:**

                * Verify that the current state is /FunctionGroups/DefaultFG/Off in EXM log.

        4. Testing SWS_EM_01013,SWS_EM_01033,SWS_EM_01107: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API.

            **Expected Result:**

                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.
                * Verify existence of file: process_A_running.txt
                * Verify no existence of file: process_B_running.txt
                * The return value from the ara::exec::StateClient::SetState shall not contain any error.

        5. Testing SWS_EM_01013,SWS_EM_01033,SWS_EM_01107: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API.

            **Expected Result:**

                * Verify that the current state is /FunctionGroups/DefaultFG/Verify in EXM log.
                * Verify existence of file: process_B_running.txt
                * Verify no existence of file: process_A_terminating.txt
                * The return value from the ara::exec::StateClient::SetState shall not contain any error.

        6. Testing SWS_EM_01013,SWS_EM_01107: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Verify that the current state is /FunctionGroups/DefaultFG/Off in EXM log.
                * Verify existence of file: process_A_terminating.txt
                * Verify existence of file: process_B_terminating.txt
                * The return value from the ara::exec::StateClient::SetState shall not contain any error.

        7. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.


    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070065_ExM_machine_configuration_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070065_ExM_machine_configuration_QT_report.xml
    :id: BT_070065_machine_configuration_QT
    :auto_suites:
    :auto_cases: