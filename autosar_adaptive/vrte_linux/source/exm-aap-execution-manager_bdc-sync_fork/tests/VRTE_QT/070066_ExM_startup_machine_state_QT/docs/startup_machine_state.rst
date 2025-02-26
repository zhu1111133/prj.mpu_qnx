070066_ExM_startup_machine_state_QT
===================================

.. test_spec:: 070066_ExM_startup_machine_state_QT
   :id: TS_BT_ExM_startup_machine_state_QT
   :status: accepted
   :tests: SWS_EM_01023, SWS_EM_02241,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    This test shall check the behavior of Execution Management that self initiation of Machine State Startup transition and that completion.

    **Selected Test Case Elicitation Methods**
        - Requirements-based Test Definition

    **Pre-conditions**

        **Configuration:**

            **Base configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/generic_platform/generic_platform_case.rst
                    ../../common_models/dummy_ExMConfig.rst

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
        The Execution Management daemon shall spawn and start stm_daemon_mock, by state transition request to MachineFG::Startup.
        stm_daemon_mock retrieve the transition result of MachineFG::Startup and verify that the transition to the Startup state was successful.

    **Test Steps**

        1. Testing SWS_EM_01023: Execution Management daemon is started. It parses the configuration and the MachineFG::Startup state transition is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * Verify that the requests to transition to MachineFG::Startup state in EXM log.

        2. stm_daemon_mock reports kRunning to the Execution Management demon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * The return value from the ExecutionClient API shall not contain any error.

        3. Testing SWS_EM_02241: stm_daemon_mock retrieve result of Machine State initial transition to Startup state via the StateClient API

            **Expected Result:**

                * The return value from the ara::exec::StateClient::GetInitialMachineStateTransitionResult shall not contain any error
                * Verify that the current state is MachineFG::Startup in EXM log.

        4. stm_daemon_mock must request the state transition to MachineFG::Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070066_ExM_startup_machine_state_QT_report.xml
    :file: _test_reports/_bt_reports/070066_ExM_startup_machine_state_QT_report.xml
    :id: BT_070066_startup_machine_state_QT
    :auto_suites:
    :auto_cases: