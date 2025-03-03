070084_ExM_cpu_memory_usage_QT
==============================

.. test_spec:: 070084_ExM_cpu_memory_usage_QT
   :id: TS_BT_cpu_memory_usage
   :status: accepted
   :tests: SWS_EM_EXT_181290,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    | This test shall check the execution manager shall support to set certain rlimits of its child processes.
    | This includes: RLIMIT_CPU (for QNX and Linux) RLIMIT_STACK (for Linux).

    **Selected Test Case Elicitation Methods**
        - Requirements-based Test Definition

    **Pre-conditions**

        **Configuration:**

            **Base configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/generic_platform/generic_platform_case.rst
                    ../../common_models/dummy_ExMConfig.rst

            **Additional configuration**
                - process_A
                    - state dependent startup config
                        - resource group ref : qt_am_machine's path to resource group

                - qt_am_machine
                    - resource group
                        - cpu usage : 500000s
                        - mem usage : 1000KB

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml
        **Business logic for applications**
            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_A reports kRunning, it calls getrlimit to verify set certain rlimits for process_A.
                    - Linux: cpu usage and mem usage
                    - QNX: cpu usage
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, it requests the state transition to DefaultFG::On via StateClient API to start process_A.
                - the stm_daemon_mock shall wait until all other tests are performed and then request DefaultFG::Off via the StateClient API.
                - the stm_daemon_mock requests the state transition to MachineFG::Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.


    **Test Case Design**

        | Verify the process's cpu usage and mem usage limitation are set according to the resource group configuration defined in the execution manifest.
        | However, qnx does not support RLIMIT_STACK, so check the mem usage only on linux.

    **Test Steps**


        1. Execution Management daemon is started, parses the given configuration and the MachineFG::Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that MachineFG::Startup is successfully reached and is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to DefaultFG::On via the StateClient API.

            **Expected Result:**

                * process_A is spawned by transition to DefaultFG::On.
                * IMPORTANT: these results are not to be tested as part of this QT.

        4. Testing SWS_EM_EXT_181290: process_A calls getrlimit to verify the configured cpu usage.

            **Expected Result:**

                * The configured cpu usage value of the process should be 500000s.

        5. Testing SWS_EM_EXT_181290: process_A calls getrlimit to verify the configured mem usage.

            **Expected Result:**

                * The configured mem usage value of the process should be 1000KB.
                * IMPORTANT: Check only for linux.

        6. stm_daemon_mock requests the state transition to DefaultFG::Off via the StateClient API.

            **Expected Result:**

                * Transition to DefaultFG::Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        7. stm_daemon_mock must request the state transition to MachineFG::Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.


    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070084_ExM_cpu_memory_usage.xml
    :file: _test_reports/_bt_reports/070084_ExM_cpu_memory_usage_QT_report.xml
    :id: BT_070084_ExM_cpu_memory_usage_QT
    :auto_suites:
    :auto_cases: