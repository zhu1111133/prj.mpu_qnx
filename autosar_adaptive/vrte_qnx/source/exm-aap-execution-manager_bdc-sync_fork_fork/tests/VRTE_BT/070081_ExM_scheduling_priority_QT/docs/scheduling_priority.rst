070081_ExM_scheduling_priority_QT
=================================

.. test_spec:: 070081_ExM_scheduling_priority_QT
   :id: TS_BT_ExM_scheduling_priority
   :status: accepted
   :tests: SWS_EM_01015, SWS_EM_EXT_216702,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks if the Execution Management is setting according to the process scheduling priority defined in the execution manifest configuration.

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
                    - process_B
                    - process_C
                    - process_D
                    - process_E
                    - process_F
                    - process_G
                    - process_H
                - additional mappings:
                    - process_B
                        - /FunctionGroups/DefaultFG/On
                    - process_C
                        - /FunctionGroups/DefaultFG/On
                    - process_D
                        - /FunctionGroups/DefaultFG/On
                    - process_E
                        - /FunctionGroups/DefaultFG/On
                    - process_F
                        - /FunctionGroups/DefaultFG/On
                    - process_G
                        - /FunctionGroups/DefaultFG/On
                    - process_H
                        - /FunctionGroups/DefaultFG/On

                - process_A
                    - RoundRobin, prio 0
                        - Note Base configuration setting is RoundRobin, prio 1. This configuration shall test [SWS_EM_01015]

                - process_B
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 99
                        - Note Maximum value of RoundRobin on Linux. This configuration shall test [SWS_EM_01015]

                - process_C
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - RoundRobin, prio 255
                        - Note Maximum value of RoundRobin on QNX. This configuration shall test [SWS_EM_01015]

                - process_D
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - FIFO, prio 99
                        - Note Maximum value of FIFO on Linux. This configuration shall test [SWS_EM_01015]

                - process_E
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - FIFO, prio 255
                        - Note Maximum value of FIFO on QNX. This configuration shall test [SWS_EM_01015]

                - process_F
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - FIFO, prio -1
                        - Note This configuration shall test [SWS_EM_01015]

                - process_G
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - Other, prio 0
                        - Note This configuration shall test [SWS_EM_01015 and SWS_EM_EXT_216702]

                - process_H
                    - reporting process
                    - non-self terminating process
                    - enter and exit timeout : 10000 ms
                    - Other, prio 99
                        - Note This configuration shall test [SWS_EM_01015]

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_A deploys the file "process_A_running.txt" after reporting kRunning.
                - process_A shall implement graceful termination by catching the SIGTERM signal.
                - IMPORTANT:
                    - Since priority only allows values more than 0, the process will not spawn and start.

            - process_B business logic
                - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_B deploys the file "process_B_running.txt" after reporting kRunning.
                - Check the setting value of the scheduling priority.
                    - the scheduling priority value is 99.
                - process_B shall implement graceful termination by catching the SIGTERM signal.

            - process_C business logic
                - after process_C is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_C deploys the file "process_C_running.txt" after reporting kRunning.
                - Check the setting value of the scheduling priority.
                    - the scheduling priority value is 255.
                - process_C shall implement graceful termination by catching the SIGTERM signal.
                - IMPORTANT:
                    - Since the maximum value of priority on Linux is 99, for Linux the process will not spawn and start.

            - process_D business logic
                - after process_D is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_D deploys the file "process_D_running.txt" after reporting kRunning.
                - Check the setting value of the scheduling priority.
                    - the scheduling priority value is 99.
                - process_D shall implement graceful termination by catching the SIGTERM signal.

            - process_E business logic
                - after process_E is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_E deploys the file "process_E_running.txt" after reporting kRunning.
                - Check the setting value of the scheduling priority.
                    - the scheduling priority value is 255.
                - process_E shall implement graceful termination by catching the SIGTERM signal.
                - IMPORTANT:
                    - Since the maximum value of priority on Linux is 99, for Linux the process will not spawn and start.

            - process_F business logic
                - after process_F is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_F deploys the file "process_F_running.txt" after reporting kRunning.
                - process_F shall implement graceful termination by catching the SIGTERM signal.
                - IMPORTANT:
                    - By design, scheduling priority does not allow negative values, so the process will not spawn and start.

            - process_G business logic
                - after process_G is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_G deploys the file "process_G_running.txt" after reporting kRunning.
                - Check the setting value of the scheduling priority.
                    - the scheduling priority value is 0.
                - process_G shall implement graceful termination by catching the SIGTERM signal.
                - IMPORTANT:
                    - For QNX, Other is treated as RoundRobin. 0 in RoundRobin is an out of range value and the process is not spawned and started.

            - process_H business logic
                - after process_H is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                    - process_H deploys the file "process_H_running.txt" after reporting kRunning.
                - Check the setting value of the scheduling priority.
                    - the scheduling priority value is 99.
                - process_H shall implement graceful termination by catching the SIGTERM signal.
                - IMPORTANT:
                    - Other does not allow 0 values, so for Linux the process will not spawn and start.
                    - For QNX, Other is RoundRobin, so 99 is the allowable range, so it normally behave.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process.
                    - NOTE:The state transition to /FunctionGroups/DefaultFG/On fails because several process priority setting outside the allowable range.
                        - process_A is not spawned and started because its priority is set value 0.
                        - process_B starts normally.
                        - process_C is priority set value 255, which the Linux has a maximum priority of 99, so it will not spawn and launch on Linux, but QNX has a maximum priority of 255, so it will spawn and launch successfully.
                        - process_D starts normally.
                        - process_E is priority set value 255, which the Linux has a maximum priority of 99, so it will not spawn and launch on Linux, but QNX has a maximum priority of 255, so it will spawn and launch successfully.
                        - process_F is not spawned and started because its priority is set to negative values.
                        - process_G is configured with a priority value of 0, but QNX treats SCHED_OTHER as SCHED_RR and value 0 is not allowed, so it is only spawned and started on Linux.
                        - process_H is fails to spawn and start on Linux because the priority value is set to 99, but QNX treats SCHED_OTHER as SCHED_RR so it spawned and started successfully on QNX.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon spawns and starts process_[A-H] with a state transition request from stm_daemon_mock to /FunctionGroups/DefaultFG/On.
        | However, the Execution Management detects process spawn failure and FG state transition will also fail because the priority value of some several processes is out of the allowable value.
        | The Execution Management daemon checks that the scheduling policy and priority read from the StartupConfig are reasonable on each platform.
        | For Linux:
        |     - FIFO/RoundRobin priority valid values are 1 to 99
        |     - Other priority only allows priority value 0
        | For QNX:
        |     - FIFO/RoundRobin priority valid values are 1 to 255
        |     - Other priority is treated as RoundRobin.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_[A-H] are started.

            **Expected Result:**

                * Verify that the DefaultFG is now in an "Undefined Function Group State" in EXM log.
                * Verify that the process_A_running.txt does not exist on Linux and QNX.
                * Verify that the process_A dose not spawn in EXM log.
                * Verify that the process_B_running.txt exists on Linux and QNX.
                * Verify that the QNX has process_C_running.txt but not exists in Linux.
                * Verify that the process_D_running.txt exists on Linux and QNX
                * Verify that the QNX has process_E_running.txt but not exists in Linux.
                * Verify that the process_F_running.txt does not exist on Linux and QNX.
                * Verify that the process_F dose not spawn in EXM log.
                * Verify that the Linux has process_G_running.txt but not exists in QNX.
                * Verify that the QNX has process_H_running.txt but not exists in Linux.

        4. Testing SWS_EM_01015: verify the values of scheduling priority when process_B is start.

            **Expected Result:**

                * process_B verifies its own scheduling priority is 99.

        5. Testing SWS_EM_01015: verify the values of scheduling priority when process_C is start.

            **Expected Result:**

                * process_C verifies its own scheduling priority is 255.
                * IMPORTANT: Process_C is not spawned and started on Linux, so only check on QNX.

        6. Testing SWS_EM_01015: verify the values of scheduling priority when process_D is start.

            **Expected Result:**

                * process_D verifies its own scheduling priority is 99.

        7. Testing SWS_EM_01015: verify the values of scheduling priority when process_E is start.

            **Expected Result:**

                * process_E verifies its own scheduling priority is 255.
                * IMPORTANT: Process_E is not spawned and started on Linux, so only check on QNX.

        8. Testing SWS_EM_01015, SWS_EM_EXT_216702: verify the values of scheduling priority when process_G is start.

            **Expected Result:**

                * process_G verifies its own scheduling priority is 0.
                * IMPORTANT: Process_G is not spawned and started on QNX, so only check on Linux.

        9. Testing SWS_EM_01015: verify the values of scheduling priority when process_H is start.

            **Expected Result:**

                * process_H verifies its own scheduling priority is 99.
                * IMPORTANT: Process_H is not spawned and started on Linux, so only check on QNX.

        10. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        11. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 070081_ExM_scheduling_priority_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070081_ExM_scheduling_priority_QT_report.xml
    :id: BT_070081_ExM_scheduling_priority_QT
    :auto_suites:
    :auto_cases: