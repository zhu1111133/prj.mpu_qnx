090071_ExM_max_parallel_setState_QT
====================================

.. test_spec:: 090071_ExM_max_parallel_setState_QT
   :id: TS_BT_max_parallel_setState
   :status: accepted
   :tests: SWS_EM_02278, SWS_EM_EXT_100171,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall check the number of max executions of parallel state transitions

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
                - additional Processes:
                    - process_[1-40]
                    - process_[A-C]

                - additional mappings:
                    - process_[1-39]
                        - /FunctionGroups/DefaultFG[1-39]/On
                    - process_40
                        - /FunctionGroups/MachineFG/On
                    - process_[A-C]
                        - /FunctionGroups/DefaultFG[1-3]/Verify
                
                - process_[1-40]
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1
                
                - process_[A-C]
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

                - additional function groups:
                    - /FunctionGroups/DefaultFG[1-39]
                
                - additional function group state:
                    - /FunctionGroups/MachineFG
                        - states
                            - On

                - /FunctionGroups/DefaultFG[1-39]
                    - claimedFunctionGroup for SoftwareCluster SWCL_ExM_QT
                    - states
                        - Off
                        - On
                        - Verify
                    - referenced by FunctionGroupSet QT_AM_FunctionGroupSet

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_[1-40] business logic
                - after process_[1-40] is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_[1-40] shall implement graceful termination by catching the SIGTERM signal.

            - process_[A-C] business logic
                - after process_[A-C] is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_[A-C] shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, it requests state transitions to /FunctionGroups/DefaultFG[1-39]/On and /FunctionGroups/MachineFG/On in parallel via the StateClient API and starts process_[1-40].
                    - The maximum allowable number of FunctionGroups is 40, so a total of 40 state transitions of /FunctionGroups/MachineFG + /FunctionGroups/DefaultFG[1-39] are executed in parallel.
                - after 40 transition requests, it requests state transitions to /FunctionGroups/DefaultFG[1-3]/Verify via the StateClient API and starts process_[A-C].
                - after the process_[1-40] and process_[A-C] are started and the tests are performed stm_daemon_mock check the result of SetState.
                    - Confirm that defaultFG[1-3]::On transition is canceled.
                    - Confirm that defaultFG[4-39]::On transition is success.
                    - Confirm that defaultFG[1-3]::Verify transition is success.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG[1-39]/Off via StateClient API to terminate process_[1-39].
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        The stm_daemon shall verify the function group state transition called in parallel using StateClient API.
        stm_daemon_mock shall support as many parallel FunctionGroupState transitions as maximum allowed modelled FunctionGroups.
            - Since maximum allowed modelled FunctionGroups is 40, this test checks that stm_daemon_mock can perform 40 parallel FunctionGroupState transitions.
            - This test also checks that stm_daemon_mock can perform additional state transitions for cancellation during 40 parallel FunctionGroupState transitions.


    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.
  
        3. SWS_EM_02278. Testing SWS_EM_EXT_100171: stm_daemon_mock requests state transition to /FunctionGroups/DefaultFG[1-39]/On and /FunctionGroups/MachineFG/On in parallel via the StateClient API.

            **Expected Result:**

                * process_[4-40] is started by the EXM daemon.
                * Confirm that state transitions of /FunctionGroups/MachineFG/On + /FunctionGroups/DefaultFG[4-39]/On are succeed.
                * Test that the StateClient gets the return value kCancelled for /FunctionGroups/DefaultFG/On.
        
        4. Testing SWS_EM_EXT_100171: stm_daemon_mock requests state transition to /FunctionGroups/DefaultFG[1-3]/Verify in parallel via the StateClient API.
        
            **Expected Result:**

                * process_[A-C] is started by the EXM daemon.
                * Confirm that /FunctionGroups/DefaultFG[1-3]/On transition is canceled.
                * Confirm that state transitions of /FunctionGroups/DefaultFG[A-C]/Verify are succeed.

        5. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG[1-39]/Off via the StateClient API.

            **Expected Result:**

                * Transition to /FunctionGroups/DefaultFG[1-39]/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        6. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.


    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 090071_ExM_max_parallel_setState_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090071_ExM_max_parallel_setState_QT_report.xml
    :id: BT_090071_ExM_max_parallel_setState_QT
    :auto_suites:
    :auto_cases: