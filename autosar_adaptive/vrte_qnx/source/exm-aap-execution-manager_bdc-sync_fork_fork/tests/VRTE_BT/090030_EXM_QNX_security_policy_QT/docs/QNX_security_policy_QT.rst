090030_EXM_QNX_security_policy_QT
=================================

.. test_spec:: 090030_EXM_QNX_security_policy_QT
   :id: TS_BT_QNX_security_policy_QT
   :status: accepted
   :tests: SWS_EM_EXT_175212, SWS_EM_EXT_184464,
           SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks:
    
    - that the QNX security policy type in the arxml configuration is supported by QNX
    - that the EXM daemon is capable to open the secpol.bin via the ExMConfig library
    - and that the QNX security policy is set correctly for processes spawned from the exm daemon.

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
                    ../../ExMConfigs/qnx_security_policy/docs/ExMConfig_qnx_security_policy.rst

            **Additional configuration**
                - additional Processes
                    - process_B
                    - dummy_app
                        - IMPORTANT: This process is for confirming the creation of child processes, and is not based on AUTOSAR specifications.
                        - NOTE: This configuration shall test [SWS_EM_EXT_175212][SWS_EM_EXT_184464]
                - additional mappings:
                    - process_B
                        - /FunctionGroups/DefaultFG/Verify

                - process_A
                    - securityPolicyDetails : no configuration
                        - NOTE: No change from base configuration. This configuration shall test [SWS_EM_EXT_184464]

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - securityPolicyDetails : SecPolB_t
                        - NOTE: This configuration shall test [SWS_EM_EXT_175212]

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_A reports kRunning, get the QNX security policy type name of the own process via the libsecpol API.
                    - NOTE: the QNX security policy type name is retrieved based on the type Id.
                    - the security policy type name is default.
                        - IMPORTANT: process_A inherits the Execution Management QNX security policy because no QNX security policy type is configured in its arxml configuration.
                - after checking the QNX security policy type name, process_A spawns dummy_app.
                    - verify that dummy_app spawn is successful.
                    - before terminating the this QT, the dummy_app shall be cleanly terminated.
                - process_A shall implement graceful termination by catching the SIGTERM signal.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_B reports kRunning, get the security policy type name of the own process via the libsecpol API.
                    - NOTE: the QNX security policy type name is retrieved based on the type Id.
                    - the security policy type name is SecPolB_t.
                - after checking the security policy type name, process_B spawns dummy_app.
                    - verify that dummy_app spawn is failed.
                        - IMPORTANT: security policy assigned to process_B does not allow spawning of child processes.
                - process_B shall implement graceful termination by catching the SIGTERM signal.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A.
                - after stm_daemon_mock shall request /FunctionGroups/DefaultFG/Verify to start Process_B (which has a QNX security policy type).
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

            - dummy_app
                - after dummy_app is started it terminates with EXIT_SUCCESS.
                    - NOTE: this process terminates immediately with EXIT_SUCCESS because it only checks whether processes can be spawned from process_A and process_B.

        **Advance preparation**
            
            - deploy secpol.bin to the QNX execution environment and enable the QNX security policy.
            - see further details in :ref:`QNX Security Policy Mechanism<qnx_security_policy_mechanism>`.

    **Test Case Design**

        | The Execution Management daemon spawns process_A and process_B with a state transition request to /FunctionGroups/DefaultFG/On.
        | Each process spawned from the Execution Management verify that its own security policy is correctly assigned.
        | It also checks whether spawning child processes is allowed according to the assigned security policy.
        | - process_A has not configured the QNX security policy type in the arxml configuration, so it inherits the Execution Management security policy.
        |     - process_A is allowed to spawn child processes.
        | - process_B has configured the QNX security policy type in the arxml configuration, so the security policy defined in arxml is applied.
        |     - process_B is not allowed to spawn child processes.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_A and process_B are started.

            **Expected Result:**

                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.

        4. Testing SWS_EM_EXT_184464: process_A verify the security policy type name of its own process.

            **Expected Result:**

                * Verify that the security policy type name is default.

        5. Testing SWS_EM_EXT_184464: process_A spawns dummy_app.

            **Expected Result:**

                * verify that dummy_app spawn is successful.
                * NOTE: after that the dummy_app shall be cleanly terminated.

        6. Testing SWS_EM_EXT_175212: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API, process_B verify the security policy type name of its own process.

            **Expected Result:**

                * Verify that the security policy type name is SecPolB_t.
                * Verify that the current state is /FunctionGroups/DefaultFG/Verify in EXM log.

        7. Testing SWS_EM_EXT_175212: process_B spawns dummy_app.

            **Expected Result:**

                * verify that dummy_app spawn is failed.

        8. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * State transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        9. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090030_EXM_QNX_security_policy_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090030_EXM_QNX_security_policy_QT_report.xml
    :id: BT_090030_EXM_QNX_security_policy_QT
    :auto_suites:
    :auto_cases:
