070064_ExM_stm_SWS_EM_02314_QT
==============================

.. test_spec:: 070064_ExM_stm_SWS_EM_02314_QT
   :id: TS_BT_ExM_stm_SWS_EM_02314
   :status: accepted
   :tests: SWS_EM_02314,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks the behavior of state transitions when an unexpected termination occurs during process termination.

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
                    - process_F
                - additional mappings:
                    - process_A
                        - /FunctionGroups/DefaultFG/On
                            - Note: Remove /FunctionGroups/DefaultFG/Verify from Basis configuration for verification of [SWS_EM_02314]
                    - process_B
                        - /FunctionGroups/DefaultFG/Verify
                    - process_C
                        - /FunctionGroups/DefaultFG/Verify2
                    - process_D
                        - /FunctionGroups/DefaultFG/Verify2
                        - Dependency: Process_C terminated
                    - process_E
                        - /FunctionGroups/DefaultFG/Verify3
                    - process_F
                        - /FunctionGroups/DefaultFG/Verify3
                        - Dependency: Process_E terminated

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

                - process_C
                    - reporting process
                    - self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

                - process_D
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

                - process_E
                    - reporting process
                    - self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

                - process_F
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A catches the SIGTERM signal, terminate with EXIT_FAILURE.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                     - process_B deploys the file "process_B_running.txt" after reporting kRunning.
                - process_B shall implement graceful termination by catching the SIGTERM signal.

            - process_C business logic
                - after process_C is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_C is reporting kRunning and terminates with EXIT_FAILURE.

            - process_D business logic
                - after process_D is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                     - process_D deploys the file "process_D_running.txt" after reporting kRunning.
                - process_D shall implement graceful termination by catching the SIGTERM signal.
                - IMPORTANT:
                    - process_D is not started because process_C unexpected termination with EXIT_FAILURE after reporting kRunning, but still during state transition. [See SWS_EM_02314]

            - process_E business logic
                - after process_E is started, it doesn't report kRunning and terminates with EXIT_FAILURE.

            - process_F business logic
                - after process_F is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                     - process_F deploys the file "process_F_running.txt" after reporting kRunning.
                - process_F shall implement graceful termination by catching the SIGTERM signal.
                - IMPORTANT:
                    - process_F is not started because process_E unexpected termination with EXIT_FAILURE before reporting kRunning. [See SWS_EM_02314]

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A.
                - after the process_A is started and the tests are performed stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API.
                    - Process A terminates with unexpected termination.
                    - Process B does not rely on the abnormal termination of process A, so it starts normally.
                - after the state transition to /FunctionGroups/DefaultFG/Verify, requests the state transition to /FunctionGroups/DefaultFG/Verify2 via StateClient API to start process_C.
                    - Process C is unexpected termination after reporting kRunning.
                    - Make sure process_D is not started and process_D_running.txt in not deployed.
                - after the state transition to /FunctionGroups/DefaultFG/Verify2, requests the state transition to /FunctionGroups/DefaultFG/Verify3 via StateClient API to start process_C.
                    - Process E does not report kRunning and unexpected termination.
                    - Make sure process_F is not started with process_F_running.txt not deployed.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to terminate all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | Verify the state transition behavior when the unexpected termination of terminating processes during a FunctionGroup state transition
        | - Transition to /FunctionGroups/DefaultFG/On
        |     - In order to check the operation with /FunctionGroups/DefaultFG/Verify, process_A starts in advance.
        | - Transition to /FunctionGroups/DefaultFG/Verify
        |     - There is no dependency between process_A and process_B.
        |     - process_A unexpected termination, but process_B starts normally and the state transition to /FunctionGroups/DefaultFG/Verify succeeds.
        | - Transition to /FunctionGroups/DefaultFG/Verify2
        |     - process_D has a dependency on the termination of process_C.
        |     - process_C unexpected termination after reporting kRunning and when the state transition is still ongoing, so process_D is not started and the state transition to /FunctionGroups/DefaultFG/Verify2 fails.
        | - Transition to /FunctionGroups/DefaultFG/Verify3
        |     - process_F has a dependency on the termination of process_E.
        |     - Because process_E unexpected termination before reporting kRunning, process_F is not started and the state transition to /FunctionGroups/DefaultFG/Verify3 fails.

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
                * The report value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.

        4. Testing SWS_EM_02314: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API, and therefore the process_B is started.

            **Expected Result:**

                * The report value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that process_A is terminated with unexpected termination.
                * Verify that the process_B_running.txt exists
                * Verify that the current state is /FunctionGroups/DefaultFG/Verify in EXM log.

        5. Testing SWS_EM_02314: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify2 via the StateClient API, and therefore the process_C is started.

            **Expected Result:**
                * Verify that process_C is reporting kRunning in EXM log.
                * Verify that process_C is terminated with unexpected termination.
                * Verify that the DefaultFG is now in an "Undefined Function Group State" in EXM log.
                * Verify that the process_D_running.txt does not exist.

        6. Testing SWS_EM_02314: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify3 via the StateClient API, and therefore the process_E is started.

            **Expected Result:**

                * Verify that process_E is terminated with unexpected termination before reporting kRunning in EXM log.
                * Verify that the DefaultFG is now in an "Undefined Function Group State" in EXM log.
                * Verify that the process_F_running.txt does not exist.

        7. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * The report value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that the current state is /FunctionGroups/DefaultFG/Off in EXM log.

        8. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070064_ExM_stm_SWS_EM_02314_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070064_ExM_stm_SWS_EM_02314_QT_report.xml
    :id: BT_070064_stm_SWS_EM_02314_QT
    :auto_suites:
    :auto_cases: