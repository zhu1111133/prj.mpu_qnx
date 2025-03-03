070010_ExM_process_restrictions_QT
==================================

.. test_spec:: 070010_ExM_process_restrictions_QT
   :id: TS_BT_SWS_EM_01030
   :status: draft
   :tests: SWS_EM_01030
   :tags: test_req_based

    This test shall check that no EXM Child-Process (that means, spawned by the EXM based on the Execution Manifests) is able to create/spawn further child processes.
    The only process within the Adaptive Machine with rights to spawn/start/stop processes is the Execution Management.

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

                    ../../common_models/minimal_platform/minimal_platform_case.rst
                    ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

            **Additional configuration**
                NONE

        **Business logic for applications**

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/MachineFG via the StateClient API.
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


        1. Execution Management daemon is started. It parses the configuration and the /FunctionGroups/MachineFG/Startup state transition is started.

            **Expected Result:**

                * The Execution Management daemon spawns/starts process_A and stm_daemon_mock.
                * IMPORTANT: these result is not to be tested as part of this QT.

        2. process_A reports kRunning to the Execution Management demon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from process_A and declares /FunctionGroups/MachineFG/Startup as successfully reached.
                * Test that no error value returned to process_A returned via ExecutionClient API.

        3. Testing SWS_EM_01030. The process_A shall try to create/spawn the child-process "process_A_2".

            **Expected Result:**

                * The creation of the child-process shall failed, since of process restrictions passed to the process_A by the Execution Management.
                * No posix process "process_A_2" shall be running.
                * The log "Impossible to spawn process_A_2 as childe process of process_A" shall be present.
                    * Note: this log message will be adjusted, whenever the implementation of this SWS is done.

        4. stm_daemon_mock must request the /FunctionGroups/MachineFG via the StateClient API

            **Expected Result:**

                * process_A and stm_daemon_mock itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070010_ExM_process_restrictions_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070010_ExM_process_restrictions_QT_report.xml
    :id: BT_070010_process_restrictions_QT
    :auto_suites:
    :auto_cases: