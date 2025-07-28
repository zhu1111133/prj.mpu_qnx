070050_ExM_limits_control_QT
===============================

.. test_spec:: 070050_ExM_limits_control_QT
    :id: TS_BT_Limits_Control_QT
    :status: draft
    :tests: SWS_EM_02102, SWS_EM_02103,
   :tags: test_req_based

    This test shall check if the Execution Management use ResourceGroup.MemUsage and ResourceGroup.CpuUsage to configure correctly the maximum amount of memory available and the maximum amount of CPU time available to a process that is referencing the Resource Group. In case that a process is not referencing any Resource Group or the Resource Group that is referenced by the process does not have the MemUsage or CpuUsage defined it should have the limit set to the implicit value.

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
            .. toctree::
                :maxdepth: 1

                ../../common_models/generic_platform/generic_platform_case.rst
                ../../ExMConfigs/default_config/docs/default_ExMConfig.rst

        **Additional Configuration**
            - additional Processes:
                - process_B
                - process_C
                - process_D
                - process_E
                - process_F
                - process_G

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

            - Machine:
                - OS Module Instantiation
                    - Short Name ONI
                    - Resource Group
                        - Short Name RG1
                        - MemUsage 500000
                        - CpuUsage 500000
                    - Resource Group
                        - Short Name RG2
                        - MemUsage 1000000
                        - CpuUsage 1000000
                    - Resource Group
                        - Short Name RG3
                        - (Note: here the MemUsage and CpuUsage fields are not set in order to test the
                            behaviour of EXM when the fields are not defined)
                    - Resource Group
                        - Short Name RG4
                        - (Note: here the MemUsage and CpuUsage fields are not set in order to test the
                            behaviour of EXM when the fields are not defined)

            - process_A:
                - State Dependent Startup Configuration
                    - Resource Group reference to RG1

            - process_B:
                - State Dependent Startup Configuration
                    - Resource Group reference to RG2

            - process_C:
                - State Dependent Startup Configuration
                    - Resource Group reference to RG3

            - process_E:
                - State Dependent Startup Configuration
                    - Resource Group reference to RG2

            - process_F:
                - State Dependent Startup Configuration
                    - Resource Group reference to RG4

            - process_G:
                - State Dependent Startup Configuration
                    - Resource Group reference to RG4

            - SoftwareClusters:
                - Module Instantiation reference to OS Module Instantiation ONI
                - Contained process
                    - add reference to process_B
                    - add reference to process_C
                    - add reference to process_D
                    - add reference to process_E
                    - add reference to process_F
                    - add reference to process_G

        .. uml:: diagrams/deployment/generic_platform.puml

        .. uml:: diagrams/state/generic_platform.puml

    **Business logic for applications**

        - stm_daemon_mock business logic
            - after stm_daemon_mock is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
            - after stm_daemon_mock has reported the kRunning he change the state to /FunctionGroups/DefaultFG/On in order to start process_A, process_B, process_C, process_D, process_E, process_F, process_G.
            - after the processes are started and the tests are performed stm_daemon_mock change the state to /FunctionGroups/DefaultFG/Off in order to stop process_A, process_B, process_C, process_D, process_E, process_F, process_G.
            - the stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/MachineFG via the StateClient API.
                - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.
            - IMPORTANT:
                    - this is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.

        - process_A business logic
            - after process_A is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the return value from the ExecutionClient API shall not contain any error.
            - after 2 seconds, process_A shall verify the memory and cpu limits of the process.
            - process_A shall implement graceful termination by catching the SIGTERM signal.

        - process_B business logic
            - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the return value from the ExecutionClient API shall not contain any error.
            - after 2 seconds, process_B shall verify the memory and cpu limits of the process.
            - process_B shall implement graceful termination by catching the SIGTERM signal.

        - process_C business logic
            - after process_C is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the return value from the ExecutionClient API shall not contain any error.
            - after 2 seconds, process_C shall verify the memory and cpu limits of the process.
            - process_C shall implement graceful termination by catching the SIGTERM signal

        - process_D business logic
            - after process_D is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the return value from the ExecutionClient API shall not contain any error.
            - after 2 seconds, process_D shall verify the memory and cpu limits of the process.
            - process_D shall implement graceful termination by catching the SIGTERM signal

        - process_E business logic
            - after process_E is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the return value from the ExecutionClient API shall not contain any error.
            - after 2 seconds, process_E shall verify the memory and cpu limits of the process.
            - process_E shall implement graceful termination by catching the SIGTERM signal

        - process_F business logic
            - after process_F is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the return value from the ExecutionClient API shall not contain any error.
            - after 2 seconds, process_F shall verify the memory and cpu limits of the process.
            - process_F shall implement graceful termination by catching the SIGTERM signal

        - process_G business logic
            - after process_G is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
                - the return value from the ExecutionClient API shall not contain any error.
            - after 2 seconds, process_G shall verify the memory and cpu limits of the process.
            - process_G shall implement graceful termination by catching the SIGTERM signal

    **Test Case Design**

        The EXM shall properly parse RG1.MemUsage/RG1.CpuUsage, RG2.MemUsage/RG2.CpuUsage, RG3.MemUsage/RG3.CpuUsage, RG4.MemUsage/RG4.CpuUsage and pass the expected values to the processes that are referencing these Resource Groups.
        In case that a process is not referencing any Resource Group it should have the MemUsage and CpuUsage fields set to the implicit value.
        In case that a process is referencing a Resource Group with  the MemUsage or CpuUsage not defined it should have the limit set to the implicit value
        This test shall verify as well, that EXM can handle different Resource Groups passing the expected values to those processes referencing them.


    **Test Steps**


        1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**

                * The Execution Management daemon spawns/starts stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

        2. stm_daemon_mock should change the state to /FunctionGroups/DefaultFG/On.

            **Expected Result:**

                *  process_A, process_B, process_C, process_D, process_E, process_F, process_G should start

        3. process_A reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * Explicit test of return value from ExecutionClient API or verify existence of the file process_A_running_1.txt

        4. Testing SWS_EM_02102: The process_A should verify the memory limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about memory limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should 500000
                * NOTE: the value of rlim_max field should be 500000 because RG1 is only referenced by process_A

        5. Testing SWS_EM_02103: The process_A should verify the cpu limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about cpu limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should 500000
                * NOTE: the value of rlim_max field should be 500000 because RG1 is only referenced by process_A

        6. process_B reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * Explicit test of return value from ExecutionClient API or verify existence of the file process_B_running_1.txt

        7. Testing SWS_EM_02102: The process_B should verify the memory limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about memory limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should 500000
                * NOTE: the value of rlim_max field should be 500000 because RG2 is referenced by two processes(process_B and process_E)

        8. Testing SWS_EM_02103: The process_B should verify the cpu limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about cpu limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should 500000
                * NOTE: the value of rlim_max field should be 500000 because RG2 is referenced by two processes(process_B and process_E)

        9. process_C reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * Explicit test of return value from ExecutionClient API or verify existence of the file process_C_running_1.txt

        10. Testing SWS_EM_02102: The process_C should verify the memory limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about memory limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should the implicit one(unlimited)
                * NOTE: the value of rlim_max field should be the implicit one(unlimited) because RG3 doesn't have MemUsage and CpuUsage defined

        11. Testing SWS_EM_02103: The process_C should verify the cpu limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about cpu limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should the implicit one(unlimited)
                * NOTE: the value of rlim_max field should be the implicit one(unlimited) because RG3 doesn't have MemUsage and CpuUsage defined

        12. process_D reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * Explicit test of return value from ExecutionClient API or verify existence of the file process_D_running_1.txt

        13. Testing SWS_EM_02102: The process_D should verify the memory limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about memory limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should the implicit one(unlimited)
                * NOTE: the value of rlim_max field should be the implicit one(unlimited) because process_D doesn't reference any Resource Group

        14. Testing SWS_EM_02103: The process_D should verify the cpu limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about cpu limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should the implicit one(unlimited)
                * NOTE: the value of rlim_max field should be the implicit one(unlimited) because process_D doesn't reference any Resource Group

        15. process_E reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * Explicit test of return value from ExecutionClient API or verify existence of the file process_E_running_1.txt

        16. Testing SWS_EM_02102: The process_E should verify the memory limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about memory limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should 500000
                * NOTE: the value of rlim_max field should be 500000 because RG2 is referenced by two processes(process_B and process_E)

        17. Testing SWS_EM_02103: The process_E should verify the cpu limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about cpu limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should 500000
                * NOTE: the value of rlim_max field should be 500000 because RG2 is referenced by two processes(process_B and process_E)

        18. process_F reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * Explicit test of return value from ExecutionClient API or verify existence of the file process_F_running_1.txt

        19. Testing SWS_EM_02102: The process_F should verify the memory limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about memory limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should the implicit one(unlimited)
                * NOTE: the value of rlim_max field should be the implicit one(unlimited) because RG4 doesn't have MemUsage and CpuUsage defined and because we can't divide the implicit value(unlimited) the processes that are referencing RG4 should have the limits set to the implicit value.

        20. Testing SWS_EM_02103: The process_F should verify the cpu limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about cpu limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should the implicit one(unlimited)
                * NOTE: the value of rlim_max field should be the implicit one(unlimited) because RG4 doesn't have MemUsage and CpuUsage defined and because we can't divide the implicit value(unlimited) the processes that are referencing RG4 should have the limits set to the implicit value.

        21. process_G reports kRunning to the Execution Management daemon.

            **Expected Result:**

                * Explicit test of return value from ExecutionClient API or verify existence of the file process_G_running_1.txt

        22. Testing SWS_EM_02102: The process_G should verify the memory limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about memory limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should the implicit one(unlimited)
                * NOTE: the value of rlim_max field should be the implicit one(unlimited) because RG4 doesn't have MemUsage and CpuUsage defined and because we can't divide the implicit value(unlimited) the processes that are referencing RG4 should have the limits set to the implicit value.

        23. Testing SWS_EM_02103: The process_G should verify the cpu limit.

            **Expected Result:**
                * a rlimit struct is created and filled with information about cpu limits given by getrlimit() function
                * the rlim_max field of the rlimit strict is verified and the value of the field should the implicit one(unlimited)
                * NOTE: the value of rlim_max field should be the implicit one(unlimited) because RG4 doesn't have MemUsage and CpuUsage defined and because we can't divide the implicit value(unlimited) the processes that are referencing RG4 should have the limits set to the implicit value.

        24. stm_daemon_mock must request the /FunctionGroups/DefaultFG/Off via the StateClient API

            **Expected Result:**
                * stm_daemon_mock requests /FunctionGroups/DefaultFG/Off state which will stop process_A, process_B, process_C, process_D, process_E, process_F, process_G
                * IMPORTANT: these results are not to be tested as part of this QT.

        25. stm_daemon_mock must request the /FunctionGroups/MachineFG via the StateClient API

            **Expected Result:**
                * stm_daemon_mock requests /FunctionGroups/MachineFG state which will stop the stm_daemon_mock.
                * IMPORTANT: these results are not to be tested as part of this QT.

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.

.. test-file:: 070050_ExM_limits_control_QT_report.xml
    :file: _bt/_test_reports/bt_logs/070050_ExM_limits_control_QT_report.xml
    :id: BT_070050_limits_control_QT
    :auto_suites:
    :auto_cases: