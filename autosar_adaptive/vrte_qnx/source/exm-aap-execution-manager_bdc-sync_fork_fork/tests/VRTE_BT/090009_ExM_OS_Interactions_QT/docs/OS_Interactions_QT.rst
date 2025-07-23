090009_ExM_OS_Interactions_QT
=====================

.. test_spec:: 090009_ExM_OS_Interactions_QT
   :id: TS_BT_ExM_OS_Interactions_QT
   :status: accepted
   :tests: SWS_EM_EXT_100111,
            PUB_ARA_EXM_PROCESSSTATECLIENT, SC_EXM_UTILS, SC_EXM_PRD_BASE, SC_EXM_PRD_LINUX, SC_EXM_PRD_QNX, SC_EXM_PSN, SC_EXM_PSC
   :tags: test_req_based

    This test verifies whether:

        - The Execution Management creates a shared memory where, in case of reaching an unrecoverable state by failing to interact with the operating system, it writes the error code, which in this case is kNoOsInteraction.
        - PHM is able to open the shared memory created by EXM and retrieve the afore sent error code.
        
    NOTE: The failing interactions between the ExM and the operating system include 
            - Execution Management is unable to spawn process that role is "SM",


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
                - PHMMock
                    - process_A configuration was used from the minimal platform and we just renamed "process_A" to "PHMMock"
                    - FUNCTION-CLUSTER-AFFILIATION set to PLATFORM_HEALTH_MANAGEMENT
                    - self terminating process

                - stm_daemon_mock
                    - dependency : RUNNING PHMMock
                    - executable path is invalid.
                    NOTE: 
                        Executution Management transit to Unrecoverable state since it should fails to startup stm_daemon_mock.

            **Reduced configuration**
                - reduced contained process:
                    - stm_daemon_mock

                - reduced FunctionGroup:
                    - DefaultFG

                .. uml:: diagrams/deployment/deployment.puml
                .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - stm_daemon_mock business logic
                - Since stm_daemon_mock failed to startup, there is no logic.
                - IMPORTANT:
                    - this will asure that Execution Management transitions to /FunctionGroups/MachineFG/Shutdown. The positive result of the transition
                        assures that the Checker will kill Execution Management and finish the QT successfully.


            - PHMMock business logic
                - after successful startup, it has to report "kRunning" to the Execution Management via the ExecutionClient API
                - PHMMock initializes and opens the shared memory
                - PHMMock uses the shared memory to check if ExM is in an unrecoverable state and to retrieve the error code sent by the ExM upon reaching the unrecoverable state
                - PHMMock shall implement graceful termination by catching the SIGTERM signal

    **Test Case Design**

        The Execution Management daemon shall spawn and start the PHMMock.
        PHMMock should mimick the way of how PHM uses the shared memory for reading information written by Execution Management and retrieving the error code that caused the unrecoverable state to occur.
        This test's purpose is to test the correct reporting of the kNoOsInteraction error by setting an inexistent path for stm_daemon_mock.

    **Test Steps**


        1. Testing SWS_EM_EXT_100111: Execution Management daemon is started, it parses the configuration, creates the shared memory and the state transition to the state /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**
                * Execution Management daemon creates the shared memory which will hold the flag for being in an unrecoverable state and the error code which caused the unrecoverable state to occur.


        2. Execution Management starts the transition to /FunctionGroups/MachineFG/Startup.

             **Expected Result:**
                * Since the ARXML-configured path for stm_daemon_mock is (intentionally) wrong, ExM reports the kNoOsInteraction error code to PHM (by writing it into the shared memory).
                * The log 'UnrecoverableStateAccessor::SetUnrecoverableState() - Unrecoverable state successfully sent to the shared memory!' is displayed.


        3. PHMMock report kRunning to the Execution Management daemon.

                **Expected Result:**

                    * The Execution Management daemon receives the kRunning from PHMMock.
                    * Ensure that no error values returned from PHMMock via ExecutionClient API.


        4. Testing SWS_EM_EXT_100111: PHMMock creates the ProcessStateClient and initializes it with the Init API.

                **Expected Result:**

                    * ProcessStateClient is successfully initialized and no errors are reported.
        
        5. Testing SWS_EM_EXT_100111: PHMMock calls the ProcessStateClient API GetNextChangedPosixProcess.

                **Expected Result:**

                    * The GetNextChangedPosixProcess API returns the 'kNoOsInteraction' error code.
   

    **Post-conditions**

        - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 090009_ExM_OS_Interactions_QT_report.xml
    :file:  _bt/_test_reports/bt_logs/090009_ExM_OS_Interactions_QT_report.xml
    :id: BT_090009_OS_Interactions_QT
    :auto_suites:
    :auto_cases: