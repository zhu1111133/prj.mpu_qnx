090070_EXM_limit_max_processes_QT
=====================

.. test_spec:: 090070_EXM_limit_max_processes_QT
   :id: TS_BT_EXM_limit_max_processes_QT
   :status: accepted
   :tests: SWS_EM_EXT_239951,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test verifies that the process can spawn up to its maximum number.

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

                    ../../common_models/minimal_platform/minimal_platform_case.rst
                    ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

            **Additional configuration**
                - additional Processes
                    - process_[001-198]
                - additional mappings:
                    - process_[001-198]
                        - DefaultFG::On
                        - DefaultFG::Verify
                - process_[001-198]
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

            **Reduced configuration**
                - reduced Processes
                    - process_A

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

             - stm_daemon_mock business logic
                - after stm_daemon_mock has started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to DefaultFG::On via StateClient API to start process_[001-198].
                - after 1 seconds wait,  requests the state transition to DefaultFG::Off via StateClient API to stop process_[001-198].
                - after reaching DefaultFG:Off, it shall request the state transition MachineFG::Shutdown via the StateClient API.
                - IMPORTANT:
                    - this is mandatory in order to stop all processes from the minimal_platform, including the stm_daemon_mock itself.


            - process_[001-198] business logic
                - after process is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_[001-198] shall implement gracefull termination by catching the SIGTERM signal.
                - Note: A total of 200 processes are spawned including stm_daemon_mock and Execution Management

    **Test Case Design**

        The Execution Management daemon shall spawn and start all the processes.
        The total number of processes to be spawned is 200 (including Execution Management daemon and stm_daemon_mock).
        Therefore all the processes are a child-process from the Execution Management daemon.


    **Test Steps**


        1. Execution Management daemon is started. It parses the configuration and the MachineFG::Startup state transition is started.

            **Expected Result:**

                * The Execution Management daemon spawns/starts stm_daemon_mock.
                * IMPORTANT: these result is not to be tested as part of this QT.


        2. Testing SWS_EM_EXT_239951: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API.

            **Expected Result:**

                * Set state request to /FunctionGroups/DefaultFG/On doesn't return an error.
        
        3. Testing SWS_EM_EXT_239951: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Set state request to /FunctionGroups/DefaultFG/Off doesn't return an error.

        4. stm_daemon_mock must request the /FunctionGroups/MachineFG/Shutdown via the StateClient API

            **Expected Result:**

                * Transition to /FunctionGroups/MachineFG/Shutdown is successful.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090070_EXM_limit_max_processes_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090070_EXM_limit_max_processes_QT_report.xml
    :id: 090070_EXM_limit_max_processes_QT
    :auto_suites:
    :auto_cases: