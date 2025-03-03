090073_EXM_max_dependency_resolver_QT
==============================

.. test_spec:: 090073_EXM_max_dependency_resolver_QT
   :id: TS_BT_EXM_max_dependency_resolver_QT
   :status: accepted
   :tests: SWS_EM_EXT_239968,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks the process can spawn up when the dependency and resolver are maximum respectively.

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
                    - process_[1-50]

                - additional mappings:
                    - process_[1-50]
                        - /FunctionGroups/DefaultFG/On

                - process_[1-10]
                    - Dependency : none

                - process_[11-50]
                    - Dependency : proces_A running
                        - Note : This configuration shall test maximum number of Resolver. Because of process_[11-50] depends on process_A, process_[11-50] are started after process_A is started.

                - process_A
                    - Dependency : process_[1-10] running
                        - Note : This configuration shall test maximum number of Dependency. Because of process_A depends on process_[1-10], process_A is started after process_[1-10] are started.

            **Reduced configuration**
                - reduced mappings:
                    - /FunctionGroups/DefaultFG/Verify

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A and process_[1-50] business logic
                - after process_A and process_[1-50] is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A and process_[1-50] shall implement gracefull termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, it requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A and process_[1-50].
                    - check that process_A is started after process_[1-10] is started.
                    - check that process_[11-50] is started after process_A is started.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to terminate all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon shall spawn and start process_A and process_[1-50].
        | Verify process_A and process_[11-50] can spawn up when the dependency and resolver are maximum respectively.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_EXT_239968: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore process_A and process_[1-50] is started.

            **Expected Result:**

                * The report value from the ara::exec::StateClient::SetState shall not contain any error.
                * process_A is started after process_[1-10] is started.
                * process_[11-50] is started after process_A is started.

        4. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * The report value from the ara::exec::StateClient::SetState shall not contain any error.

        5. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090073_EXM_max_dependency_resolver_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090073_EXM_max_dependency_resolver_QT_report.xml
    :id: 090073_EXM_max_dependency_resolver_QT
    :auto_suites:
    :auto_cases: