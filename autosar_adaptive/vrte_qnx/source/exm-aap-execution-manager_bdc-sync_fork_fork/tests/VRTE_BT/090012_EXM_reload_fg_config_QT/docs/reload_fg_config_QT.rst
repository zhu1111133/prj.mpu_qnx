090012_EXM_reload_fg_config_QT
==============================

.. test_spec:: 090012_EXM_reload_fg_config_QT
   :id: TS_BT_EXM_reload_fg_config_QT
   :status: accepted
   :tests: SWS_EM_EXT_090001,
           SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_UCMTRIGGER, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks that reload behavior when the configuration is changed during runtime.
    This test mainly checks for the followings.
        - Adding and Deleting FunctionGroups
        - Modifying FunctionGroups by adding and Deleting FunctionGroupStates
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

                        ../../common_models/generic_platform/generic_platform_case.rst
                        ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

                **Additional configuration**

                        - additional Processes
                            - process_B
                            - process_C

                        - additional FunctionGroups and FunctionGroupStates
                            - DefaultFG
                                - TestFGS1
                                    - Note: This configuration shall test [SWS_EM_EXT_090001] (delete FunctionGroupState).
                            - TestFG1
                                - On
                                - Off
                                    - Note: This configuration shall test [SWS_EM_EXT_090001] (delete FunctionGroup).

                        - additional mappings
                            - process_B
                                - /FunctionGroups/DefaultFG/TestFGS1
                            - process_C
                                - TestFG1::On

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
                            - process_D
                            - process_E

                        - additional FunctionGroups and FunctionGroupStates
                            - DefaultFG
                                - TestFGS2
                                    - Note: This configuration shall test [SWS_EM_EXT_090001] (add FunctionGroupState).
                            - TestFG2
                                - On
                                - Off
                                    - Note: This configuration shall test [SWS_EM_EXT_090001] (add FunctionGroup).

                        - additional mappings:
                            - process_D
                                - /FunctionGroups/DefaultFG/TestFGS2
                            - process_E
                                - TestFG2::On

                        - process_D
                            - reporting process
                            - non-self terminating process
                            - enter and exit timeout : 10000 ms
                            - RoundRobin, prio 1

                        - process_E
                            - reporting process
                            - non-self terminating process
                            - enter and exit timeout : 10000 ms
                            - RoundRobin, prio 1

                    .. uml:: diagrams/reload/deployment/deployment.puml
                    .. uml:: diagrams/reload/state/state_machines.puml

        **Business logic for applications**

            - process_[A-E] business logic
                - after process is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API
                    - Monitor the files in "/proc" to verify that posix process "process_A" is running.
                    - NOTE: the file structure to be checked differs depending on the platform.
                        - Linux: "/proc/(pid)/status"
                        - QNX: "/proc/(pid)/exefile"
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via StateClient API.
                    - verify that posix process "process_A" is still running.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/TestFGS1 via StateClient API.
                    - verify that posix process "process_B" is running.
                    - verify that posix process "process_A" does not exist.
                - stm_daemon_mock creates /FunctionGroups/DefaultFG/TestFGS2 as FunctionGroupState.
                    - creating FunctionGroupState is an error.
                        - NOTE: in the configuration before reload, TestFGS2 state does not exist in the DefaultFG FunctionGroup configuration.
                - the stm_daemon_mock requests the state transition to TestFG1::On via StateClient API.
                    - verify that posix process "process_C" is running.
                - stm_daemon_mock creates TestFG2 as FunctionGroup.
                    - creating FunctionGroup is an error.
                        - NOTE: in the configuration before reload, TestFG2 does not exist in the FunctionGroup configuration.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API.
                    - verify that posix process "process_A" and "process_B" do not exist.
                - the stm_daemon_mock requests the state transition to TestFG1::Off via StateClient API.
                    - verify that posix process "process_C" does not exist.
                - stm_daemon_mock replaces "exm__SWCL_ExM_QT_flatcfg.bin" with new configuration before executing UCM trigger.
                    - NOTE: overwrite the flatcfg file before reloading.
                        - before reload: /opt/vrte/tests/VRTE_BT/090012_EXM_reload_fg_config_QT/daemons/exm/etc/ecu-cfg/ar-21-11/exm__SWCL_ExM_QT_flatcfg.bin
                        - after reload : /opt/vrte/tests/VRTE_BT/090012_EXM_reload_fg_config_QT/reload/daemons/exm/etc/ecu-cfg/ar-21-11/exm__SWCL_ExM_QT_flatcfg.bin
                - after replaced the flatcfg file,  stm_daemon_mock triggers a UCM trigger request.
                    - NOTE: consider synchronization of reload behavior and state transitions, execute UCM trigger from stm_daemon_mock process.
                    - IMPORTANT: this request causes the Execution Management to reload the configuration.
                - after requesting UCM trigger, wait for a response from the Execution Management.
                    - Verify that the UCM trigger response is success.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API.
                    - verify that posix process "process_A" is running.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via StateClient API.
                    - verify that posix process "process_A" is still running.
                - stm_daemon_mock creates /FunctionGroups/DefaultFG/TestFGS1 as FunctionGroupState.
                    - creating FunctionGroupState is an error.
                        - NOTE: In the configuration after reload,TestFGS1 state is removed from the DefaultFG FunctionGroup configuration.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/TestFGS2 via StateClient API.
                    - Verify that the posix process "process_D" is running.
                    - verify that posix process "process_A" does not exist.
                - stm_daemon_mock creates TestFG1 as FunctionGroup.
                    - creating FunctionGroup is an error.
                        - NOTE: In the configuration after reload,TestFG1 is removed from the FunctionGroup configuration.
                - the stm_daemon_mock requests the state transition to TestFG2::On via StateClient API.
                    - Verify that the posix process "process_E" is running.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API.
                    - verify that posix process "process_A" and "process_D" do not exist.
                - the stm_daemon_mock requests the state transition to TestFG2::Off via StateClient API.
                    - verify that posix process "process_E" does not exist.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management reloads the configuration by UCM trigger request.
        | This test checks that changes (add/delete/modify) related to FunctionGroups are correctly reflected in a configuration reload by a UCM trigger request.
        | After reload configuration, check the following FunctionGroup state transitions.
        |
        | - FunctionGroup TestFG1 and TestFG2
        |    - Check adding and Deleting FunctionGroups.
        | - TestFGS1 and TestFGS2 in DefaultFG FunctionGroupState
        |    - Check the modifying FunctionGroups by adding and Deleting FunctionGroupStates.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns and starts stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * Test that no error value returned to stm_daemon_mock returned via ExecutionClient API.

        3. Testing SWS_EM_EXT_090001: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API.

            **Expected Result:**

                * Set state request to /FunctionGroups/DefaultFG/On doesn't return an error.
                * process_A is running.

        4. Testing SWS_EM_EXT_090001: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API.

            **Expected Result:**

                * Set state request to /FunctionGroups/DefaultFG/Verify doesn't return an error.
                * process_A is still running.

        5. Testing SWS_EM_EXT_090001: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/TestFGS1 via the StateClient API.

            **Expected Result:**

                * Set state request to /FunctionGroups/DefaultFG/TestFGS1 doesn't return an error.
                * process_B is running.
                * process_A is not running.

        6. Testing SWS_EM_EXT_090001: stm_daemon_mock creates /FunctionGroups/DefaultFG/TestFGS2 as FunctionGroupState.

            **Expected Result:**

                * Creation of FunctionGroupState results in an error.

        7. Testing SWS_EM_EXT_090001: stm_daemon_mock requests the state transition to /FunctionGroups/TestFG1/On via the StateClient API.

            **Expected Result:**

                * Set state request to /FunctionGroups/TestFG1/On doesn't return an error.
                * process_C is running.

        8. Testing SWS_EM_EXT_090001: stm_daemon_mock creates TestFG2 as FunctionGroup.

            **Expected Result:**

                * Creation of FunctionGroup results in an error.

        9. Testing SWS_EM_EXT_090001: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Set state request to /FunctionGroups/DefaultFG/Off doesn't return an error.
                * process_A and process_B are not running.

        10. Testing SWS_EM_EXT_090001: stm_daemon_mock requests the state transition to /FunctionGroups/TestFG1/Off via the StateClient API.

            **Expected Result:**

                * Set state request to /FunctionGroups/TestFG1/Off doesn't return an error.
                * process_C is not running.

        11. Testing SWS_EM_EXT_090001: Replace configuration file and request a UCM trigger.

            **Expected Result:**

                * Verify that configuration is reloaded by UCM trigger request in EXM log.
                * UCM trigger response is success.

        12. Testing SWS_EM_EXT_090001: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API.

            **Expected Result:**

                * Set state request to /FunctionGroups/DefaultFG/On doesn't return an error.
                * DefaultFG FunctionGroup ID is the same as before the reload in EXM log.
                * process_A is running.

        13. Testing SWS_EM_EXT_090001: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API.

            **Expected Result:**

                * Set state request to /FunctionGroups/DefaultFG/Verify doesn't return an error.
                * process_A is still running.

        14. Testing SWS_EM_EXT_090001: stm_daemon_mock creates /FunctionGroups/DefaultFG/TestFGS1 as FunctionGroupState.

            **Expected Result:**

                * Creation of FunctionGroupState results in an error.

        15. Testing SWS_EM_EXT_090001: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/TestFGS2 via the StateClient API.

            **Expected Result:**

                * Set state request to /FunctionGroups/DefaultFG/TestFGS2 doesn't return an error.
                * process_D is running.
                * process_A is not running.

        16. Testing SWS_EM_EXT_090001: m_daemon_mock creates TestFG1 as FunctionGroupState.

            **Expected Result:**

                * Creation of FunctionGroup results in an error.

        17. Testing SWS_EM_EXT_090001: stm_daemon_mock requests the state transition to /FunctionGroups/TestFG2/On via the StateClient API.

            **Expected Result:**

                * Set state request to /FunctionGroups/TestFG2/On doesn't return an error.
                * TestFGS2 FunctionGroup ID is newly assigned in EXM log.
                * process_E is running.

        18. Testing SWS_EM_EXT_090001: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Set state request to /FunctionGroups/DefaultFG/Off doesn't return an error.
                * process_A and process_D are not running.

        19. Testing SWS_EM_EXT_090001: stm_daemon_mock requests the state transition to /FunctionGroups/TestFG2/Off via the StateClient API.

            **Expected Result:**

                * Verify the state transition to /FunctionGroups/TestFG2/Off in EXM log.
                * process_E is not running.

        20. stm_daemon_mock must request the /FunctionGroups/MachineFG via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 090012_EXM_reload_fg_config_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090012_EXM_reload_fg_config_QT_report.xml
    :id: BT_090012_EXM_reload_fg_config_QT
    :auto_suites:
    :auto_cases: