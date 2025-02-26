090087_EXM_exceed_max_secpolname_QT
==============================

.. test_spec:: 090087_EXM_exceed_max_secpolname_QT
   :id: TS_BT_EXM_exceed_max_seqpol_QT
   :status: accepted
   :tests: SWS_EM_EXT_239968,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based, test_boundary

    This test checks the ExM process terminates abnormally during startup when the security policy type name is exceed maximum length.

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
                    ../../ExMConfigs/qnx_security_policy_dummy/docs/ExMConfig_qnx_security_policy_dummy.rst

            **Additional configuration**

                - additional mappings:
                    - process_A
                        - securityPolicyDetails : SecPol101_0123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890
                        - Note: this configuration shall test [SWS_EM_EXT_239968]

            **Reduced configuration**

                - reduced contained process:
                    - stm_daemon_mock

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - There is no business logic because process_A is never spawned.

    **Test Case Design**

        | The Execution Management daemon shall terminates abnormally during startup during startup sequence.
        | Verify Execution Management daemon can output error log and terminate abnormally when the security policy type name is exceed maximum number.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon terminates abnormally during startup .
                * IMPORTANT: Execution management must output an error log to inform the developer of the reason for the error.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090087_EXM_exceed_max_secpolname_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090087_EXM_exceed_max_secpolname_QT_report.xml
    :id: 090087_EXM_exceed_max_secpolname_QT
    :auto_suites:
    :auto_cases: