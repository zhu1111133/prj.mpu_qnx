090088_ExM_exceed_max_argenvlength_QT
=====================================

.. test_spec:: 090088_ExM_exceed_max_argenvlength_QT
   :id: TS_BT_EXM_argenvlength_QT
   :status: accepted
   :tests: SWS_EM_EXT_239968,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based, test_boundary

    This test verifies that the Execution Management shall terminate abnormally when length of argument is exceed their maximum.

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

                - process_A
                    - Process arguments:
                        - executable path : "/opt/vrte/tests/VRTE_BT/090072_EXM_max_arg_env_fgs_QT/apps/process_A/bin_123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901/process_A_090088"
                        - Note : This configuration tests when the maximum length of arguments is exceeded.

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

        - none.


.. test-file:: 090088_ExM_exceed_max_argenvlength_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090088_ExM_exceed_max_argenvlength_QT_report.xml
    :id: 090088_ExM_exceed_max_argenvlength_QT
    :auto_suites:
    :auto_cases: