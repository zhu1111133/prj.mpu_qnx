090013_EXM_UCM_rollback_fail_QT
===================================

.. test_spec:: 090013_EXM_UCM_rollback_fail_QT
   :id: TS_BT_EXM_UCM_rollback_fail_QT
   :status: accepted
   :tests: SWS_EM_EXT_100113
   :tags: test_req_based

    This test checks that kNoExmConfiguration unrecoverable state error is correctly set and received by any ProcessStateClient and ProcessDataBaseClient instance when a UCM rollback fails.
    This test mainly checks for the following:
        - Removing process configurations.
        - Reloading of not found /corrupted configuration fails.
        - Any ProcessStateClient and ProcessDataBaseClient instance retrieves kNoExmConfiguration when requesting any API after UCM rollback fails.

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

        **Configurations:**

            **Before Reload Configuration**

                **Base configuration**
                    .. toctree::
                        :maxdepth: 1

                        ../../common_models/minimal_platform/minimal_platform_case.rst
                        ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

                **Additional configuration**
                        - PHMMock
                            - process to mock PHM, which contains a ProcessStateClient and a ProcessDataBaseClient instance
                            - configuration for this was used from the minimal platform, the same as "process_A"
                            - FUNCTION-CLUSTER-AFFILIATION is set to PLATFORM_HEALTH_MANAGEMENT

                        - additional mappings:
                            - PHMMock
                                - /FunctionGroups/MachineFG/Startup

                    .. uml:: diagrams/deployment/deployment.puml
                    .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**
             - PHMMock business logic
                - after PHMMock is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - it further instantiate and initializes a ProcessDataBaseClient and a ProcessStateClient object.
                - further on, PHMMock waits for UCM to set kNoExmConfiguration unrecoverable state error. Waiting time is set to 30s to make sure UCM has time to set the error.
                - PHMMock calls ProcessDataBaseClient::GetIdByProcess() and retrieves kNoExmConfiguration error.
                - PHMMock calls ProcessStateClient::GetNextChangedPosixProcess() and retrieves kNoExmConfiguration error.
                - PHMMock shall implement graceful termination by catching the SIGTERM signal.

             - process_A business logic
                - after process_A is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

             - stm_daemon_mock business logic
                - after stm_daemon_mock is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API
                    - Monitor the files in "/proc" to verify that posix process "process_A" is running
                    - NOTE: the file structure to be checked differs depending on the platform.
                        - Linux: "/proc/(pid)/status"
                        - QNX: "/proc/(pid)/exefile"
                - stm_daemon_mock removes "exm__SWCL_ExM_QT_flatcfg.bin" and triggers a UCM request with Message::Action::kUpdate and Message::UpdateContext::kActivate.
                    - NOTE: This request is expected to fail because of no configuration available.
                - after triggering UCM, stm_daemon_mock waits for a response from the Execution Management.
                    - check the argument values of UCM response.
                - further on stm_daemon_mock moves a wrong configuration to location and triggers another UCM request with Message::Action::kUpdate and Message::UpdateContext::kRollback.
                    - wrong configuration is copied at /opt/vrte/tests/VRTE_BT/090013_EXM_UCM_rollback_fail_QT/reload_090013/daemons/exm/etc/ecu-cfg/ar-21-11/exm__SWCL_ExM_QT_flatcfg.bin
                    - NOTE: This request is expected to fail again because of wrong configuration.
                - after triggering UCM again,stm_daemon_mock waits for a response from the Execution Management.
                    - check the argument value of UCM response.
                 - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API
                    - verify that posix process "process_A" does no longer exists.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | the Execution Management spawns the stm_daemon_mock and PHMMock by state transition request to /FunctionGroups/MachineFG/Startup.
        | stm_daemon_mock requests a state transition of DefaultFG to On and process_A is started.
        |     - this will check that a correct configuration is in place before reloading wrong ones.
        | stm_daemon_mock triggers a UCM kUpdate request after deleting the configuration and Execution Management will report error for no configuration available.
        | after the UCM response, stm_daemon_mock copies a corrupted configuration to location and triggers another UCM request with Message::Action::kUpdate and Message::UpdateContext::kRollback.
        |     - this will fail again as the new configuration is corrupted.
        |     - this will check that UCM is setting kNoExmConfiguration unrecoverable state error.
        | Following processes are used for this test:
        |   - stm_daemon_mock: requests state transitions and also has a ucm client object through which it requests reloads of new configurations.
        |   - PHMMock : has a ProcessDataBaseClient and a ProcessStateClient object and checks for kNoExmConfiguration unrecoverable state error.
        |   - process_A : Process is just to test that the system works correct when correct configuration is loaded at startup.


    **Test Steps**

        1. Execution Management daemon is started, parses the given correct configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns and starts stm_daemon_mock and PHMMock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. PHMMock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from PHMMock.
                * Test that no error value is returned to PHMMock via ExecutionClient API.

        3. PHMMock declares and initializes ProcessDataBaseClient object.

            **Expected Result:**

                * Test that no error value is returned to PHMMock when ProcessDataBaseClient is initialized.

        3. PHMMock declares and initializes ProcessStateClient object.

            **Expected Result:**

                * Test that no error value is returned to PHMMock when ProcessStateClient is initialized.

        4. Testing SWS_EM_EXT_100113: After sleeping for 30s, PHMMock calls ProcessDataBaseClient::GetIdByProcess(...) and ProcessStateClient::GetNextChangedPosixProcess() and retrieves kNoExmConfiguration error set by UCM.

            **Expected Result:**

                * Verify kNoExmConfiguration is set and retrieved.

        5. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * Test that no error value is returned to stm_daemon_mock via ExecutionClient API.

        6. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API.

            **Expected Result:**

                * Verify the state transition to /FunctionGroups/DefaultFG/On in EXM log.
                * Verify that posix process "process_A" running.

        7. Testing SWS_EM_EXT_100113: stm_daemon_mock removes "exm__SWCL_ExM_QT_flatcfg.bin" and triggers a UCM request with Message::Action::kUpdate and Message::UpdateContext::kActivation.

            **Expected Result:**

                * Verify EXM reports no configuration available in log.

        8. Testing SWS_EM_EXT_100113: stm_daemon_mock copies empty (corrupted) configuration "exm__SWCL_ExM_QT_flatcfg.bin" to location and triggers another UCM request with Message::Action::kUpdate and Message::UpdateContext::kRollback.

            **Expected Result:**

                * Verify EXM reports no configuration available in log a second time.
                * Verify UCM is reporting unrecoverable state kNoExmConfiguration.

        9. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Verify the state transition to /FunctionGroups/DefaultFG/Off in EXM log.
                * Verify that posix process "process_A" no longer exists.

        10. stm_daemon_mock must request the /FunctionGroups/MachineFG/Shutdown via the StateClient API

            **Expected Result:**

                * stm_daemon_mock itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 090013_EXM_UCM_rollback_fail_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090013_EXM_UCM_rollback_fail_QT_report.xml
    :id: BT_090013_EXM_UCM_rollback_fail_QT
    :auto_suites:
    :auto_cases: