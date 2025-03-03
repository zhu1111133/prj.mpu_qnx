070069_ExM_state_management_parallel_GetExecutionError_QT
=========================================================

.. test_spec:: 070069_ExM_state_management_parallel_GetExecutionError_QT
   :id: TS_BT_state_management_parallel_GetExecutionError
   :status: accepted
   :tests: SWS_EM_EXT_100170,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall check the almost parallel call of GetExecutionError() functionality
    - Note: GetExecutionError() is a function that processes sequentially, but there are cases where it is called almost same time from stm. so this test make sure that it can be processed correctly(not mix-up).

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
                    - process_[B-C]

                - additional mappings:
                    - process_B
                        - /FunctionGroups/DefaultFG2/On
                        - ExecutionError 2
                    - process_C
                        - /FunctionGroups/DefaultFG3/On
                        - ExecutionError 3
                
                - process_[B-C]
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

                - additional function groups:
                    - /FunctionGroups/DefaultFG[2-3]

                - /FunctionGroups/DefaultFG[2-3]
                    - claimedFunctionGroup for SoftwareCluster SWCL_ExM_QT
                    - states
                        - Off
                        - On
                    - referenced by FunctionGroupSet QT_AM_FunctionGroupSet

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**
         
           - process_[A-C] business logic
                - after process_[A-C] is started, terminate with EXIT_FAILURE.

           - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On and /FunctionGroups/DefaultFG[2-3]/On via StateClient API to start process_[A-C].
                - after the process_[A-C] are started and the tests are performed stm_daemon_mock check the result of SetState.
                    - the return value from the StateClient API is kFailed.
                - after state transition failed, stm_daemon_mock simultaneously checks for ExecutionErrorEvent via the StateClient API.
                    - the functionGroup name specified by the argument of GetExecutionError() and got by return value of GetExecutionError() are match.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off and /FunctionGroups/DefaultFG[2-3]/Off via StateClient API to terminate process_[A-C].
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.


    **Test Case Design**

        The Execution Management daemon shall spawn and tries to start all processes and they all fail.
        stm_daemon requests an ExecutionError at the same time, but receives an ExecutionError response that matches the requested function group and is not mixed.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.
  
        3. stm_daemon_mock requests in parallel the state transition to /FunctionGroups/DefaultFG/ON and /FunctionGroups/DefaultFG[2-3]/ON via the StateClient API.

            **Expected Result:**

                * All state transitions fail.
        
        4. Testing SWS_EM_EXT_100170 : stm_daemon_mock requests almost in parallel to get a ExecutionError of /FunctionGroups/DefaultFG and /FunctionGroups/DefaultFG[2-3] via the StateClient API.

            **Expected Result:**

                * The functionGroup name specified by the argument of GetExecutionError() and got by return value of GetExecutionError() are match.
                * DefaultFG shall return ExecutionError 1(default value).
                * DefaultFG2 shall return ExecutionError 2.
                * DefaultFG3 shall return ExecutionError 3.

         5. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off and /FunctionGroups/DefaultFG[2-3]/Off via the StateClient API.

            **Expected Result:**

                * Transition to /FunctionGroups/DefaultFG/Off and /FunctionGroups/DefaultFG[2-3]/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.
        
        6. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 070069_ExM_state_management_parallel_GetExecutionError_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070069_ExM_state_management_parallel_GetExecutionError_QT_report.xml
    :id: BT_070069_state_management_parallel_GetExecutionError_QT
    :auto_suites:
    :auto_cases: