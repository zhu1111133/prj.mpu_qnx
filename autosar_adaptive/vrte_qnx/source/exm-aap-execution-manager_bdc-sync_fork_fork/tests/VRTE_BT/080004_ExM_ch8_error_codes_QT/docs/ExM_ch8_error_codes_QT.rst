080004_ExM_ch8_error_codes_QT
=============================

.. test_spec:: 080004_ExM_ch8_error_codes_QT
   :id: TS_BT_ExM_ch8_error_codes_QT
   :status: accepted
   :tests: SWS_EM_02003, SWS_EM_02323, SWS_EM_02326, SWS_EM_02278,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC, PUB_ARA_EXM_EXECUTIONCLIENT, PUB_ARA_EXM_STATECLIENT
   :tags: test_req_based

   This test shall verify the error codes  in following conditions: Reporting the internal state to EXM, creating the function group & function group state and state transition in the function group.
   The kGeneralError is used to report errors which do not have a specific error code (ex. sending the wrong meta model identifier reports kMetaModelError).
   The kMetaModelError is used to report that the wrong meta model identifier has been sent.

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
               - aditional Processes
                  - process_B
                  - process_D

               - additional mappings:
                  - process_B
                     - /FunctionGroups/DefaultFG/Verify
                  - process_D
                     - /FunctionGroups/MachineFG/Startup

             - process_B
                 - reporting process
                 - non-self terminating process
                 - enter and exit timeout : 10000 ms
                 - RoundRobin, prio 1

             - process_D
                 - reporting process
                 - non-self terminating process
                 - enter and exit timeout : 10000 ms
                 - RoundRobin, prio 1


      **Business logic for applications**

         - process_A business logic
             - after process_A is started, it should wait 2 seconds and then has to report to the Execution Management the kRunning via the ExecutionClient API.
             - process_A shall implement graceful termination by catching the SIGTERM signal.

         - process_B business logic
             - after process_B is started it has to report to the Execution Management the kRunning via the ExecutionClient API.
             - process_B shall implement graceful termination by catching the SIGTERM signal.

         - process_D business logic
            - Once the process_D is started, it has to report the kRunning to the Execution manager via Execution Client API.
            - Then process_D shall report the kRunning again to the Execution Management.
               - Expected the error value (kInvalidTransition - SWS_EM_02003) via Execution Client API.
               - Before verifying the SWS_EM_02003 errors, we can use this process to verify the SWS_EM_02323 errors.
            - process_D shall implement graceful termination by catching the SIGTERM signal

         - stm_daemon_mock business logic
            - Once the stm_daemon_mock is started, it has to report the kRunning to the Execution manager via Execution Client API.
             - After receiving the state transition to /FunctionGroups/MachineFG/Startup, stm_daemon_mock will request twice a state transition to /FunctionGroups/MachineFG/Startup via the StateClient API.
               - check that the result of the second call to SetState is kAlreadyInState.
               - This shall test SWS_EM_02278.        
            - After started and sending the kRunning to the Execution Management  stm_daemon_mock will request twice a state transition to /FunctionGroups/DefaultFG/Off via the StateClient API.
               - check that the result of the second call to SetState is kAlreadyInState.
               - This shall test SWS_EM_02278.
            - After receiving the error of the state transition to /FunctionGroups/DefaultFG/Off, stm_daemon_mock will request twice a state transition to /FunctionGroups/DefaultFG/On via the StateClient API.
               - check that the result of the second call to SetState is kInTransitionToSameState.
               - This shall test SWS_EM_02278.
            - After receiving the error of the state transition to /FunctionGroups/DefaultFG/On, stm_daemon_mock will request twice a state transition to /FunctionGroups/DefaultFG/Verify via the StateClient API.
               - check that the result of the second call to SetState is kAlreadyInState.
               - This shall test SWS_EM_02278.
            - Further on, stm_daemon_mock will request and wait for the state transition to /FunctionGroups/DefaultFG/Off.            
            - Further on, stm_daemon_mock will add InvalidFG and InvalidState in the process data base. This will only be added on stm_daemon_mock side, thus EXM will not know about this state.
            - Further on, stm_daemon_mock will request the state transition /FunctionGroups/InvalidFG/InvalidState via the StateClient API.
               - check that the result of SetState is kInvalidArguments.
               - This shall test SWS_EM_02278.
            - The stm_daemon_mock shall wait until all other tests are performed and then request /FunctionGroups/MachineFG via the StateClient API.
               - This is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.


   **Test Case Design**

      The Execution Management daemon shall spawn and start the process_A, process_B and process_D.
         - process_A is spawned and started with a state transition to /FunctionGroups/DefaultFG/On.
         - process_B is spawned and started with a state transition to /FunctionGroups/DefaultFG/Verify.
         - process_D is spawned and started with a state transition to /FunctionGroups/MachineFG/Startup.

      All processes are reporting processes. As per the software requirements all implemented errors need to be verified.

      The stm_daemon_mock will check the function group state transition result using the state client API.
      Multiple failed scenarios will be reproduced to trigger error codes (such as kGeneralError, kMetaModelError, kAlreadyInState etc.).

   **Test Steps**

      1. Execution Management daemon is started, parses the given configuration and the /FunctionGroups/MachineFG/Startup is started.

         **Expected Result:**

            * The Execution Management daemon spawns process_D and stm_daemon_mock.
            * IMPORTANT: these results are not to be tested as part of this QT.


      2. Testing SWS_EM_02003: Report the state of process_D with the negative file descriptor to Execution Manager.

         **Expected Result:**

            * Execution Manager should return the ara::exec::ExecErrc::kGeneralError error via ara::exec::ExecutionClient::ReportExecutionState.


      3. Testing SWS_EM_02003: process_D reports the "ExecutionState::kRunning" state via ara::ExecutionClient::ReportExecutionState.

         **Expected Result:**

            * process_D is set to process state Running.

      4. Testing SWS_EM_02323: process_D passes the empty string/invalid character as a parameter using the ara::exec::FunctionGroup::Create function.

         **Expected Result:**

            * The process_D should return the ara::exec::ExecErrc::kGeneralError, if the metaModelIdentifier is empty/invalid.

      5. Testing SWS_EM_02323: process_D passes "/some/random/path/to/UnConfiguredFunctionGroup" (a random path) to the unconfigured function group using the ara::exec::FunctionGroup::Create function.

         **Expected Result:**

            * The process_D should return the ara::exec::ExecErrc::kMetaModelError, if the metaModelIdentifier passed is incorrect.

      6. Testing SWS_EM_02326: process_D passes the empty string/invalid character as a metaModelIdentifier parameter to the ara::exec::FunctionGroupState::Create function.

         **Expected Result:**

            * The process_D should return the ara::exec::ExecErrc::kGeneralError.

      7. Testing SWS_EM_02326: process_D passes "/SomeFGState" (an incorrect or unconfigured function group state) as a parameter to the ara::exec::FunctionGroupState::Create function.

         **Expected Result:**

            * The process_D should return the ara::exec::ExecErrc::kMetaModelError.

      8. Testing SWS_EM_02278: The stm_daemon_mock requests the state transition to /FunctionGroups/MachineFG/Startup, and then after the state transition to Startup has completed, the state transition to /FunctionGroups/MachineFG/Startup is requested again.

         **Expected Result:**

            * The state client API should return the ara::exec::ExecErrc::kAlreadyInState error.      

      9. Testing SWS_EM_02278: The stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off, and then after the state transition to Off has completed, the state transition to /FunctionGroups/DefaultFG/Off is requested again.
         
         **Expected Result:**

            * The state client API should return the ara::exec::ExecErrc::kAlreadyInState error.

      10. Testing SWS_EM_02278: The stm_daemon_mock requests state transition to /FunctionGroups/DefaultFG/On, and then after 1 second requests again to make the same transition that is already in progress.

         **Expected Result:**

            * The state client API should return the ara::exec::ExecErrc::kInTransitionToSameState error.

      11. Testing SWS_EM_02278: The stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Verify, and then after the state transition to Verify has completed, the state transition to /FunctionGroups/DefaultFG/Verify is requested again.

         **Expected Result:**

            * The state client API should return the ara::exec::ExecErrc::kAlreadyInState error.

      12. The stm_daemon_mock requests the state transition to /FunctionGroups/DefaultFG/Off via the StateClient API

         **Expected Result:**

            * process_A and process_B are terminated by the Execution Management daemon.
            * IMPORTANT: these results are not to be tested as part of this QT.

      13.  Testing SWS_EM_02278: The stm_daemon_mock requests the state transition to /FunctionGroups/InvalidFG/InvalidState via the StateClient API

         **Expected Result:**

            * The state client API should return the ara::exec::ExecErrc::kInvalidArguments error.

      14. The stm_daemon_mock must request the /FunctionGroups/MachineFG via the StateClient API

         **Expected Result:**

            * process_D and stm_daemon_mock itself are terminated by the Execution Management daemon.
            * IMPORTANT: these results are not to be tested as part of this QT.


   **Post-conditions**

   - cleaning all deployed files.
   - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 080004_ExM_ch8_error_codes_QT_report.xml
    :file: _bt/_test_reports/bt_logs/080004_ExM_ch8_error_codes_QT_report.xml
    :id: BT_080004_ch8_error_codes_QT
    :auto_suites:
    :auto_cases: