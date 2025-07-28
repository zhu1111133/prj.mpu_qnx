090075_EXM_max_arg_env_size_QT
==============================

.. test_spec:: 090075_EXM_max_arg_env_size_QT
   :id: TS_BT_EXM_max_arg_env_size_QT
   :status: accepted
   :tests: SWS_EM_EXT_239968,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based, test_boundary

    This test verifies that the process can spawn up when the argument and environment variable strings are at their maximum values.

    **Test Environment**
        The script `bt_setup.py` is used to build the binary tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `bt_run.py` to handle test execution.
        The build artifacts are the test executables and various dynamic and static libraries and generated files from ARXML.
        The target image for the Binary tests downloads the required libraries from the conan packages.
 
    **Test Preparation**
        The Binary Tests are run via the script `bt_run.py`. The tests are built and copied over to the QEMU machine. 
        Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
        The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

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
                    - Process arguments:
                        - 1st argument : "/opt/vrte/tests/VRTE_BT/090075_EXM_max_arg_env_size_QT/apps/process_A/bin/process_A_090075"
                        - 2nd argument : "01234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789"
                        - Note : This configuration tests the maximum number of strings to set in a process argument.

                    - environment variables:
                        - 1st environment variables : "LD_LIBRARY_PATH=/opt/vrte/rb-com/lib:/opt/vrte/lib:/opt/vrte/usr/lib:/usr/lib:/lib:/proc/boot"
                        - 2nd environment variables : "ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/tests/VRTE_BT/090075_EXM_max_arg_env_size_QT/apps/process_A/etc/ecu-cfg/ar-21-11"
                        - 3rd environment variables : "PROCESSIDENTIFIER=process_A"
                        - 4th environment variables : "ENV1=012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234"
                        - 5th environment variables : "EXECUTABLE_VERSION="
                        - Note : This configuration tests the maximum number of strings to set in a process's environment variables.

            **Reduced configuration**
                - reduced mappings:
                    - /FunctionGroups/DefaultFG/Verify

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - Verify that the number of characters in process_A's argument is 500.
                - Verify that the number of characters in process_A's environment variables is 500.
                - process_A shall implement gracefull termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A.
                - Verify that process_A has been started and transitioned to DefaultFG/On.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to terminate all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon shall spawn and start process_A.
        | Verify that prosess_A transitions to “DefaultFG/On”.
        | Verify that the maximum string can be set to the argument of prosess_A.
        | Verify that the maximum string can be set to the environment variable of prosess_A.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_EXT_239968: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_A is started.

            **Expected Result:**
                * The report value from the ara::exec::StateClient::SetState shall not contain any error.               

        4. Testing SWS_EM_EXT_239968: Verify the number of characters in the argument of process_A.

            **Expected Result:**

                * The number of characters in the argument for process_A matches 500.                

        5. Testing SWS_EM_EXT_239968: Verify the number of characters in the environment variable of process_A.

            **Expected Result:**

                * The number of characters in the environment variable for process_A matches 500.
        
        6. Testing SWS_EM_EXT_239968: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**
                * The report value from the ara::exec::StateClient::SetState shall not contain any error.  

        7. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090075_EXM_max_arg_env_size_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090075_EXM_max_arg_env_size_QT_report.xml
    :id: 090075_EXM_max_arg_env_size_QT
    :auto_suites:
    :auto_cases: