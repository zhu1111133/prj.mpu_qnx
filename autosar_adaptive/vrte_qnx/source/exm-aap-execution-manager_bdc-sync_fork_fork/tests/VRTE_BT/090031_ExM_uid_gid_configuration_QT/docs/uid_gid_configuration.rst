090031_ExM_uid_gid_configuration_QT
===================================

.. test_spec:: 090031_ExM_uid_gid_configuration_QT
   :id: TS_BT_EXM_uid_gid_configuration_QT
   :status: accepted
   :tests: SWS_EM_02278, SWS_EM_EXT_175211, SWS_EM_EXT_184465, SWS_EM_EXT_216708,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    - This test is designed to check the following two points.
        - If UID/GID is set in ARXML, make sure the ARXML setting is configured.
        - If UID/GID is not set in Arxml, process spawn and state transition are failed.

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
                - additional DefaultFG states:
                    - Verify2
                    - Verify3

                - additional Processes
                    - process_B
                    - process_C
                    - process_D

                - additional mappings:
                    - process_A
                        - exclusion of /FunctionGroups/DefaultFG/Verify
                    - process_B
                        - /FunctionGroups/DefaultFG/Verify
                    - process_C
                        - /FunctionGroups/DefaultFG/Veryfy2
                    - process_D
                        - /FunctionGroups/DefaultFG/Verify3

                - process_A
                    - uid: 1000
                    - gid: 2000
                        - Note: This configuration shall test the pattern of both uid/gid configuration is set [SWS_EM_EXT_175211]
                    - sgid: 0

                - process_B
                    - reporting process
                    - non self terminating process
                    - RoundRobin, prio 1
                    - uid: no configuration
                    - gid: no configuration
                        - Note: This configuration shall test the pattern of both uid/gid configuration is not set [SWS_EM_EXT_184465]
                    - sgid: 0

                - process_C
                    - reporting process
                    - non self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1
                    - uid: 1000
                    - gid: no configuration
                        - Note: This configuration shall test the pattern of only gid configuration is not set [SWS_EM_EXT_184465]
                    - sgid: 0

                - process_D
                    - reporting process
                    - non self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1
                    - uid: no configuration
                    - gid: 2000
                        - Note: This configuration shall test the pattern of only uid configuration is not set [SWS_EM_EXT_184465]
                    - sgid: 0

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Verify that the uid/gid of Process_A matches the uid/gid of ExM.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - process_[B-D] business logic
                - after process is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_[B-D] shall implement graceful termination by catching the SIGTERM signal.
                - IMPORTANT:
                    - process_[B-D] is don't set the uid , gid , it is not expected to be spawned nor started.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Change the permissions of the binary files of Process_A.
                    - Note: The binary file of process can only be started by root user, so change the permissions so that the UID/GID specified in ARXML can also start the binary file.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to spawn and start processes A.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Verify via the StateClient API  to spawn and start processes B.
                    - the return value from the StateClient API is kFailed.
                        - NOTE:The state transition to /FunctionGroups/DefaultFG/Verify fails because process_B don't has uid/gid configuration.
                - after state transition failed, stm_daemon_mock checks for ExecutionError via the StateClient API.
                    - the ExecutionError value is 1(default value).
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Verify2 via the StateClient API  to spawn and start processes C.
                    - the return value from the StateClient API is kFailed.
                        - NOTE:The state transition to /FunctionGroups/DefaultFG/Verify1 fails because process_C don't has gid configuration.
                - after state transition failed, stm_daemon_mock checks for ExecutionError via the StateClient API.
                    - the ExecutionError value is 1(default value).
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Verify3 via the StateClient API  to spawn and start processes D.
                    - the return value from the StateClient API is kFailed.
                        - NOTE:The state transition to /FunctionGroups/DefaultFG/Verify2 fails because process_D don't has uid configuration.
                - after state transition failed, stm_daemon_mock checks for ExecutionError via the StateClient API.
                    - the ExecutionError value is 1(default value).
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | By transitioning the State MaDefaultFG from the ExM daemon to the State MaDefaultFG, the process is spawned and checked for the following cases.
        | If uid and gid are set in the process config of ARXML, the process is spawned and checks if it can get the uid and gid set in ARXML.
        | If the uid and gid are not set in the process config of ARXML, check that the process has not spawned and failed state transition.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_A is started.

            **Expected Result:**

                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.

        4. Testing SWS_EM_EXT_175211: Verify the uid/gid of process_A.

            **Expected Result:**

                * Verify that the uid/gid of process_A matches the uid/gid in ExM.

        5. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.
            **Expected Result:**

                * State transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.
                * IMPORTANT: here the transition means, that process_A shall be terminated.

        6. Testing SWS_EM_02278, SWS_EM_EXT_184465: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API, and therefore the process_B is started.

            **Expected Result:**

                * Verify that the Execution Management detects start-up timeout of process_B and forcibly terminate process_A in ExM log.
                * The return value from ara::exec::StateClient::SetState is kFailed.
                * Verify that the DefaultFG is now in an "Undefined Function Group State" in EXM log.
                * Verify that the process_A_running.txt does not exist.

        7. Testing SWS_EM_EXT_184465: stm_daemon_mock requests to get a ExecutionError via the StateClient API.

            **Expected Result:**

                * The ExecutionError error value is 1(default value).

        8. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.
            **Expected Result:**

                * State transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.
                * IMPORTANT: here the transition means, that process_A shall be terminated.

        9. Testing SWS_EM_EXT_184465: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify2 via the StateClient API, and therefore the process_C is started.

            **Expected Result:**

                * Verify that the Execution Management detects start-up timeout of process_C.
                * The return value from ara::exec::StateClient::SetState is kFailed.
                * Verify that the DefaultFG is now in an "Undefined Function Group State" in EXM log.
                * Verify that the process_A_running.txt does not exist.

        10. Testing SWS_EM_EXT_184465: stm_daemon_mock requests to get a ExecutionError via the StateClient API.

            **Expected Result:**

                * The ExecutionError error value is 1(default value).

        11. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.
            **Expected Result:**

                * State transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.
                * IMPORTANT: here the transition means, that process_A shall be terminated.

        12. Testing SWS_EM_EXT_184465: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify2 via the StateClient API, and therefore the process_D is started.

            **Expected Result:**

                * Verify that the Execution Management detects start-up timeout of process_D.
                * The return value from ara::exec::StateClient::SetState is kFailed.
                * Verify that the DefaultFG is now in an "Undefined Function Group State" in EXM log.
                * Verify that the process_A_running.txt does not exist.

        13. Testing SWS_EM_EXT_184465: stm_daemon_mock requests to get a ExecutionError via the StateClient API.

            **Expected Result:**

                * The ExecutionError error value is 1(default value).

        14. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.
            **Expected Result:**

                * State transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.
                * IMPORTANT: here the transition means, that process_A shall be terminated.

        15. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 090031_ExM_uid_gid_configuration_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090031_ExM_uid_gid_configuration_QT_report.xml
    :id: BT_090031_ExM_uid_gid_configuration_QT
    :auto_suites:
    :auto_cases:
