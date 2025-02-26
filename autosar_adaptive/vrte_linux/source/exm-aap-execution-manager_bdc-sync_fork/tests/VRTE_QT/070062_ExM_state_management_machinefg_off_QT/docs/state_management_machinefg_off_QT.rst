070062_ExM_state_management_machinefg_off_QT
============================================

.. test_spec:: 070062_ExM_state_management_machinefg_off_QT
   :id: TS_BT_state_management_machinefg_off
   :status: accepted
   :tests: SWS_EM_01067, SWS_EM_02549,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    This test shall check the Function Group state transition behavior via the StateClient API.
    Also, this test check the error behavior for state transition request to MachineFG:Off.

    **Selected Test Case Elicitation Methods**
        - Requirements-based Test Definition
        - Interface Tests

    **Pre-conditions**

        **Configuration:**

            **Basis configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/generic_platform/generic_platform_case.rst
                    ../../common_models/dummy_ExMConfig.rst

            **Additional configuration**
                - none

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement gracefull termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to DefaultFG::On via StateClient API to start process_A.
                - after the state transition to DefaultFG::On, stm_daemon_mock requests the state transition to MachineFG::Off via the StateClient API.
                    - the return value from the StateClient API is kInvalidTransition.
                - the stm_daemon_mock requests the state transition to DefaultFG::Off via StateClient API to terminate process_A.
                - the stm_daemon_mock requests the state transition to MachineFG::Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A, by state transition request to DefaultFG::On.
        Also, the Execution Management shall refuse state transition request to MachineFG::Off.
        Verify from the EXM daemon log messages that each functional group's state transition was successful and the current state was set properly.
        The stm_daemon shall verify the function group state transition and state transition errors using StateClient API.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the MachineFG::Startup is started.

            **Expected Result:**

                * The Execution Management daemon starts stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that MachineFG::Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_01067: stm_daemon_mock requests the state transition to DefaultFG::On via the StateClient API, and therefore the process_A is started.

            **Expected Result:**
                * The return value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that the current state is DefaultFG::On in EXM log.

        4. Testing SWS_EM_02549: stm_daemon_mock requests the state transition to MachineFG::Off via the StateClient API.

            **Expected Result:**

                * The return value from ara::exec::StateClient::SetState is kInvalidTransition.

        5. Testing SWS_EM_01067: stm_daemon_mock requests the state transition to DefaultFG::Off via the StateClient API, and therefore the process_A is terminated.

            **Expected Result:**

                * The return value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that the current state is DefaultFG::Off in EXM log.

        6. stm_daemon_mock must request the state transition to MachineFG::Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself is terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.


    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 070062_ExM_state_management_machinefg_off_QT_report.xml
    :file: _test_reports/_bt_reports/070062_ExM_state_management_machinefg_off_QT_report.xml
    :id: BT_070062_state_management_machinefg_off_QT
    :auto_suites:
    :auto_cases: