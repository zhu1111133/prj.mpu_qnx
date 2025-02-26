070063_ExM_stateclient_usage_restriction_QT
===========================================

.. test_spec:: 070063_ExM_stateclient_usage_restriction_QT
   :id: TS_BT_ExM_stateclient_usage_restriction
   :status: accepted
   :tests: SWS_EM_02297, SWS_EM_02279, SWS_EM_02278, SWS_EM_02542,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    This test shall check StateClient usage restriction due to the functionClusterAffiliation settings.

    **Selected Test Case Elicitation Methods**
        - Requirements-based Test Definition
        - Interface Tests

    **Pre-conditions**

        **Configuration:**

            **Base configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/generic_platform/generic_platform_case.rst
                    ../../common_models/dummy_ExMConfig.rst

            **Additional configuration**

                - process_A
                    - functionClusterAffiliation : nothing
                       Note: this configuration is default. it shall test [SWS_EM_02297]

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_A reports the kRunning to the Execution Management, it retrieves result of Machine State initial transition to Startup state via the StateClient API.
                    - the return value from the StateClient API is kCommunicationError.
                - after process_A retrieves result of Machine State initial transition to Startup state, it requests the state transition to DefaultFG::Verify via StateClient API.
                    - the return value from the StateClient API is kCommunicationError.
                - after state transition request error, process_A checks for ExecutionError configured for the state of the requested function group via the StateClient API.
                    - the return value from the StateClient API is kCommunicationError.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to DefaultFG::On via StateClient API to start process_A.
                - after 5 seconds, the stm_daemon_mock requests the state transition to DefaultFG::Off via StateClient API to terminate process_A.
                - the stm_daemon_mock shall wait until all other tests are performed and then request MachineFG::Shutdown via the StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A, by state transition request to DefaultFG::On.
        process_A invokes StateClient API , but the Execution Management shall refuse the request since functionClusterAffiliation is not configured to STATE_MANAGEMENT.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the MachineFG::Startup is started.

            **Expected Result:**
                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**
                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that MachineFG::Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to DefaultFG::On via the StateClient API, and therefore the process_A is started.

            **Expected Result:**
                * The return value from the ara::exec::StateClient::SetState shall not contain any error.
                * IMPORTANT: these results are not to be tested as part of this QT.

        4. Testing SWS_EM_02297: process_A requests to get a result of Machine State initial transition to Startup state via the StateClient API.

            **Expected Result:**
                * The return value from ara::exec::StateClient::GetInitialMachineStateTransitionResult is kCommunicationError.
                * Note: testing return error from SWS_EM_02279.

        5. Testing SWS_EM_02297: process_A requests the state transition to DefaultFG::Verify via the StateClient API.

            **Expected Result:**
                * The return value from ara::exec::StateClient::SetState is kCommunicationError.
                * Note: testing return error from SWS_EM_02278.

        6. Testing SWS_EM_02297: process_A requests to get a ExecutionError via the StateClient API.

            **Expected Result:**
                * The return value from ara::exec::StateClient::GetExecutionError is kCommunicationError.
                * Note: testing return error from SWS_EM_02542.

        7. stm_daemon_mock requests the state transition to DefaultFG::Off via the StateClient API.

            **Expected Result:**
                * process_A is terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

        8. stm_daemon_mock must request the state transition to MachineFG::Shutdown via the StateClient API.

            **Expected Result:**
                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**
        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070063_ExM_stateclient_usage_restriction_QT_report.xml
    :file: _test_reports/_bt_reports/070063_ExM_stateclient_usage_restriction_QT_report.xml
    :id: BT_070063_stateclient_usage_restriction_QT
    :auto_suites:
    :auto_cases: