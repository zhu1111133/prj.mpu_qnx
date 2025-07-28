090033_ExM_sgid_configuration_QT
================================

.. test_spec:: 090033_ExM_sgid_configuration_QT
   :id: TS_BT_EXM_sgid_configuration_QT
   :status: accepted
   :tests: SWS_EM_EXT_184469, SWS_EM_EXT_239968,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based, test_boundary

    - This test performs a file read/write on the file created by each process to verify that the SGIDs defined in ARXML are functioning properly.
    - This test also verifies that the maximum number of SGIDs can be configured.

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
                - additional Processes
                    - process_B
                    - process_C
                    - process_D
                    - process_E

                - additional mappings:
                    - process_B
                        - /FunctionGroups/DefaultFG/On
                    - process_C
                        - /FunctionGroups/DefaultFG/On
                    - process_D
                        - /FunctionGroups/DefaultFG/On
                    - process_E
                        - /FunctionGroups/DefaultFG/On

                - process_A
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1
                    - uid: 1000
                    - gid: 1000
                    - sgid: 0
                    - securityPolicyDetails:SecPolB_t
                        - Note: Set securityPolicyDetails only in a QNX environment
                        - Note: This configuration shall test [SWS_EM_EXT_184469]

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1
                    - uid: 2000
                    - gid: 2000
                    - sgid: 0
                    - securityPolicyDetails:SecPolB_t
                        - Note: Set securityPolicyDetails only in a QNX environment
                        - Note: This configuration shall test [SWS_EM_EXT_184469]

                - process_C
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1
                    - uid: 1500
                    - gid: 1500
                    - sgid:0, 1000
                    - securityPolicyDetails:SecPolB_t
                        - Note: Set securityPolicyDetails only in a QNX environment
                        - Note: This configuration shall test [SWS_EM_EXT_184469]

                - process_D
                    - non-reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1
                    - uid: 1000
                    - gid: 1000
                    - sgid: No configuration
                    - securityPolicyDetails:SecPolB_t
                        - Note: Set securityPolicyDetails only in a QNX environment
                        - Note: This configuration shall test [SWS_EM_EXT_184469]

                - process_E
                    - reporting process
                    - non-self terminating process
                    - enter timeout : 1000000ms
                    - exit timeout : 10000 ms
                    - RoundRobin, prio 1
                    - uid: 2500
                    - gid: 2500
                    - sgid: [3000-3383]
                        - Note: Define the maximum number of SGIDs
                        - Note: This configuration shall test [SWS_EM_EXT_239968]
                    - securityPolicyDetails:SecPolB_t
                        - Note: Set securityPolicyDetails only in a QNX environment

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Create a "process_A_temp.txt" file in process_A and change the file permissions with chmod.
                    - Note: Set permissions so that only owners and groups can read/write.
                - Create "process_A_Log.txt" to write the test results in process_A and change the permissions by chmod.
                    - Note: Since ara::log is not output, write the results in this file.
                - Rename "process_A_temp.txt" to "process_A.txt".
                    - Note: By changing the file permissions before renaming and synchronizing whether the file was created after renaming, a file with permissions that only the owner and group can read/write is created before each process read/write the file.
                - Wait until "process_[B-C].txt" file is created in process_[B-C].
                - Verify that 0 is set in the SGID of process_A.
                - Verify that process_A calls fopen() in read/write mode and can open the file created by itself.
                - Verify that process_A calls fopen() in read/write mode and cannot open the file created by process_B and process_C.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Create a "process_B_temp.txt" file in process_B and change the file permissions with chmod.
                    - Note: Set permissions so that only owners and groups can read/write.
                - Create "process_B_Log.txt" to write the test results in process_B and change the permissions by chmod.
                    - Note: Since ara::log is not output, write the results in this file.
                - Rename "process_B_temp.txt" to "process_B.txt".
                    - Note: By changing the file permissions before renaming and synchronizing whether the file was created after renaming, a file with permissions that only the owner and group can read/write is created before each process read/write the file.
                - Wait until "process_[A-C].txt" file is created in process_[A-C].
                - Verify that 0 is set in the SGID of process_B.
                - Verify that process_B calls fopen() in read/write mode and can open the file created by itself.
                - Verify that process_B calls fopen() in read/write mode and cannot open the file created by process_A and process_C.
                - process_B shall implement graceful termination by catching the SIGTERM signal.

            - process_C business logic
                - after process_C is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Create a "process_C_temp.txt" file in process_C and change the file permissions with chmod.
                    - Note: Set permissions so that only owners and groups can read/write.
                - Create "process_C_Log.txt" to write the test results in process_C and change the permissions by chmod.
                    - Note: Since ara::log is not output, write the results in this file.
                - Rename "process_C_temp.txt" to "process_C.txt".
                    - Note: By changing the file permissions before renaming and synchronizing whether the file was created after renaming, a file with permissions that only the owner and group can read/write is created before each process read/write the file.
                - Wait until "process_[A-B].txt" file is created in process_[A-B].
                - Verify that 0 and 1000 is set in the SGIDs of process_C.
                - Verify that Process_C calls fopen() in read/write mode and can open the file created by itself and Process_A.
                    - Note: The SGID of process_C has permission to access the files of process_A.
                - Verify that process_C calls fopen() in read/write mode and cannot open the file created by process_B.
                - process_C shall implement graceful termination by catching the SIGTERM signal.

            - process_D business logic
                - Create "process_D_Log.txt" to write the test results in process_D and change the permissions by chmod.
                    - Note: Since ara::log is not output, write the results in this file.
                    - Note: process_D is a non-reporting process, therefore no kRunning report via ExecutionClient API.
                - Verify that nothing is set in the SGID of process_D.
                - process_D shall implement graceful termination by catching the SIGTERM signal.

            - process_E business logic
                - Create "process_E_Log.txt" to write the test results in process_E and change the permissions by chmod.
                    - Note: Since ara::log is not output, write the results in this file.
                    - Note: process_E is a non-reporting process, therefore no kRunning report via ExecutionClient API.
                - Verify that [3000-3383] is set in the SGIDs of process_E.
                    - Note: Use getgroups to compare the sgid set in the retrieved process and the sgid set in ARXML and confirm that they are the same.
                - process_E shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Change the permissions of the binary files of process_[A-E].
                    - Note: The binary file of process can only be started by root user, so change the permissions so that the UID/GID specified in ARXML can also start the binary file.
                - Create a "Test_File" directory to store test files and change the permissions of the directory using chmod.
                   - Note: Generate a publicly accessible directory to allow each process given a uid/gid to generate files.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to spawn and start process_[A-E].
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - Read process_[A-E]_Log.txt and output the test result of process_[A-E].
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**
        | The Execution Management daemon spawns and starts process_[A-E] with a state transition request from stm_daemon_mock to DefaultFG.
        | Verify that the SGIDs defined in ARXML are functioning properly by creating files and read/write the created files when process_[A-C] is started.
        |   - process_[A-C]: Verify that it can read/write files created by itself.
        |   - process_A: Verify that the files created by process_B and process_C cannot be read/write because the ARXML does not set an SGID that allows access to the files created by the process.
        |   - process_B: Verify that the files created by process_A and process_C cannot be read/write because the ARXML does not set an SGID that allows access to the files created by the process.
        |   - process_C: Verify that the file created by process_A can be read/write because the ARXML does set an SGID that allows access to the files created by the process and that the file created by process_B cannot be read/write because the ARXML does not set an SGID that allows access to the files created by the process.
        | Verify that the supplementary group mapping when SGID is not defined in ARXML.
        |   - process_D: Verify that the SGID is not configured in the ARXML and therefore not mapped to any supplementary group.
        | Verify that the supplementary group mapping when the maximum number of SGIDs is defined in ARXML.
        |   - process_E: Verify that the maximum number of SGIDs is configured in the ARXML.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_[A-E] are started.

            **Expected Result:**

                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.

        4. Testing SWS_EM_EXT_184469: Verify that process_A has the expected access rights to the file created at process startup.

            **Expected Result:**

                * Verify that process_A can read/write files created by itself.
                * Verify that process_A cannot read/write files created by process_B and process_C.

        5. Testing SWS_EM_EXT_184469: Verify that process_B has the expected access rights to the file created at process startup.

            **Expected Result:**

                * Verify that process_B can read/write files created by itself.
                * Verify that process_B cannot read/write files created by process_A and process_C.

        6. Testing SWS_EM_EXT_184469: Verify that process_C has the expected access rights to the file created at process startup.

            **Expected Result:**

                * Verify that process_C can read/write files created by itself and process_A.
                * Verify that process_C cannot read/write files created by process_B.

        7. Testing SWS_EM_EXT_184469: Verify the SGID of process_C.

            **Expected Result:**

                * Verify that the sgid of process_C is 0 and 1000.

        8. Testing SWS_EM_EXT_184469: Verify the SGID of process_D.

            **Expected Result:**

                * Verify that nothing is set in the SGID of process_D.

        9. Testing SWS_EM_EXT_239968: Verify the SGID of process_E.

            **Expected Result:**

                * Verify that [3000-3383] is set in the SGID of process_E.

        10. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * State transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.
                * IMPORTANT: here the transition means, that process_[A-E] shall be terminated.

        11. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 090033_ExM_sgid_configuration_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090033_ExM_sgid_configuration_QT_report.xml
    :id: BT_090033_ExM_sgid_configuration_QT
    :auto_suites:
    :auto_cases:
