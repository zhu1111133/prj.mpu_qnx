090093_ExM_exceed_max_process_arpath_QT
=======================================

.. test_spec:: 090093_ExM_exceed_max_process_arpath_QT
   :id: TS_BT_ExM_exceed_max_process_arpath_QT
   :status: accepted
   :tests: SWS_EM_EXT_239968,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC
   :tags: test_req_based, test_boundary

    This test verifies that the Execution Management shall terminate abnormally when the ArPath of a process configured with Arxml exceeds the max length.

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
                - process_B
                    - process ARPath
                        - /xaap01_128_2345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901
                          /xaap02_128_234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /xaap03_128_234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /xaap04_128_234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /xaap05_128_234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /xaap06_128_234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /xaap07_128_234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          /Processes
                          /process_A128_4567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
                          (Total 1025 characters(Max length exceeded by 1))

            .. uml:: diagrams/deployment.puml

            .. uml:: diagrams/state_machines.puml

        **Business logic for applications**

            - stm_daemon_mock business logic
                - There is no business logic because stm_daemon_mock is never spawned.

            - process_A business logic
                - There is no business logic because process_A is never spawned.

            - process_B business logic
                - There is no business logic because process_B is never spawned.

    **Test Case Design**

        | The Execution Management daemon shall terminates abnormally during startup during startup sequence.
        | Verify Execution Management daemon can output error log and terminate abnormally when the ArPath of a process configured with Arxml exceeds the max length.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon terminates abnormally at startup because the ArPath of a process exceeds the maximum length.
                * IMPORTANT: Execution management must output an error log to inform the developer of the reason for the error.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 090093_ExM_exceed_max_process_arpath_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090093_ExM_exceed_max_process_arpath_QT_report.xml
    :id: BT_090093_ExM_exceed_max_process_arpath_QT
    :auto_suites:
    :auto_cases: