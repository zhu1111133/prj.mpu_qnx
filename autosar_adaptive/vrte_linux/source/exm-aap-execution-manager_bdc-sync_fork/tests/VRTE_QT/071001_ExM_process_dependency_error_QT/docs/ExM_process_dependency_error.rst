071001_ExM_process_dependency_error_QT
======================================

.. test_spec:: 071001_ExM_process_dependency_error_QT
   :id: TS_BT_ProcessDependencyError
   :status: accepted
   :tests: SWS_EM_01001,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

    This test shall check how the Execution Management handles the errors occured during the dependency checks when dependent processes are not
    part of the same Function Group State.

    .. note::
        The Execution States are the process-states from the posix process from the view of the posix process.
        The Process States represents how the Execution Management traces/mirrors internally the posix process state.

    **Selected Test Case Elicitation Methods**
        - Requirements-based Test Definition

    **Pre-conditions**

        **Configuration:**

            **Base configuration**
                .. toctree::
                    :maxdepth: 1

                    ./generic_platform_case.rst
                    ../../common_models/dummy_ExMConfig.rst

            **Additional configuration**
                - aditional Processes
                    - process_B
                - additional mappings:
                    - process_B
                        - DefaultFG::Verify

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 1
                - process_A
                    - dependent of process B
                        - dependent type Running

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A shall implement gracefull termination by catching the SIGTERM signal

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_B shall implement gracefull termination by catching the SIGTERM signal,

            - stm_daemon_mock business logic
                - after started and sending the kRunning to the Execution Management it shall request the state transition DefaultFG::On via the StateClient API.
                - after 10 seconds, it shall request the state transition DefaultFG::Verify via the StateClient API.
                - after 10 seconds, it shall request the state transition DefaultFG::Off via the StateClient API.
                - after reaching DefaultFG:Off, it shall request the state transition MachineFG::Shutdown via the StateClient API.


    **Test Case Design**

        The Execution Management daemon shall perform state transitions to DefaultFG::On, DefaultFG::Verify, DefaultFG::Off  and then to MachineFG::Shutdown.

        The Execution Management shall try to spawn the process_A, which will be dependent to process_B, and a dependency error is expected
        since process_A and process_B are not part of the same FG state.


    **Test Steps**


        1. Execution Management daemon is started, parses the given configuration and the transition to MachineFG::Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns/starts stm_daemon_mock.
                * note: if stm_daemon_mock reports kRunning, or if MachineFG::Startup is reached is not relevant for this QT.
                * note: MachineFG::Startup should be reached, but it is out of scope for this test

        2. Testing SWS_EM_01001: stm_daemon_mock requests the state transitions to DefaultFG::On


            **Expected Result:**

                * During DefaultFG::On, check log for "FuncGroupStateDefinition::CheckDependencyError - Dependent application not present in state(DefaultFD::On), Dependency Error"
                * Verify that there is no posix process "proccess_A" running

        3. stm_daemon_mock requests the state transitions to DefaultFG::Verify


            **Expected Result:**

                * verify the "process_B" is running
                * note: This test step is aditionally done in order to prove that the process_B starts,
                  and the process_A in the previous test step is not spawned because of a dependency error

        4. stm_daemon_mock requests the state transitions to DefaultFG::Off


            **Expected Result:**

                * verify that "process_B" is no longer running
                * note: We are preparing for the complete machine shutdown

        5. stm_daemon_mock must request the MachineFG::Shutdown via the StateClient API

            **Expected Result:**

                * stm_daemon_mock itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 071001_ExM_process_dependency_error_QT_report.xml
    :file: _test_reports/_bt_reports/071001_ExM_process_dependency_error_QT_report.xml
    :id: BT_071001_process_dependency_error_QT
    :auto_suites:
    :auto_cases: