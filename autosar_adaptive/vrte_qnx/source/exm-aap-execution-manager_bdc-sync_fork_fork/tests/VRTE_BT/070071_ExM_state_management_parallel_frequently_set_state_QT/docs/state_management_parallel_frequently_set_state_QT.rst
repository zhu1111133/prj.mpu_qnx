070071_ExM_state_management_parallel_frequently_set_state_QT
============================================================

.. test_spec:: 070071_ExM_state_management_parallel_frequently_set_state_QT
   :id: TS_BT_state_management_parallel_frequently_set_state
   :status: accepted
   :tests: SWS_EM_EXT_100170,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall check the Function Group state transition behavior via the StateClient API.
    Also, The test makes parallel SetState requests to different FunctionGroups and verifies that the first transition request completes successfully even if it takes longer than the last request.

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

            **Basis configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/generic_platform/generic_platform_case.rst
                    ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

            **Additional configuration**
                - additional Processes:
                    - process_B

                - additional mappings:
                    - process_A
                        - /FunctionGroups/DefaultFG2/On
                    - process_B
                        - /FunctionGroups/DefaultFG/On

                - additional function group:
                    - /FunctionGroups/DefaultFG2

                - /FunctionGroups/DefaultFG2
                    - claimedFunctionGroup for SoftwareCluster SWCL_ExM_QT
                    - states
                        - Off
                        - On
                    - referenced by FunctionGroupSet QT_AM_FunctionGroupSet

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**
            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after reports kRunning , sleep 30 seconds.
                - process_A shall implement graceful termination by catching the SIGTERM signal.
                
            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_B shall implement graceful termination by catching the SIGTERM signal.
            
            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API.
                - before process A completes the state transition to /FunctionGroups/DefaultFG2/On, 
                    - stm_daemon_mock requests Execution Management to make the state transition to /FunctionGroups/DefaultFG/Off 256 times via the StateClient API.
                - after the /FunctionGroups/DefaultFG/Off request to Execution Management is completed, stm_daemon_mock wait for result of transition to DefaultFG/On.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A, by state transition request to /FunctionGroups/DefaultFG2/On.
        After the state transition to DefaultFG2/On, process_A is invoked.
        process_A sleeps 30 seconds after startup before reporting kRunning.
        During the state transition to DefaultFG2/On, stm_daemon_mock requests to transition to DefaultFG/Off 256 times.
        Verify that the transition to DefaultFG2/On completes successfully after all transitions to DefaultFG/Off have completed.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon starts stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG2/On via the StateClient API, and therefore the process_A is started.

            **Expected Result:**
                * Since the process_A sleep 30 seconds before report kRunning ,  ara::cexec::StateClient::SetState shall return the result of SetState afeter 30 seconds. 

        4. stm_daemon_mock requests Execution Management to make the state transition to /FunctionGroups/DefaultFG/Off 256 times via the StateClient API.

            **Expected Result:**

                * The return value from ara::exec::StateClient::SetState is "already it is this state".

        5. Testing SWS_EM_100170: after the /FunctionGroups/DefaultFG/Off request to Execution Management is completed, stm_daemon_mock wait for result of transition to DefaultFG/On.

            **Expected Result:**

                * The result fo state transition to DefaultFG/On shall not contain any error.
                * Verify that the current state is /FunctionGroups/DefaultFG2/On in EXM log.

        6. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself is terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.


    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 070071_ExM_state_management_parallel_frequently_set_state_QT_report.xml
    :file:  _bt/_test_reports/bt_logs/070071_ExM_state_management_parallel_frequently_set_state_QT_report.xml
    :id: BT_070071_state_management_parallel_frequently_set_state_QT
    :auto_suites:
    :auto_cases:
