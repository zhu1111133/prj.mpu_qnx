090008_ExM_default_max_polling_time_QT
======================================

.. test_spec:: 090008_ExM_default_max_polling_time_QT
   :id: TS_BT_default_max_polling_time_QT
   :status: accepted
   :tests: SWS_EM_EXT_239961, SWS_EM_EXT_239966, 
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_PHM_REPORT_CHECKPOINT_EXM, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test verifies the Execution Management alive supervision behavior.
        - The Execution management can perform periodic checkpoint notifications using the default value if MAX_POLLING_TIME is not defined in the Arxml configuration.
        - The Execution management stops checkpoint notifications if a phm_daemon_mock unexpected termination.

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
                - Execution Management daemon
                    - MAX_POLING_TIME: No configuration (Default value is 400 ms)
                    - FUNCTION-CLUSTER-AFFILIATION: EXECUTION_MANAGEMENT
                - additional Processes
                    - phm_daemon_mock
                        - FUNCTION-CLUSTER-AFFILIATION: PLATFORM_HEALTH_MANAGEMENT
                - additional mappings
                    - process_A
                        - /FunctionGroups/DefaultFG/Verify
                            - NOTE: Removed /FunctionGroups/DefaultFG/On from This is to avoid Defect#59350.
                    - phm_daemon_mock
                        - /FunctionGroups/DefaultFG/On
                            - NOTE: It should be mapped to MachineFG:Startup, but is tentatively mapped to /FunctionGroups/DefaultFG/On until Defect#59350 is resolved.

                - phm_daemon_mock
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

            - phm_daemon_mock business logic
                - creates via the pthread library the thread to monitor checkpoint notifications from Execution Management.
                    - NOTE: Checkpoint notifications from the Execution Management are sent to phm_daemon_mock via the PHM dummy library.
                    - phm_daemon_mock verifies that no checkpoint notifications are received from the Execution Management before reporting kRunning.
                - phm_daemon_mock reports kRunning to execution management via the ExecutionClient API.
                    - after phm_daemon_mock reports kRunning, it verifies that checkpoint notifications are initiated from the Execution Management.
                        - record the notification timestamp and verify that the first notification after the kRunning report is within 500 ms of the checkpoint notification.
                        - record the notification timestamp and verify that the difference the notification timestamp is within 500 ms.
                            - NOTE: The allowable value the range is the value added by 100 ms to account for the error.
                            - NOTE: The timestamp at the time of transmission included in checkpoint notifications received from Execution Management is used for verification.
                            - NOTE: If MAX_POLLING_TIME is not defined in Arxml, the notification cycle is 400 ms.
                - after verified the timestamp of the checkpoint notification, the phm_daemon_mock exits with EXIT_FAILURE.
                    - Note: This verify the whether Execution Management can successfully stop checkpoint notification if phm_daemon_mock unexpected termination.

    **Test Case Design**

        | After phm_daemon_mock starts, it reports kRunning to the Execution Management daemon and starts monitoring checkpoint notifications from the Execution Management daemon.
        | The Execution Management daemon receives the kRunning report from phm_daemon_mock and starts checkpoint notification.
        | phm_daemon_mock receives checkpoint notifications from the Execution Management daemon and checks the validity of the timestamp notification cycle.
        | If phm_daemon_mock terminates unexpectedly, the Execution Management daemon will stop the checkpoint notification to phm_daemon_mock.

    **Test Steps**

        1. Testing SWS_EM_EXT_239966: Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawn and start stm_daemon_mock.
                * Verify that the MAX_POLLING_TIME is set at 400 ms, in ExM log

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_EXT_239961: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the phm_daemon_mock is started.

            **Expected Result:**
                * The Execution Management daemon spawn and start phm_daemon_mock.
                * Verify that the Execution Management daemon has not start checkpoint notification the before receiving kRunning from phm_daemon_mock.
                * IMPORTANT: If Defect# 59350 is resolved, this test step will be integrated into Step.1.

        4. Testing SWS_EM_EXT_239961, SWS_EM_EXT_239966: phm_daemon_mock reports kRunning to the Execution Management daemon and checkpoint notification is started.

            **Expected Result:**

                * Verify that the checkpoint notifications from Execution Management daemon are initiated after kRunning report, in EXM log
                * Verify that the checkpoint ID is 0.
                * Verify that the first checkpoint notifications from Execution Management daemon are notified within 500 ms after the kRunning report.
                * Verify that the timestamp of the previous checkpoint notification to confirm that the cycle is within 500 ms.

        5. Testing SWS_EM_EXT_239961: phm_daemon_mock unexpected terminate after timestamp verification is complete.

            **Expected Result:**

                * Verify that the phm_daemon_mock to unexpected termination, in ExM log.
                * Verify that the execution management daemon has stopped checkpoint notification due to unexpected termination of phm_daemon_mock, in ExM log.

        6. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 090008_ExM_default_max_polling_time_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090008_ExM_default_max_polling_time_QT_report.xml
    :id: BT_090008_ExM_default_max_polling_time_QT
    :auto_suites:
    :auto_cases:
