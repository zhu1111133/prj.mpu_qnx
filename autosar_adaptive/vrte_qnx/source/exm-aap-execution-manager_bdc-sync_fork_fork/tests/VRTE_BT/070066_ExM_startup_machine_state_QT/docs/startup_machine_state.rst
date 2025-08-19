070066_ExM_startup_machine_state_QT
===================================

.. test_spec:: 070066_ExM_startup_machine_state_QT
   :id: TS_BT_ExM_startup_machine_state_QT
   :status: accepted
   :tests: SWS_EM_01023, SWS_EM_02241,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall check the behavior of Execution Management that self initiation of Machine State Startup transition and that completion.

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
                - Same as generic_platform.

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - stm_daemon_mock business logic
                - after started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after reports the kRunning to the Execution Management, it retrieves result of Machine State initial transition to Startup state via the StateClient API.
                    - the return value from the StateClient API is success.

            - process_A business logic
                - configured but won't startup in this test

    **Test Case Design**

        The initial transition state of MachineFG is Startup.
        The Execution Management daemon shall spawn and start stm_daemon_mock, by state transition request to /FunctionGroups/MachineFG/Startup.
        stm_daemon_mock retrieve the transition result of /FunctionGroups/MachineFG/Startup and verify that the transition to the Startup state was successful.

    **Test Steps**

        1. Testing SWS_EM_01023: Execution Management daemon is started. It parses the configuration and the /FunctionGroups/MachineFG/Startup state transition is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * Verify that the requests to transition to /FunctionGroups/MachineFG/Shutdown/Startup state in EXM log.

        2. stm_daemon_mock reports kRunning to the Execution Management demon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * The return value from the ExecutionClient API shall not contain any error.

        3. Testing SWS_EM_02241: stm_daemon_mock retrieve result of Machine State initial transition to Startup state via the StateClient API

            **Expected Result:**

                * The return value from the ara::exec::StateClient::GetInitialMachineStateTransitionResult shall not contain any error
                * Verify that the current state is /FunctionGroups/MachineFG/Startup in EXM log.

        4. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070066_ExM_startup_machine_state_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070066_ExM_startup_machine_state_QT_report.xml
    :id: BT_070066_startup_machine_state_QT
    :auto_suites:
    :auto_cases: