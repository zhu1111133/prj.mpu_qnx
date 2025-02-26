090084_ExM_exceed_max_functiongroup_QT
==============================

.. test_spec:: 090084_ExM_exceed_max_functiongroup_QT
   :id: TS_BT_EXM_exceed_max_functiongroup_QT
   :status: accepted
   :tests: SWS_EM_EXT_239968,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based, test_boundary
    This test verifies that the Execution Management shall terminate abnormally when number of FunctionGroup is exceed their maximum.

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

                    ../../common_models/minimal_platform/minimal_platform_case.rst
                    ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

            **Additional configuration**

                - DefaultFG[1-40] states:
                    - Off
                    - On

                - Mappings:
                    - process_A
                        - /FunctionGroups/DefaultFG[1-40]/On
                        - /FunctionGroups/MachineFG/On

            **Reduced configuration**

                - reduced contained process:
                    - stm_daemon_mock

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - There is no business logic because process_A is never spawned.

    **Test Case Design**

        | The Execution Management daemon shall terminate abnormally.
        | Verify the Execution Management terminate during start up sequence.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon terminate abnormally.
                * IMPORTANT: Execution management must output an error log to inform the developer of the reason for the error.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 090084_ExM_exceed_max_functiongroup_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090084_ExM_exceed_max_functiongroup_QT_report.xml
    :id: 090084_EXM_exceed_max_functiongroup_QT
    :auto_suites:
    :auto_cases: