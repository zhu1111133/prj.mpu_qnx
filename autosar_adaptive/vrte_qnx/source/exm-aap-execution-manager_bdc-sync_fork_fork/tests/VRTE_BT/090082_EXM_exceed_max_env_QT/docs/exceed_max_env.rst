090082_EXM_exceed_max_env_QT
============================

.. test_spec:: 090082_EXM_exceed_max_env_QT
   :id: TS_BT_EXM_exceed_max_env_QT
   :status: accepted
   :tests: SWS_EM_EXT_239968,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC
   :tags: test_req_based, test_boundary

    This test verifies that the Execution Management shall fail spawning the process when environment variables is exceed maximum.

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
                    - environment variables:
                        - 1st environment variables : "EXECUTABLE_VERSION="
                        - 2nd environment variables : "LD_LIBRARY_PATH=/opt/vrte/rb-com/lib:/opt/vrte/lib:/opt/vrte/usr/lib:/usr/lib:/lib:/proc/boot"
                        - 3rd environment variables : "ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/tests/VRTE_BT/090082_EXM_exceed_max_env_QT/apps/process_A/etc/ecu-cfg/ar-21-11"
                        - 4th environment variables : "PROCESSIDENTIFIER=process_A"
                        - [5th-21th] environment variables : "ENV[1-17]=[1-17]"
                        - Note : This configuration tests when the maximum number of environment variables per process is exceeded.

            **Reduced configuration**

                - reduced mappings:
                    - /FunctionGroups/DefaultFG/Verify

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - There is no business logic because process_A is never spawned.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A.
                    - check that Verify failed to start process_A.
                    - check that Verify state was set (SetState is fail).
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to terminate all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon shall fails to start process_A.
        | Verify the state transition behavior when environment variables is exceed maximum.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_EXT_239968: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore failt to start the process_A.

            **Expected Result:**
                * The report value from the ara::exec::StateClient::SetState shall contain the error.
                * Verify that the error log output when exceeds number of environment variables in EXM log.

        4. Testing SWS_EM_EXT_239968: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * The report value from the ara::exec::StateClient::SetState shall not contain any error.
                * Verify that the current state is /FunctionGroups/DefaultFG/Off in EXM log.

        5. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090082_EXM_exceed_max_env_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090082_EXM_exceed_max_env_QT_report.xml
    :id: 090082_EXM_exceed_max_env_QT
    :auto_suites:
    :auto_cases: