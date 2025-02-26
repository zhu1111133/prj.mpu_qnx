070040_ExM_env_var_QT
=====================

.. test_spec:: 070040_ExM_env_var_QT
   :id: TS_BT_ExM_environment_variables_QT
   :status: accepted
   :tests: SWS_EM_02246, SWS_EM_02247, SWS_EM_02248, SWS_EM_02249,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test shall verify that the Execution Management prepares environment variables based on the configuration from
    Machine.environmentVariable and Process.environmentVariable and pass them to any starting processes.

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
                - qt_am_machine
                    - environment variables:
                        - MachineSpecificEnvVar=1
                        - OverwrittenVar=2
                        - EmptyVarGlobal=
                - process_A
                    - environment variables:
                        - ProcessSpecificEnvVar=4
                        - OverwrittenVar=5
                        - EmptyVarProcess=


            .. uml:: diagrams/deployment/minimal_platform.puml

            .. uml:: diagrams/state/minimal_platform.puml

        **Business logic for applications**

             - stm_daemon_mock business logic
                - after stm_daemon_mock has started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/MachineFG via the StateClient API.
                - IMPORTANT:
                    - this is mandatory in order to stop all processes from the minimal_platform, including the stm_daemon_mock itself.


            - process_A business logic
                - after process_A is started, it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_A reports kRunning, it checks the environment variables prepared by the Execution Management daemon.
                - process_A shall implement graceful termination by catching the SIGTERM signal (see [SWS_EM_01055]),


    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A.
        Therefore process_A is a child-process from the Execution Management daemon.
        The environmental variables passed to process_A should have the values mentioned in the configuration. The environment variables
        can be set at global and process level. When process environment variables missing, the process_A has the environment variables
        passed by machine. When the same environment variable is set at global and process level, the value of variables will be the
        one set at process level. When an env variable has no value, then the value will be set as an empty string.


    **Test Steps**


        1. Execution Management daemon is started. It parses the configuration and the /FunctionGroups/MachineFG/Startup state transition is started.

            **Expected Result:**

                * The Execution Management daemon spawns/starts process_A and stm_daemon_mock.
                * IMPORTANT: these result is not to be tested as part of this QT.


        2. process_A reports kRunning to the Execution Management demon.

                    **Expected Result:**

                        * The Execution Management daemon receives the kRunning from process_A.
                        * Test that no error value returned to process_A returned via ExecutionClient API.


        3. Testing SWS_EM_02247. The MachineSpecificEnvVar is passed at global level and there is not a process env variable
        with the same name.

             **Expected Result:**
             * The process_A has the value of MachineSpecificEnvVar 1.

        4. Testing SWS_EM_02249. The EmptyVarGlobal is passed at global level and the EmptyVarProcess is passed at process level.

            INFO: EmptyVarGlobal and EmptyVarProcess are environment variables, that have TagWithOptionalValue.value missing.

        **Expected Result:**

            * The process_A has the values of EmptyVarGlobal and EmptyVarProcess as empty stings.

        5. Testing SWS_EM_02248. The OverwrittenVar is passed for both global and process level.

            INFO: The OverwrittenVar is an environment variable configured within both the Execution Manifest (with value 5)
            and the Machine Manifest (with value 2).

        **Expected Result:**

            * Execution Management should pass the env variable from the Execution Manifest.
            * The process_A should have the value of OverwrittenVar 5.

        6. Testing SWS_EM_02246. ProcessSpecificEnvVar is passed only at process level.

        **Expected Result:**

            * The process_A has the value of ProcessSpecificEnvVar 4.


        7. stm_daemon_mock must request the /FunctionGroups/MachineFG via the StateClient API

            **Expected Result:**

                * process_A and stm_daemon_mock itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070040_ExM_env_var_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070040_ExM_env_var_QT_report.xml
    :id: BT_070040_env_var_QT
    :auto_suites:
    :auto_cases: