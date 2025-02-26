090014_ExM_stm_no_comm_QT
=====================

.. test_spec:: 090014_ExM_stm_no_comm_QT
   :id: TS_BT_ExM_stm_no_comm_QT
   :status: accepted
   :tests: SWS_EM_EXT_100112,
            PUB_ARA_EXM_PROCESSSTATECLIENT, SC_EXM_UTILS, SC_EXM_PRD_BASE, SC_EXM_PRD_LINUX, SC_EXM_PRD_QNX, SC_EXM_PSN, SC_EXM_PSC
   :tags: test_req_based

    This test verifies whether:

        - The Execution Management creates a shared memory where, in case of reaching an unrecoverable state by losing connection to State Management, it writes the error code, which in this case is kNoStateManagement.
        - PHM is able to open the shared memory created by EXM and retrieve the afore sent error code.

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

                - stm_daemon_mock:
                    - FUNCTION-CLUSTER-AFFILIATION set to STATE_MANAGEMENT

                .. uml:: diagrams/deployment/deployment.puml
                .. uml:: diagrams/state/state_machines.puml

        **Business logic for applications**

            - stm_daemon_mock business logic
                - after successful startup, it has to report "kRunning" to the Execution Management via the ExecutionClient API.
                - stm_daemon_mock then changes the rights to write to the shared memory effectively cutting connection with ExM.
                - IMPORTANT:
                    - this will mean that Execution Management never transitions to /FunctionGroups/MachineFG/Shutdown. The python script supervising
                        this will kill Execution Management and finish the QT successfully.


            - PHMMock business logic
                - after successful startup, it has to report "kRunning" to the Execution Management via the ExecutionClient API
                - PHMMock initializes and opens the shared memory
                - PHMMock uses the shared memory to check if ExM is in an unrecoverable state and to retrieve the error code sent by the ExM upon reaching the unrecoverable state
                - PHMMock shall implement graceful termination by catching the SIGTERM signal


    **Test Case Design**

        The Execution Management daemon shall spawn and start the PHMMock.
        PHMMock should mimick the way of how PHM uses the shared memory for reading information written by Execution Management and retrieving the error code that caused the unrecoverable state to occur.
        This test's purpose is to test the correct reporting of the kNoStateManagement error by having State Management cut the connection to Execution Manager.

    **Test Steps**


        1. Testing SWS_EM_EXT_100112: Execution Management daemon is started, it parses the configuration, creates the shared memory and the state transition to the state /FunctionGroups/MachineFG/Startup is started.

            **Expected Result:**
                * Execution Management daemon creates the shared memory which will hold the flag for being in an unrecoverable state and the error code which caused the unrecoverable state to occur.


        2. Execution Management starts the transition to /FunctionGroups/MachineFG/Startup.

             **Expected Result:**
                * The Execution Management daemon spawns/starts PHMMock and stm_daemon_mock.


        3. PHMMock and stm_daemon_mock report kRunning to the Execution Management daemon.

                **Expected Result:**

                    * The Execution Management daemon receives the kRunning from PHMMock and stm_daemon_mock.
                    * Ensure that no error values returned from PHMMock and stm_daemon_mock via ExecutionClient API.


        4. stm_daemon_mock cuts ExM access to the shared memory by unlinking and recreating it with different rights

                **Expected Result:**

                    * Execution Manager can no longer send state updates to State Manager
        
        5. stm_daemon_mock requests a state transition to /FunctionGroups/MachineFG/Restart

                **Expected Result:**

                    * Execution Manager fails sending the state change to State Management
                    * Execution Manager reports the kNoStateManagement error code to PHM (by writing it to the shared memory) 
                    * The log 'UnrecoverableStateAccessor::SetUnrecoverableState() - Unrecoverable state successfully sent to the shared memory!' is displayed.

        6. Testing SWS_EM_EXT_100112: PHMMock creates the ProcessStateClient and initializes it with the Init API.

                **Expected Result:**

                    * ProcessStateClient is successfully initialized and no errors are reported.
        
        7. Testing SWS_EM_EXT_100112: PHMMock calls the ProcessStateClient API GetNextChangedPosixProcess.

                **Expected Result:**

                    * The GetNextChangedPosixProcess API returns the 'kNoStateManagement' error code.
        

        8. stm_daemon_mock terminates on its own, it cannot request any more state changes at this point, as the connection with ExM is broken.
                
                **Expected Result:**

                    * ExM is left in unrecoverable state.


    **Post-conditions**

        - Execution Management daemon is still running, albeit in an error state.


.. test-file:: 090014_ExM_stm_no_comm_QT_report.xml
    :file:  _bt/_test_reports/bt_logs/090014_ExM_stm_no_comm_QT_report.xml
    :id: BT_090014_ExM_stm_no_comm_QT
    :auto_suites:
    :auto_cases: