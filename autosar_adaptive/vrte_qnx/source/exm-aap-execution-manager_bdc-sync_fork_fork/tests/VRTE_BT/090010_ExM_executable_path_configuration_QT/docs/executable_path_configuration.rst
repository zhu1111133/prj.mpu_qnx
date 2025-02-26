090010_ExM_executable_path_configuration_QT
===========================================

.. test_spec:: 090010_ExM_executable_path_configuration_QT
   :id: TS_BT_executable_path_configuration_QT
   :status: accepted
   :tests: SWS_EM_EXT_180768, SWS_EM_EXT_182552,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    - This test is designed to check the following two points.
        - The Executable path defined in the execution manifest is used to start the process.
        - The process working directory and the path until the directory defined in the Executable path of the execution manifest should match.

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
                - process_A
                    - No change from Basis configuration

            .. uml:: diagrams/deployment/deployment.puml
            
            .. uml:: diagrams/state/state_machines.puml
            
        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Check that the Executable path is obtained from the execution manifest in process_A.[SWS_EM_EXT_180768]
                - However, the method of confirmation varies depending on the platform as follows.    [SWS_EM_EXT_180768]
                    - For Linux
                        - Check that the path stored in argumentvector0 matches the path defined in Executable path in the execution manifest.
                    - For QNX
                        - Check that the path that combines the current working directory and argumentvector0 matches the path defined in the Executable path of the execution manifest.
                        - IMPORTANT: 
                            - In QNX, only the executable file name is stored in argumentvector0, so check with the above method.
                - Check that process_A set the current working directory to the same directory where the executable files are installed.[SWS_EM_EXT_182552]
                    - Check that the current working directory matches the path to the directory defined in the executable path of the execution manifest.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API. 
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon spawns and starts process_A with a state transition request to /FunctionGroups/DefaultFG/On.
        | In process_A, verify that the Executable path is obtained from the execution manifest
        | In process_A, verify that set the current working directory to the same directory where the executable files are installed.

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

        4. Testing SWS_EM_EXT_180768: Verify that the executable path of process_A.
        
            **Expected Result:**

                * Verify that the executable path for process_A is equal to the following executable path set in the execution manifest.
                    * /opt/vrte/tests/VRTE_BT/090010_ExM_executable_path_configuration_QT/apps/process_A/bin/process_A_090010
        
        5. Testing SWS_EM_EXT_182552: Verify that the current working directory path of process_A.

            **Expected Result:**

                * Verify that the working directory for process_A is equal to the directory where the following executable are installed.
                    * /opt/vrte/tests/VRTE_BT/090010_ExM_executable_path_configuration_QT/apps/process_A/bin

        6. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * State transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        7. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.
          
            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090010_ExM_executable_path_configuration_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090010_ExM_executable_path_configuration_QT_report.xml
    :id: BT_090010_executable_path_configuration_QT
    :auto_suites:
    :auto_cases: 
