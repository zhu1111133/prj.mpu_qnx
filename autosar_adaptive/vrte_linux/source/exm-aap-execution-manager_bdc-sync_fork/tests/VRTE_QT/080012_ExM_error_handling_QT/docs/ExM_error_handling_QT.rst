080012_ExM_error_handling_QT
============================

.. test_spec:: 080012_ExM_error_handling_QT
   :id: TS_BT_error_handling
   :status: accepted
   :tests: SWS_EM_02547, SWS_EM_02548, SWS_EM_02292,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    This test verifies the API that converts execution management API responses to exception and obtains error information.

    **Selected Test Case Elicitation Methods**
        - Requirements-based Test Definition
        - Interface Tests

    **Pre-conditions**

        **Configuration:**

            **Base configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/minimal_platform/minimal_platform_case.rst
                    ../../common_models/dummy_ExMConfig.rst

            **Additional configuration**
                - none

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - the return value from the ExecutionClient API shall not contain any error.
                - after a few seconds, process_A has to report to the Execution Management the kRunning via the ExecutionClient API again.
                    - the return value from the ExecutionClient API is kInvalidTransition.
                - process_A throws the error from the ExecutionClient API as exceptions using the ExecErrorDomain API.
                    - after catching the exception, checks the error information as follows:
                        - error value: kInvalidTransition
                        - support data: thrown value
                        - domain name: "Exec"
                        - corresponding message: const char* type
                            - Note: Since the message itself is not defined by the SWS specifications, check the type.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to DefaultFG::On via StateClient API to start process_A.
                - after a few seconds, the stm_daemon_mock requests the state transition to DefaultFG::Off via StateClient API to terminate process_A.
                - the stm_daemon_mock shall wait until all other tests are performed and then request MachineFG::Shutdown via the StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon shall spawn and start the process_A, by state transition request to DefaultFG::On.
        | The process_A reports kRunning twice. The first time it succeeds, the second time it fails.
        | The error code returned when it fails for the second time is converted to exception handling by the ExecErrorDomain API.
        | Caught exceptions are verified for the following values:

            - error value
            - support data
            - domain name
            - corresponding message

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

                * verify that the current state is DefaultFG::On in EXM log.

        4. process_A reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * the Execution Management daemon receives the kRunning from process_A.
                * IMPORTANT: Testing that DefaultFG::On is successfully reached is not mandatory, since is out of scope for this QT.

        5. process_A reports kRunning to the Execution Management daemon again.

            **Expected Result:**

                * the return value from ara::exec::ExecutionClient::ReportExecutionState is kInvalidTransition.
                * verify that the Execution Management daemon shall detect a state transition error in EXM log.

        6. Testing SWS_EM_02547, SWS_EM_02548, SWS_EM_02292 : process_A makes an error code and throws an exception of type ara::exec::ExecException.

            **Expected Result:**

                * verify that the processing inside the try block is interrupted and not executed after throwing an exception.
                * verify that ara::Exec::GetExecErrorDomain returns a reference to the global ExecErrorDomain object.
                * verify that caught value is following:
                    * error value is thrown value(kInvalidTransition).
                    * support data is thrown value.
                    * corresponding message type is const char*.
                    * domain name is "Exec".
                        * Note: domain name is from SWS_EM_02292.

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


.. test-file:: 080012_ExM_error_handling_QT_report.xml
    :file:  _test_reports/_bt_reports/080012_ExM_error_handling_QT_report.xml
    :id: BT_080012_error_handling_QT
    :auto_suites:
    :auto_cases: