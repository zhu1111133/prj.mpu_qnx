070061_ExM_state_management_unexpected_termination_QT
=====================================================

.. test_spec:: 070061_ExM_state_management_unexpected_termination_QT
   :id: TS_BT_ExM_state_management_unexpected_termination
   :status: accepted
   :tests: SWS_EM_02313, SWS_EM_02543, SWS_EM_02541, SWS_EM_02278,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks the error handling from Execution Management towards State Management if an unexpected termination of a process occurs during a state transition.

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
        - Interface Tests

    **Pre-conditions**

        **Configuration:**

            **Base configuration**
                .. toctree::
                    :maxdepth: 1

                    ../../common_models/generic_platform/generic_platform_case.rst
                    ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

            **Additional configuration**

                - additional Processes
                    - process_B
                    - process_C
                    - process_D
                    - process_E
                    - process_F

                - additional mappings:
                    - process_B
                        - FunctionGroups/DefaultFG2/On
                        - ExecutionError 2
                            - Note: this configuration shall test [SWS_EM_02541]
                    - process_C
                        - FunctionGroups/DefaultFG3/On   
                    - process_D
                        - FunctionGroups/DefaultFG3/On 
                    - process_E
                        - FunctionGroups/DefaultFG3/On 
                    - process_F
                        - FunctionGroups/DefaultFG3/On             

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

                - process_C
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1

                - process_D    
                    - reporting process
                    - self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1   

                - process_E    
                    - reporting process
                    - self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1   

                - process_F  
                    - reporting process
                    - self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1        

                - additional function groups:
                    - DefaultFG2
                    - DefaultFG3

                - DefaultFG2
                    - claimedFunctionGroup for SoftwareCluster SWCL_ExM_QT
                    - states
                        - Off
                        - On
                        - Verify
                    - referenced by FunctionGroupSet QT_AM_FunctionGroupSet

                - DefaultFG3
                    - claimedFunctionGroup for SoftwareCluster SWCL_ExM_QT
                    - states
                        - Off
                        - On
                        - Verify
                    - referenced by FunctionGroupSet QT_AM_FunctionGroupSet    

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started, terminate with EXIT_FAILURE.

            - process_B business logic
                - after process_B is started, terminate with EXIT_FAILURE.

            - process_C business logic
                - after process_C is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_C is reporting kRunning, it terminates with EXIT_FAILURE.    

            - process_D business logic
                - after process_D is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_D is reporting kRunning, it terminates itself.

            - process_E business logic
                - after process_E is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_E is reporting kRunning, it terminates itself.      

            - process_F business logic
                - after process_F is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after process_F is reporting kRunning, it terminates itself.      

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after started and sending the kRunning to the Execution Management it shall request the state transition /FunctionGroups/DefaultFG/On via the StateClient API.
                    - check the result of SetState is kFailedUnexpectedTerminationOnEnter.
                        - This shall test SWS_EM_02313.
                    - check ExecutionError FunctionGroup "DefaultFG".
                        - This shall test SWS_EM_02543, Since default value shall be 1.
                - after get error of state transition DefaultFG, stm_daemon_mock shall request the state transition /FunctionGroups/DefaultFG2/On via the StateClient API.
                    - check the result of SetState is kFailedUnexpectedTerminationOnEnter.
                    - check ExecutionError FunctionGroup "DefaultFG2".
                        - Testing SWS_EM_02313 with configured ExecutionError (SWS_EM_02541)
                - after get error of state transition DefaultFG2, stm_daemon_mock shall request the state transition /FunctionGroups/DefaultFG3/On via the StateClient API.
                    - check the result of SetState is kFailedUnexpectedTerminationOnEnter.
                    - check ExecutionError FunctionGroup "DefaultFG3".
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/MachineFG via the StateClient API.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        The Execution Management daemon shall spawn and start the process_A, process_B, process_C, process_D and process_E.
            - process_A is spawned and started with a state transition to /FunctionGroups/DefaultFG/On.
            - process_B is spawned and started with a state transition to /FunctionGroups/DefaultFG2/On.
            - process_C, process_D, process_E and process_F are spawned and started with a state transition to /FunctionGroups/DefaultFG3/On.
        Both process_A and process_B terminate unexpectedly after spawning by Execution Management.
        process_A terminates unexpectedly, SetState API fails and ExecutionError is set to 1(default value, SWS_EM_02543).
        process_B terminates unexpectedly, SetState API fails and ExecutionError is set to 2(configured value, SWS_EM_02313, SWS_EM_02541).
        Process_C terminates unexpectedly after reporting kRunning, but when the state transition is still in progress, there are processes (process_D, process_E and process_F) assigned to /FunctionGroups/DefaultFG3/On that have not yet reported kRunning. 

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. Testing SWS_EM_02313, SWS_EM_02278: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and process_A terminates unexpectedly during startup.

            **Expected Result:**
                * Verify process_A terminated unexpectedly in EXM log.
                * The return value from ara::exec::StateClient::SetState is kFailedUnexpectedTerminationOnEnter.

        4. Testing SWS_EM_02543: stm_daemon_mock requests to get a ExecutionError via the StateClient API.

            **Expected Result:**

                * The ExecutionError error value is 1(default value).

        5. Testing SWS_EM_02313, SWS_EM_02278: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG2/On via the StateClient API, and process_B terminates unexpectedly during startup.

            **Expected Result:**
                * Verify process_B terminated unexpectedly in EXM log.
                * The return value from ara::exec::StateClient::SetState is kFailedUnexpectedTerminationOnEnter.

        6. Testing SWS_EM_02313 and SWS_EM_02541: stm_daemon_mock requests to get a ExecutionError via the StateClient API.

            **Expected Result:**

                * The ExecutionError error value is 2.

        7. Testing SWS_EM_02313: stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG3/On via the StateClient API, and therefore the process_C, process_D, process_E and process_F are started.

            **Expected Result:**
                * Process_C, process_D, process_E and process_F are started with no error. 

        8. Process_C reports kRunning and, while the transition is still in progress, terminates unexpectedly after reporting kRunning.   

            **Expected Result:**
                * Verify process_C terminated unexpectedly in EXM log.
                * The return value from ara::exec::StateClient::SetState is kFailedUnexpectedTerminationOnEnter.
                * Process_C, process_D, process_E and process_F self terminate with success.

        9. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 070061_ExM_state_management_unexpected_termination_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070061_ExM_state_management_unexpected_termination_QT_report.xml
    :id: BT_070061_state_management_unexpected_termination_QT
    :auto_suites:
    :auto_cases: