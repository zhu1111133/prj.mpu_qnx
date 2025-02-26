070035_ExM_unexpectedly_terminated_process_QT
=============================================

.. test_spec:: 070035_ExM_unexpectedly_terminated_process_QT
   :id: TS_BT_ExM_unexpectedly_terminated_process
   :status: accepted
   :tests: SWS_EM_01309, SWS_EM_02544, SWS_EM_02545, SWS_EM_02546,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, DD_STATE_TRANSITION_UNDEFINED_FGS, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks the error handling from Execution Management towards State Management if an unexpected termination of a process occurs outside a state transition.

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
        - Interface Tests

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
                        - /FunctionGroups/DefaultFG/Verify
                    - process_C
                        - /FunctionGroups/MachineFG/Startup

                - process_B
                    - Self-terminating process
                    - Note: this tests that self-terminating processes are correctly handled 
                      when terminating by themselves (not treated as unexpected termination)

                - process_C
                    - non-self terminating process
                    - Note: this test that the callback function of stateClient is invoked when the MachineFG process terminated abnormally.

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_A reports kRunning, it terminates with EXIT_FAILURE.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_B reports kRunning, it terminates with EXIT_SUCCESS.             

            - process_C business logic
                - after process_C is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_C reports kRunning, it terminates with EXIT_FAILURE.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after reporting the kRunning to the Execution Management it shall request the state transition /FunctionGroups/DefaultFG/Verify via the StateClient API.
                    - check that Verify state was set (SetState is ok).
                    - check that no ExecutionError was issued.
                - after checking Verify state, it shall request the state transition /FunctionGroups/DefaultFG/On via the StateClient API.
                    - check that On state was set (SetState is ok).
                    - check that the value of ExecutionError for FunctionGroup "DefaultFG" is 1.
                        - This shall test SWS_EM_01309.
                - the stm_daemon_mock verifies that the StateClient callback functions are called for DefaultFG and MachineFG.
                - the stm_daemon_mock requests /FunctionGroups/DefaultFG/Off from the StateClient callback function.
                    - check that Off state was set (SetState is ok).
                    - check that no ExecutionError was issued.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/MachineFG/Shutdown via the StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        This test verifies the validity of the behavior when a process self-terminates after entering the RUNNING state.
        * process_A: non-self terminating process self-terminates after kRunning notification. DefaultFG is set to 'Undefined Function Group State' and ExecutionError is set and callback function of stateClient is called.
        * process_B: self terminating process self-terminates after kRunning notification. That is correct behavior and the state transition will succeed.
        * process_C: non-self terminating process self-terminates after kRunning notification. MachineFG is set to 'Undefined Function Group State' and ExecutionError is set and callback function of stateClient is called.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * The Execution Management daemon spawns/starts Process_C.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock and process_C reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock and process_C.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. The stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API.

            **Expected Result:**
                * The state transition to /FunctionGroups/DefaultFG/Verify succeeded.
                * The Execution Management daemon spawns/starts process_B.

        4. process_B reports kRunning to the Execution Management demon.

            **Expected Result:**
                * The Execution Management daemon receives the kRunning from process_B.
                * process_B is in running process state.

        5. Testing correct handling of Self-terminating processes: process_B terminates with no error.

            **Expected Result:**
                * The Execution Management daemon doesn't report any error for process_B.
                * Log "Successfully changed to state TERMINATED for Process process_B with id=2" has been generated by Execution Management.

        6. The stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API.

            **Expected Result:**
                * The state transition to /FunctionGroups/DefaultFG/On succeeded.
                * The Execution Management daemon spawns/starts process_A.

        7. process_A reports kRunning to the Execution Management demon.

            **Expected Result:**
                * The Execution Management daemon receives the kRunning from process_A.
                * process_A is in running process state.

        8. Testing SWS_EM_01309: process_A terminates unexpectedly and the DefaultFG is set to 'Undefined Function Group State'.

            **Expected Result:**

                * Log "ProcessDriverBase::handleTermination - Unexpected termination for process with appId = 1" has been generated by Execution Management.
                * Log "FGM::FuncGroup::HandleAppInstStatusChange() - FuncGroup is now in error state due to the unexpected termination outside of a state transition for app with appId = 1" has been generated by Execution Management.

        9. Testing SWS_EM_01309, SWS_EM_02544, SWS_EM_02545, SWS_EM_02546: call the StateCallback.

            **Expected Result:**

                * Verify The StateClient callback for /FunctionGroups/DefaultFG was called.
                * Verify The ExecutionError error value is 1(default value).

        10. Testing SWS_EM_01309: stm_daemon_mock requests to get a ExecutionError via the StateClient API.

            **Expected Result:**

                * The ExecutionError error value is 1.

        11. The stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**
                * The state transition to /FunctionGroups/DefaultFG/Off succeeded.
                
        12. Testing SWS_EM_01309: stm_daemon_mock requests to get a ExecutionError via the StateClient API.

            **Expected Result:**

                * The ExecutionError doesn't obtained.

        13. Testing SWS_EM_01309: process_C terminates unexpectedly and the MachineFG is set to 'Undefined Function Group State'.

            **Expected Result:**

                * Log "ProcessDriverBase::handleTermination - Unexpected termination for process with appId = 1" has been generated by Execution Management.
                * Log "FGM::FuncGroup::HandleAppInstStatusChange() - FuncGroup is now in error state due to the unexpected termination outside of a state transition for app with appId = 1" has been generated by Execution Management.

        14. Testing SWS_EM_01309, SWS_EM_02544, SWS_EM_02545, SWS_EM_02546: call the StateCallback.

            **Expected Result:**

                * Verify The StateClient callback for /FunctionGroups/MachineFG was called.
                * Verify The ExecutionError error value is 1(default value).

        15. Testing SWS_EM_01309: stm_daemon_mock requests to get a ExecutionError via the StateClient API.

            **Expected Result:**

                * The ExecutionError error value is 1.

        16. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * Verify the stm_daemon_mock terminated.
                * IMPORTANT: stm_daemon_mock is stopped by a state transition from an Undefined Function Group State to MachineFG/Shutdown.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.



.. test-file:: 070035_ExM_unexpectedly_terminated_process_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070035_ExM_unexpectedly_terminated_process_QT_report.xml
    :id: BT_070035_unexpectedly_terminated_process_QT
    :auto_suites:
    :auto_cases: