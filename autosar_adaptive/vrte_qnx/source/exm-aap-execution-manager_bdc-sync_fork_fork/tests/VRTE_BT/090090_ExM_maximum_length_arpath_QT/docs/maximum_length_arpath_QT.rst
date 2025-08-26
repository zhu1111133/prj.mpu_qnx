090090_ExM_maximum_length_arpath_QT
===================================

.. test_spec:: 090090_ExM_maximum_length_arpath_QT
   :id: TS_BT_ExM_maximum_length_arpath
   :status: accepted
   :tests: SWS_EM_EXT_239968,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks that the Execution Management daemon can load the Arxml configuration and correctly perform state transitions even when the ArPath of the process and mode declarations configured in Arxml is at its maximum length.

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
                    - process_B128_4567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                      .. note::
                          since the shortname is long, it will be written as process_B in the text from now on.
                - additional mappings:
                    - process_B
                        - /package01_128_5678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890
                          /package02_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /package03_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /package04_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /package05_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /FunctionGroups128_90123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /FG128_78901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /FGS128_8901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          (Total 1024 characters(Maximum length))
                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1
                    - process ARPath
                        - /xaap01_128_234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890
                          /xaap02_128_234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /xaap03_128_234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /xaap04_128_234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /xaap05_128_234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /xaap06_128_234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /xaap07_128_234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /Processes
                          /process_B128_4567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          (Total 1024 characters(Maximum length))

            .. uml:: diagrams/deployment.puml

            .. uml:: diagrams/state_machines.puml

        **Business logic for applications**

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to stop process_A.
                    - state transition to DefaultFG is verification that there is no deterioration.
                - the stm_daemon_mock creates the following FunctionGroup via the StateClient API.
                    - /package01_128_5678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890
                      /package02_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                      /package03_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                      /package04_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                      /package05_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                      /FunctionGroups128_90123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                      /FG128_78901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                - after creating the FunctionGroup, the stm_daemon_mock creates the following FunctionGroupState via the StateClient API.
                    - /package01_128_5678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890
                      /package02_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                      /package03_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                      /package04_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                      /package05_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                      /FunctionGroups128_90123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                      /FG128_78901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                      /FGS128_8901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                - the stm_daemon_mock requests a state transition to a FunctionGroupState whose ARPath is 1024 characters via the StateClient API to start Process_B.
                    - verify that the state transition to FunctionGroupState where ARPath is 1024 characters completes successfully.
                - after the state transition, stm_daemon_mock verifies that FunctionGroup has transitioned to an undefined function group state due to the unexpected termination of process_B.
                    - Verify that the FunctionGroup name set in the undefined function group states callback notification from the Execution Management is 895 characters excluding the FunctionGroupState name.
                - stm_daemon_mock requests a state transition to the Off state via the StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

            - process_A business logic
                - after process_A is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_B reports kRunning, it terminates with EXIT_FAILURE.
                    - after the state transition, it is necessary to terminate with EXIT_FAILURE in order to transition the FunctionGroup to undefined function group state.

    **Test Case Design**

        | Verify that Arxml loads correctly and can successfully perform state transitions even if the process name and mode declaration are of maximum length.
        | Also, verify the behavior of transitions to undefined function group states and callback notifications when a non-self-terminating process terminates abnormally after a kRunning notification.

    **Test Steps**

        1. Testing SWS_EM_EXT_239968: Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * Verify that the Arxml configuration for ArPath in process and mode declarations is parsed correctly in EXM log.
                * The Execution Management daemon spawns/starts stm_daemon_mock.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_A is started.

            **Expected Result:**

                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.

        4. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Verify that the current state is /FunctionGroups/DefaultFG/Off in EXM log.
                * NOTE: state transition to DefaultFG is verification that there is no deterioration.

        5. Testing SWS_EM_EXT_239968: stm_daemon_mock creates a FunctionGroup whose ARPath is 895 characters via the StateClient API.

            **Expected Result:**

                * Verify that the return value from the ara::exec::FunctionGroup::Create shall not contain any error.

        6. Testing SWS_EM_EXT_239968: stm_daemon_mock creates a FunctionGroupState whose ARPath is 1024 characters via the StateClient API.

            **Expected Result:**

                * Verify that the return value from the ara::exec::FunctionGroupState::Create shall not contain any error.

        7. Testing SWS_EM_EXT_239968: stm_daemon_mock requests a state transition to FunctionGroupState whose ARPath is 1024 characters via the StateClient API, and therefore the process_B is started.

            **Expected Result:**

                * Verify that the return value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that the current state transitions correctly in the EXM log.

        8. Testing SWS_EM_EXT_239968: process_B terminates unexpectedly and FunctionGroup transitions to an undefined function group state.

            **Expected Result:**

                * Verify that process_B terminates unexpectedly in the EXM log.
                * Verify that the FunctionGroup name set in the undefined function group states callback notification from the Execution Management is 895 characters excluding the FunctionGroupState name.

        9. Testing SWS_EM_EXT_239968: stm_daemon_mock requests Off transition via the StateClient API.

            **Expected Result:**

                * Verify that the return value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that the current state transitions correctly in the EXM log.

        10. stm_daemon_mock must request the /FunctionGroups/MachineFG via the StateClient API

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

    - cleaning all deployed files.
    - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 090090_ExM_maximum_length_arpath_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090090_ExM_maximum_length_arpath_QT_report.xml
    :id: BT_090090_ExM_maximum_length_arpath_QT
    :auto_suites:
    :auto_cases: