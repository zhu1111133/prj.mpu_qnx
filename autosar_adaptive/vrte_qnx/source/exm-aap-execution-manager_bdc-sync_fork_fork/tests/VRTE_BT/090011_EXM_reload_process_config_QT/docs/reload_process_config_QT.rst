090011_EXM_reload_process_config_QT
===================================

.. test_spec:: 090011_EXM_reload_process_config_QT
   :id: TS_BT_EXM_reload_process_config_QT
   :status: accepted
   :tests: SWS_EM_EXT_181286, SWS_EM_EXT_090000, SWS_EM_EXT_100001, SWS_EM_EXT_100003, SWS_EM_EXT_100004, SWS_EM_EXT_100005,
           SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_UCMTRIGGER, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks that reload behavior when the configuration is changed during runtime.
    This test mainly checks for the following
        - Adding and removing process configurations
        - Update process configurations by changing FunctionGroupState mapping and StartupConfig
        - A series of reload operations related to UCM trigger
        - The Execution Management internal data update behavior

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

                        - aditional Processes
                            - process_B
                               - Note: This configuration shall test [SWS_EM_EXT_090000] (update process configuration and StartupConfig change).
                            - process_C
                               - Note: This configuration shall test [SWS_EM_EXT_090000] (delete process configuration).

                        - additional mappings:
                            - process_A
                                - /FunctionGroups/DefaultFG/On
                                - /FunctionGroups/DefaultFG/Verify
                                    - Note: No change from base configuration, this configuration shall test [SWS_EM_EXT_090000] (remove FunctionGroupState mapping).
                            - process_B
                                - /FunctionGroups/DefaultFG/Verify
                            - process_C
                                - /FunctionGroups/DefaultFG/Verify

                        - process_B
                            - reporting process
                            - non-self terminating process
                            - enter and exit timeout : 10000 ms
                            - RoundRobin, prio 1

                        - process_C
                            - reporting process
                            - non-self terminating process
                            - enter and exit timeout : 10000 ms
                            - RoundRobin, prio 1

                    .. uml:: diagrams/deployment/deployment.puml
                    .. uml:: diagrams/state/state_machines.puml

            **After Reload Configuration**

                **Base configuration**
                    .. toctree::
                        :maxdepth: 1

                        ../../common_models/generic_platform/generic_platform_case.rst
                        ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

                **Additional configuration**

                        - aditional Processes
                            - process_B
                                - Note: This configuration shall test [SWS_EM_EXT_090000] (update process configuration and StartupConfig change).
                            - process_D
                                - Note: This configuration shall test [SWS_EM_EXT_090000] (add process configuration).

                        - additional mappings:
                            - process_A
                                - /FunctionGroups/DefaultFG/On
                                    - Note: Remove /FunctionGroups/DefaultFG/Verify from the mapping, this configuration shall test [SWS_EM_EXT_090000] (remove FunctionGroupState mapping).
                            - process_B
                                - /FunctionGroups/DefaultFG/On
                                    - Note: This configuration shall test [SWS_EM_EXT_090000] (add FunctionGroupState Mapping).
                                - /FunctionGroups/DefaultFG/Verify
                            - process_D
                                - /FunctionGroups/DefaultFG/Verify

                        - process_B
                            - reporting process
                            - non-self terminating process
                            - enter and exit timeout : 10000 ms
                            - RoundRobin, prio 1
                            - Process arguments
                                - 1st argument : "Arg1"
                                    - Note: This configuration shall test [SWS_EM_EXT_090000] (StartupConfigration change).

                        - process_D
                            - reporting process
                            - non-self terminating process
                            - enter and exit timeout : 10000 ms
                            - RoundRobin, prio 1

                    .. uml:: diagrams/reload/deployment/deployment.puml
                    .. uml:: diagrams/reload/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - process_B business logic
                - after process_B is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - After reporting kRunning, check the arguments when process_B starts.
                    - If argc is 1, verify no existence of file "process_B_running.txt".
                        - process_B deploys the file "process_B_running.txt".
                    - If argc is 2, verify existence of file "process_B_running.txt".
                        - verify the argv[1] value is "Arg1".
                            - Note: In the Arxml configuration after reload, the arguments are added in the StartupConfig of process_B.
                - process_B shall implement graceful termination by catching the SIGTERM signal.

            - process_C business logic
                - after process_C is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_C shall implement graceful termination by catching the SIGTERM signal.

            - process_D business logic
                - after process_D is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_D shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API
                    - Monitor the files in "/proc" to verify that posix process "process_A" is running and "process_B" does no longer exists
                    - NOTE: the file structure to be checked differs depending on the platform.
                        - Linux: "/proc/(pid)/status"
                        - QNX: "/proc/(pid)/exefile"
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via StateClient API
                    - verify that posix process "process_A" is still running.
                    - verify that posix process "process_B" and "process_C" are running.
                    - verify that posix process "process_D" does no longer exists.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API
                    - verify that posix process "process_A", "process_B" and "process_C" does no longer exists.
                - stm_daemon_mock replaces "exm__SWCL_ExM_QT_flatcfg.bin" with new configuration before executing UCM trigger.
                    - NOTE: overwrite the flatcfg file before reloading.
                        - before reload: /opt/vrte/tests/VRTE_BT/090011_EXM_reload_process_config_QT/daemons/exm/etc/ecu-cfg/ar-21-11/exm__SWCL_ExM_QT_flatcfg.bin
                        - after reload : /opt/vrte/tests/VRTE_BT/090011_EXM_reload_process_config_QT/reload/daemons/exm/etc/ecu-cfg/ar-21-11/exm__SWCL_ExM_QT_flatcfg.bin
                - after replaced the flatcfg file STM triggers a UCM trigger request.
                    - NOTE: consider synchronization of reload behavior and state transitions, execute UCM trigger from stm_daemon_mock process.
                    - IMPORTANT: this request causes the Execution Management to reload the configuration.
                - after requesting UCM trigger, wait for a response from the Execution Management.
                    - check the argument value of UCM trigger response.
                        - NOTE: check for observe the Execution Management return value by arguments for UCM trigger.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API.
                    - verify that posix process "process_A" and "process_B" are running.
                        - NOTE: the configuration after reload adds /FunctionGroups/DefaultFG/On to the FunctionGroupState mapping for process_B.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via StateClient API.
                    - verify that posix process "process_A" and "process_C" does no longer exists.
                        - NOTE: the configuration after reload removes /FunctionGroups/DefaultFG/Verify from the FunctionGroupState mapping for process_A. Also, process_C is removed from the process configuration.
                    - verify that posix process "process_B" is still running.
                    - verify that posix process "process_D" is running.
                        - NOTE: the configuration after reload adds process_D to the process configuration.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API
                    - verify that posix process "process_B" and "process_D" does no longer exists.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | the Execution Management spawns the stm_daemon_mock by state transition request to /FunctionGroups/MachineFG/Startup.
        | stm_daemon_mock requests a state transition of DefaultFG and each process is started depending on the state.
        |     - this will check the configuration before reloading.
        | stm_daemon_mock requests a UCM trigger after changing the configuration and the Execution Management reloads the configuration.
        | after the UCM trigger response, StM requests the state transition of DefaultFG, and each process is started according to the state.
        |     - this will check if the new configuration was successfully reloaded at runtime.
        | Use the following process to verify configuration reload with UCM triggers.
        |   - process_A : Process is mapped to less FunctionGroupState.
        |   - process_B : Process is mapped to more FunctionGroupState and changes in the StartupConfig(add argument).
        |   - process_C : Process is removed from the FunctionGroupState mappings.
        |   - process_D : New Process and its startup configuration was added and mapped to existing FunctionGroupState.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns and starts stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * Test that no error value returned to stm_daemon_mock returned via ExecutionClient API.

        3. Testing SWS_EM_EXT_090000: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API.

            **Expected Result:**

                * Verify the state transition to /FunctionGroups/DefaultFG/On in EXM log.
                * Verify that posix process "process_A" running.
                * Verify that posix process "process_B" does no longer exists.

        4. Testing SWS_EM_EXT_090000: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API.

            **Expected Result:**

                * Verify the state transition to /FunctionGroups/DefaultFG/Verify in EXM log.
                * Verify that posix process "process_A" is still running.
                * Verify that posix process "process_B" and "process_C" is running.
                * Verify that posix process "process_D" does no longer exists.

        5. Testing SWS_EM_EXT_090000: process_B is started, check the argument number of process_B.

            **Expected Result:**

                * Verify that argc value is 1.
                * Verify no existence of file "process_B_running.txt".

        6. Testing SWS_EM_EXT_090000: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Verify the state transition to /FunctionGroups/DefaultFG/Off in EXM log.
                * Verify that posix process "process_A", "process_B" and "process_C" does no longer exists.

        8. Testing SWS_EM_EXT_100001, SWS_EM_EXT_181286: Replace configuration file and request a UCM trigger.

            **Expected Result:**

                * Verify that configuration is reloaded by UCM trigger request in EXM log.

        9. Testing SWS_EM_EXT_100004: Check the argument value of the UCM trigger response notified by Execution Management.

            **Expected Result:**

                * Verify that argument value of the UCM trigger response is kSuccess(0).

        10. Testing SWS_EM_EXT_090000, SWS_EM_EXT_100005, SWS_EM_EXT_100003: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API.

            **Expected Result:**

                * Verify the state transition to /FunctionGroups/DefaultFG/On in EXM log.
                * Verify that posix process "process_A" and "process_B" is running.
                    * IMPORTANT: process_B is started because /FunctionGroups/DefaultFG/On is added to the process mapping after reloading.
                * Verify that appid of process_A and process_B should be the same as before reload configuration in EXM log.

        11. Testing SWS_EM_EXT_090000, SWS_EM_EXT_100005, SWS_EM_EXT_100003: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API.

            **Expected Result:**

                * Verify the state transition to /FunctionGroups/DefaultFG/Verify in EXM log.
                * Verify that posix process "process_A" and "process_C" does no longer exists.
                    * IMPORTANT: process_A is not started because it was deleted due to a change in process mapping, and process_C is not started because it does not exist in the mapping.
                * Verify that posix process "process_B" is still running.
                * Verify that posix process "process_D" is running.
                    * IMPORTANT: process_D is started because added processes after reloading.
                * Verify that appid in process_D assigned a new one in EXM log.

        12. Testing SWS_EM_EXT_090000: process_B is started, check the argument value and number of process_B.

            **Expected Result:**

                * Verify that argc value is 2.
                * Verify existence of file "process_B_running.txt".
                * Verify that argv[1] value is "Arg1".

        13. Testing SWS_EM_EXT_090000, SWS_EM_EXT_100003: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Verify the state transition to /FunctionGroups/DefaultFG/Off in EXM log.
                * Verify that posix process "process_B" and "process_D" does no longer exists.

        14. stm_daemon_mock must request the /FunctionGroups/MachineFG via the StateClient API

            **Expected Result:**

                * stm_daemon_mock itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 090011_EXM_reload_process_config_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090011_EXM_reload_process_config_QT_report.xml
    :id: BT_090011_EXM_reload_process_config_QT
    :auto_suites:
    :auto_cases: