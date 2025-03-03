090091_ExM_exceed_max_startup_config_QT
================================================

.. test_spec:: 090091_ExM_exceed_max_startup_config_QT
   :id: TS_BT_ExM_exceed_max_startup_config_QT
   :status: accepted
   :tests: SWS_EM_EXT_239968,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based, test_boundary

    This test checks the ExM process terminates abnormally during startup when the startup configuration is exceed maximum respectively.

    **Test Environment**
        The script `bt_setup.py` is used to build the component tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `bt_run.py` to handle test execution.
        The build artifacts are the test executables and various dynamic and static libraries and generated files from ARXML.
        The target image for Binary tests downloads the required libralies form conan pacakge.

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

                - additional function group state:
                    - /FunctionGroups/DefaultFG
                        - states
                            - Verify[1-10]

                - additional mappings:
                    - process_A
                        - StateDependentStartupConfig(1)
                            - /FunctionGroups/DefaultFG/On
                            - StartupConfig1
                                - Argument = "1st"
                        - StateDependentStartupConfig(2)
                            - /FunctionGroups/DefaultFG/Verify1
                            - StartupConfig2
                                - Argument = "2nd"
                        - StateDependentStartupConfig(3)
                            - /FunctionGroups/DefaultFG/Verify2
                            - StartupConfig3
                                - Argument = "3rd"
                        - StateDependentStartupConfig(4)
                            - /FunctionGroups/DefaultFG/Verify3
                            - StartupConfig4
                                - Argument = "4th"
                        - StateDependentStartupConfig(5)
                            - /FunctionGroups/DefaultFG/Verify4
                            - StartupConfig5
                                - Argument = "5th"
                        - StateDependentStartupConfig(6)
                            - /FunctionGroups/DefaultFG/Verify5
                            - StartupConfig6
                                - Argument = "6th"
                        - StateDependentStartupConfig(7)
                            - /FunctionGroups/DefaultFG/Verify6
                            - StartupConfig7
                                - Argument = "7th"
                        - StateDependentStartupConfig(8)
                            - /FunctionGroups/DefaultFG/Verify7
                            - StartupConfig8
                                - Argument = "8th"
                        - StateDependentStartupConfig(9)
                            - /FunctionGroups/DefaultFG/Verify8
                            - StartupConfig9
                                - Argument = "9th"
                        - StateDependentStartupConfig(10)
                            - /FunctionGroups/DefaultFG/Verify9
                            - StartupConfig10
                                - Argument = "10th"
                        - StateDependentStartupConfig(11)
                            - /FunctionGroups/DefaultFG/Verify10
                            - StartupConfig11
                                - Argument = "11th"
                        - Note: this configuration shall test [SWS_EM_EXT_239968]

            **Reduced configuration**

                - reduced processes:
                    - stm_daemon_mock

                - reduced function group state:
                    - /FunctionGroups/DefaultFG
                        - states
                            - Verify

                - reduced mappings:
                    - process_A
                        - /FunctionGroups/DefaultFG/Verify

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - There is no business logic because process_A is never spawned.

    **Test Case Design**

        | The Execution Management daemon shall terminates abnormally during startup during startup sequence.
        | Verify Execution Management daemon can output error log and terminate abnormally when the dependency is exceed maximum number of respectively.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon terminates abnormally during startup .
                * IMPORTANT: Execution management must output an error log to inform the developer of the reason for the error.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090091_ExM_exceed_max_startup_config_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090091_ExM_exceed_max_startup_config_QT_report.xml
    :id: BT_090091_ExM_exceed_max_startup_config_QT
    :auto_suites:
    :auto_cases: