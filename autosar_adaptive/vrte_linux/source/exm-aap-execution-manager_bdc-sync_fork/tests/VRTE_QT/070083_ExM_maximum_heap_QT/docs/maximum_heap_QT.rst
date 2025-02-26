070083_ExM_maximum_heap_QT
==========================

.. test_spec:: 070083_ExM_maximum_heap_QT
   :id: TS_BT_maximum_heap
   :status: accepted
   :tests: SWS_EM_02107, SWS_EM_EXT_181290,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    This test shall check the process's maximum heap usage is restricted according to the Process.stateDependentStartupConfig.resourceConsumption.heapUsage configuration defined in the execution manifest.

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
                    - resource consumption
                        - maximum heap usage : 60MB

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml
        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_A reports kRunning, it calls getrlimit to verify maximum heap usage for process_A.
                - after verify that, it calls malloc to allocate dynamic memory of size configured by the maximum heap.
                    - NOTE: malloc is called twice and the second call should failed because of the exceeded resource limit.
                        - the first call succeeds because the maximum  heap usage is not exceeded even if the size of heap used by the OS is taken into account.
                        - the second call fails because the maximum heap usage is exceeded when the size of the heap used by the OS is taken into account.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, it requests the state transition to DefaultFG::On via StateClient API to start process_A.
                - the stm_daemon_mock shall wait until all other tests are performed and then request DefaultFG::Off via the StateClient API.
                - the stm_daemon_mock requests the state transition to MachineFG::Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.


    **Test Case Design**

        Verify the process's maximum heap usage is restricted according to the Process.stateDependentStartupConfig.resourceConsumption.heapUsage configuration defined in the execution manifest.
        To verify this case, process_A uses malloc to allocate dynamic memory that exceeds the size of its resource and confirms that the request fails.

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

        4. Testing SWS_EM_02107, SWS_EM_EXT_181290: process_A calls getrlimit to verify the configured maximum heap usage.

            **Expected Result:**

                * The configured maximum heap value is 60MB.

        5. Testing SWS_EM_02107: process_A calls malloc to allocate dynamic memory of size by the maximum heap usage.

            **Expected Result:**

                * The first malloc call of the process should be succeeds.
                * The second malloc call of the process should be fails.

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


.. test-file:: 070083_ExM_maximum_heap_QT_report.xml
    :file: _test_reports/_bt_reports/070083_ExM_maximum_heap_QT_report.xml
    :id: BT_070083_ExM_maximum_heap_QT
    :auto_suites:
    :auto_cases: