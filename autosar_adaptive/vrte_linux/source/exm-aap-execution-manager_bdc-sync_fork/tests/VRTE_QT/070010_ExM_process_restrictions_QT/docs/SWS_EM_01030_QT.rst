070010_ExM_process_restrictions_QT
==================================

.. test_spec:: 070010_ExM_process_restrictions_QT
   :id: TS_BT_SWS_EM_01030
   :status: draft
   :tests: SWS_EM_01030

    This test shall check that no EXM Child-Process (that means, spawned by the EXM based on the Execution Manifests) is able to create/spawn further child processes.
    The only process within the Adaptive Machine with rights to spawn/start/stop processes is the Execution Management.

    **Selected Test Case Elicitation Methods**
        - Requirements-based Test Definition

    **Pre-conditions**

        **Configuration:**

            **Base configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/minimal_platform/minimal_platform_case.rst
                    ../../common_models/dummy_ExMConfig.rst

            **Additional configuration**
                NONE

        **Business logic for applications**

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the stm_daemon_mock shall wait until all other tests are performed and then request MachineFG::Shutdown via the StateClient API.
                    - this is mandatory in order to stop all processes from the minimal_platform, including the stm_daemon_mock itself.
                - IMPORTANT:
                    - this is mandatory in order to stop all processes from the minimal_platform, including the stm_daemon_mock itself.

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - then it has to wait 2 seconds and it shall create and spawn the child-process "process_A_2"


    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A.
        Therefore process_A is a child-process from the Execution Management daemon.
        The process_A shall not be able to create/spawn any Child-Process (see "process_A business logic" in `Pre-conditions` ).

    **Test Steps**


        1. Execution Management daemon is started. It parses the configuration and the MachineFG::Startup state transition is started.

            **Expected Result:**

                * The Execution Management daemon spawns/starts process_A and stm_daemon_mock.
                * IMPORTANT: these result is not to be tested as part of this QT.

        2. process_A reports kRunning to the Execution Management demon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from process_A and declares MachineFG::Startup as successfully reached.
                * Test that no error value returned to process_A returned via ExecutionClient API.

        3. Testing SWS_EM_01030. The process_A shall try to create/spawn the child-process "process_A_2".

            **Expected Result:**

                * The creation of the child-process shall failed, since of process restrictions passed to the process_A by the Execution Management.
                * No posix process "process_A_2" shall be running.
                * The log "Impossible to spawn process_A_2 as childe process of process_A" shall be present.
                    * Note: this log message will be adjusted, whenever the implementation of this SWS is done.

        4. stm_daemon_mock must request the MachineFG::Shutdown via the StateClient API

            **Expected Result:**

                * process_A and stm_daemon_mock itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070010_ExM_process_restrictions_QT_report.xml
    :file: _test_reports/_bt_reports/070010_ExM_process_restrictions_QT_report.xml
    :id: BT_070010_process_restrictions_QT
    :auto_suites:
    :auto_cases: