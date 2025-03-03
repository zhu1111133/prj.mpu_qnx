090040_ExM_thread_client_QT
===========================

.. test_spec:: 090040_ExM_thread_client_QT
   :id: TS_BT_thread_client_QT
   :status: accepted
   :tests: SWS_EM_EXT_181279, SWS_EM_EXT_216683, SWS_EM_EXT_216685, SWS_EM_EXT_216686, SWS_EM_EXT_216687, SWS_EM_EXT_216688, SWS_EM_EXT_216889, SWS_EM_EXT_216690, SWS_EM_EXT_216691, SWS_EM_EXT_216692, SWS_EM_EXT_216695,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

    This test checks the operation of the ThreadClient functionality provided by the Execution Manager.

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
                - process_A
                    - Not set scheduling configuration. This configuration shall test [SWS_EM_EXT_216690, SWS_EM_EXT_216691, SWS_EM_EXT_216692, SWS_EM_EXT_216695, SWS_EM_EXT_216889]
                    - Environment variables
                        - Key: EXM_PROC_THREAD_ATTRIBUTE_AllAttrSet
                            - value: {"namePrefix":"SetThreadNameA","runmask":2,"priority":1,"stacksize":524288,"policy":"SCHED_FIFO"}
                            - Note: For specifying attributes when creating thread_A and thread_B.
                        - Key: non existent with KEY
                            - Note: thread_C, thread_E and thread_F are created with non existent attributes.
                        - Key: EXM_PROC_THREAD_ATTRIBUTE_ThreadNameAttrSet
                            - value: {"namePrefix":"SetThreadNameD"}
                            - Note: For specifying attributes when creating thread_D.
                        - Key: EXM_PROC_THREAD_ATTRIBUTE_SchedulingRRAttrSet
                            - value: {"priority":1,"policy":"SCHED_RR"}
                            - Note: For specifying attributes when creating thread_G.
                        - Key: EXM_PROC_THREAD_ATTRIBUTE_SchedulingFIFOAttrSet
                            - value: {"priority":1,"policy":"SCHED_FIFO"}
                            - Note: For specifying attributes when creating thread_H.
                        - Key: EXM_PROC_THREAD_ATTRIBUTE_SchedulingPolOnlyAttrSet
                            - value: {"policy":"SCHED_OTHER"}
                            - Note: For specifying attributes when creating thread_I.
                        - Key: EXM_PROC_THREAD_ATTRIBUTE_SchedulingPrioOnlyAttrSet
                            - value: {"priority":1}
                            - Note: For specifying attributes when creating thread_J.
                        - Key: EXM_PROC_THREAD_ATTRIBUTE_CpuAffinityAttrSet
                            - value: {"runmask":2}
                            - Note: For specifying attributes when creating thread_K.
                        - Key: EXM_PROC_THREAD_ATTRIBUTE_StackSizeAttrSet
                            - value: {"stacksize":1048576}
                            - Note: For specifying attributes when creating thread_L.

            .. uml:: diagrams/deployment/deployment.puml

            .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - process_A business logic
                - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - process_A creates thread_A and checks the followings via the ThreadClient API.
                    - Main thread checks that thread_A was created correctly. 
                    - Main thread gets the attributes of thread_A and checks they match the values defined in ARXML.
                    - Main thread waits for thread_A to finish.
                    - thread_A gets its own attributes and checks they match the values defined in ARXML via the pthread library.
                    - Main thread checks that thread_A is properly deleted after thread_A finishes.
                - process_A create thread_B within the scope and checks the followings via the ThreadClient API.
                    - Main thread checks that thread_B is created correctly within the scope.
                    - Main thread checks that thread_B has been deleted after its own thread_B object goes out of scope.
                - process_A creates thread_C and checks the following via the ThreadClient API.
                    - Main thread checks that thread_C was created correctly.
                    - Main thread gets the attributes of thread_C and checks they match the platform specific values.
                    - Main thread waits for thread_C to finish.
                    - thread_C gets its own attributes and checks they match the values platform specific.
                        - Note: thread_C has ARXML Environment variables not set, so the set platform specific attributes.
                            - For Linux
                                - Thread name is threadNameSuffix
                                - Thread scheduling priority is SCHED_OTHER.
                                - Thread scheduling policy is 0.
                                - CPU affinity is 15.
                                - Stack size is 8Mbyte.
                            - For QNX
                                - Thread name is threadNameSuffix.
                                - Thread scheduling priority is SCHED_RR.
                                - Thread scheduling policy is 10.
                                - CPU affinity is 15.
                                - Stack size is 256Kbyte.
                - process_A creates thread_[D-J] and checks the followings via the ThreadClient API.
                    - Main thread checks that thread was created correctly. 
                    - Main thread waits for thread_[D-J] to finish.
                    - Main thread checks the attributes of thread_[D-J] match the values defined in ARXML.
                        - Note: thread_[D-J] checks if own attributes match the values defined in ARXML via the pthread library.
                        - thread_D gets the attributes and checks Thread name is namePrefix only set with the specified value.
                        - thread_E gets the attributes and checks Thread name is nameSuffix only set with the specified value.
                        - thread_F gets the attributes and checks Thread name is set with the specified value.
                            - Note: thread_F has namePrefix and nameSuffix not specified values.
                        - thread_G gets the attributes and checks scheduling is set with the specified value.
                            - Note: thread_E has a scheduling policy of SCHED_RR and a scheduling priority of 10.
                        - thread_H gets the attributes and checks scheduling is set with the specified value.
                            - Note: thread_F has a scheduling policy of SCHED_FIFO and a scheduling priority of 10.
                        - thread_I gets the attributes and checks scheduling is set with the default value.
                            - Note: thread_G has only specified value is scheduling policy.
                        - thread_J gets the attributes and checks scheduling is set with the default value.
                            - Note: thread_H has only specified value is scheduling priority.
                        - thread_K gets the attributes and checks CPU affinity is set with the specified value.
                        - thread_L gets the attributes and checks Stack size is set with the specified value.
                    - thread_[D-K] checks the others attributes have platform specific values.

            - stm_daemon_mock business logic
                - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - after stm_daemon_mock reports kRunning, requests the state transition to /FunctionGroups/DefaultFG/On via StateClient API to start process_A.
                - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/DefaultFG/Off via the StateClient API.
                - the stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Shutdown via StateClient API after all tests are completed.
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

    **Test Case Design**

        | The Execution Management daemon spawns and starts process_A with a state transition request to /FunctionGroups/DefaultFG/On.
        | process_A creates some threads using the ThreadClient API provided by the Execution manager.
        | Check the creation of some threads and the following test requirements.
            - The ThreadClient API shall support the creation , delete of threads.
            - The ThreadClient API shall support the set thread attributes, set platform specific values when attributes are not specified, and get attributes.
            - When thread is scoped, The ThreadClient shall support the deleted when it goes out of scope.

    **Test Steps**

        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * The Execution Management daemon receives the kRunning from stm_daemon_mock.
                * IMPORTANT: Testing that /FunctionGroups/MachineFG/Startup is successfully reached is not mandatory, since is out of scope for this QT.

        3. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/On via the StateClient API, and therefore the process_A is started.

            **Expected Result:**

                * Verify that the current state is /FunctionGroups/DefaultFG/On in EXM log.

        4. Testing SWS_EM_EXT_181279, SWS_EM_EXT_216683, SWS_EM_EXT_216685, SWS_EM_EXT_216688, SWS_EM_EXT_216889: process_A creates thread_A and starts it.

            **Expected Result:**

                * Verify that the thread_A creation completed successfully with the ThreadClient API.
                * Verify that the thread_A set the attributes with all specified in ARXML via the ThreadClient API.
                * Verify that the ThreadClient API waits for the end of thread_A and thread_A is destroyed after end.

        5. Testing SWS_EM_EXT_181279, SWS_EM_EXT_216683, SWS_EM_EXT_216685, SWS_EM_EXT_216686, SWS_EM_EXT_216688, SWS_EM_EXT_216889: thread_A checks its own attributes via the pthread library.

            **Expected Result:**

                * Verify that the thread_A set the attributes with all specified in ARXML via the pthread library.

        6. Testing SWS_EM_EXT_216687: process_A creates and starts thread_B within a particular scope.

            **Expected Result:**

                * Verify that the thread_B creation completed successfully with the ThreadClient API.
                * Verify that the ThreadClient API waits for thread_B end and thread_B is deleted after go out of scope.

        7. Testing SWS_EM_EXT_216691, SWS_EM_EXT_216692: process_A creates thread_C and starts it.

            **Expected Result:**

                * Verify that the thread_C creation completed successfully with the ThreadClient API.
                * Verify that the thread_C set the attributes the platform specific value with the ThreadClient API.

        8. Testing SWS_EM_EXT_216691, SWS_EM_EXT_216692: thread_C checks its own attributes via the pthread library.

            **Expected Result:**

                * Verify that the own set the attributes specified in the platform specific value.

        9. Testing SWS_EM_EXT_216683, SWS_EM_EXT_216695: process_A creates thread_D and starts it.

            **Expected Result:**

                * Verify that the thread_D set the attributes with Thread name specified in ARXML via the ThreadClient API.
                * IMPORTANT: If only namePrefix is set, nameSuffix is defined as "thread".
                * Other attributes perform the same check as thread_C.

        10. Testing SWS_EM_EXT_216683, SWS_EM_EXT_216695: thread_D checks its own attributes via the pthread library.

            **Expected Result:**

                * Verify that the own set the attributes with Thread name specified in ARXML via the pthread library.
                * IMPORTANT: If only namePrefix is set, nameSuffix is defined as "thread".
                * Other attributes perform the same check as thread_C.

        11. Testing SWS_EM_EXT_216687: process_A creates thread_E and starts it.

            **Expected Result:**

                * Verify that the thread_E has only set the nameSuffix specified when the thread was created via the ThreadClient API.
                * Other attributes perform the same check as thread_C.

        12. Testing SWS_EM_EXT_216686: thread_E checks its own attributes via the pthread library.

            **Expected Result:**

                * Verify that the own set the attributes with nameSuffix specified when the thread was created via the pthread library.
                * Other attributes perform the same check as thread_C.

        13. Testing SWS_EM_EXT_216691, SWS_EM_EXT_216695: process_A creates thread_F and starts it.

            **Expected Result:**

                * Verify that the thread_F set the attributes with Thread name specified in ARXML via the ThreadClient API.
                * IMPORTANT: If namePrefix and nameSuffix are not set, Thread name is defined as "thread".
                * Other attributes perform the same check as thread_C.

        14. Testing SWS_EM_EXT_216691, SWS_EM_EXT_216695: thread_F checks its own attributes via the pthread library.

            **Expected Result:**

                * Verify that the own set the attributes with Thread name specified in ARXML via the pthread library.
                * IMPORTANT: If namePrefix and nameSuffix are not set, Thread name is defined as "thread".
                * Other attributes perform the same check as thread_C.

        15. Testing SWS_EM_EXT_216692: process_A creates thread_G and starts it.

            **Expected Result:**

                * Verify that the thread_G set the attributes with scheduling specified in ARXML via the ThreadClient API.
                * Other attributes perform the same check as thread_C.

        16. Testing SWS_EM_EXT_216692: thread_G checks its own attributes via the pthread library.

            **Expected Result:**

                * Verify that the own set the attributes with scheduling specified in ARXML via the pthread library.
                * Other attributes perform the same check as thread_C.

        17. Testing SWS_EM_EXT_216692: process_A creates thread_H and starts it.

            **Expected Result:**

                * Verify that the thread_H set the attributes with scheduling specified in ARXML via the ThreadClient API.
                * Other attributes perform the same check as thread_C.

        18. Testing SWS_EM_EXT_216692: thread_H checks its own attributes via the pthread library.

            **Expected Result:**

                * Verify that the own set the attributes with scheduling specified in ARXML via the pthread library.
                * Other attributes perform the same check as thread_C.

        19. Testing SWS_EM_EXT_216692: process_A creates thread_I and starts it.

            **Expected Result:**

                * Verify that the thread_I set the attributes with scheduling specified in ARXML via the ThreadClient API.
                * IMPORTANT: Since thread_I only has a scheduling policy set, the scheduling setting will be the default value.
                * Other attributes perform the same check as thread_C.

        20. Testing SWS_EM_EXT_216692: thread_I checks its own attributes via the pthread library.

            **Expected Result:**

                * Verify that the own set the attributes with scheduling specified in ARXML via the pthread library.
                * IMPORTANT: Since thread_I only has a scheduling policy set, the scheduling setting will be the default value.
                * Other attributes perform the same check as thread_C.

        21. Testing SWS_EM_EXT_216692: process_A creates thread_J and starts it.

            **Expected Result:**

                * Verify that the thread_J set the attributes with scheduling specified in ARXML via the ThreadClient API.
                * IMPORTANT: Since thread_J only has a scheduling priority set, the scheduling setting will be the default value.
                * Other attributes perform the same check as thread_C.

        22. Testing SWS_EM_EXT_216692: thread_J checks its own attributes via the pthread library.

            **Expected Result:**

                * Verify that the own set the attributes with scheduling specified in ARXML via the pthread library.
                * IMPORTANT: Since thread_J only has a scheduling priority set, the scheduling setting will be the default value.
                * Other attributes perform the same check as thread_C.

        23. Testing SWS_EM_EXT_216683: process_A creates thread_K and starts it.

            **Expected Result:**

                * Verify that the thread_K set the attributes with CPU affinity specified in ARXML via the ThreadClient API.
                * Other attributes perform the same check as thread_C.

        24. Testing SWS_EM_EXT_216683: thread_K checks its own attributes via the pthread library.

            **Expected Result:**

                * Verify that the own set the attributes with CPU affinity specified in ARXML via the pthread library.
                * Other attributes perform the same check as thread_C.

        25. Testing SWS_EM_EXT_216683: process_A creates thread_L and starts it.

            **Expected Result:**

                * Verify that the thread_L set the attributes with Stack size specified in ARXML via the ThreadClient API.
                * Other attributes perform the same check as thread_C.

        26. Testing SWS_EM_EXT_216683: thread_L checks its own attributes via the pthread library.

            **Expected Result:**

                * Verify that the own set the attributes with Stack size specified in ARXML via the pthread library.
                * Other attributes perform the same check as thread_C.

        27. stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.

            **Expected Result:**

                * Transition to /FunctionGroups/DefaultFG/Off.
                * IMPORTANT: these results are not to be tested as part of this QT.

        28. stm_daemon_mock must request the state transition to /FunctionGroups/MachineFG/Shutdown via the StateClient API.

            **Expected Result:**

                * stm_daemon_mock itself it's terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - cleaning all deployed files.
        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090040_ExM_thread_client_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090040_ExM_thread_client_QT_report.xml
    :id: BT_090040_ExM_thread_client_QT
    :auto_suites:
    :auto_cases:
