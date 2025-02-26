080004_ExM_ch8_error_codes_QT
=============================

.. test_spec:: 080004_ExM_ch8_error_codes_QT
   :id: TS_BT_ExM_ch8_error_codes_QT
   :status: accepted
   :tests: SWS_EM_02003, SWS_EM_02323, SWS_EM_02326, SWS_EM_02278,
            SB_EXE_RB-EXMD, SB_LIB_RB-EXEC, SB_LIB_RB-ARASC, SB_LIB_RB-SC

   This test shall verify the error codes  in following conditions: Reporting the internal state to EXM, creating the function group & function group state and state transition in the function group.
   The kGeneralError is used to report errors which do not have a specific error code (ex. sending the wrong meta model identifier reports kMetaModelError).
   The kMetaModelError is used to report that the wrong meta model identifier has been sent.

   **Selected Test Case Elicitation Methods**
      - Requirements-based Test Definition

   **Pre-conditions**

      **Configuration:**

         **Base configuration**
            .. toctree::
                  :maxdepth: 1

                  ../../common_models/generic_platform/generic_platform_case.rst
                  ../../common_models/dummy_ExMConfig.rst

         **Additional configuration**
               - aditional Processes
                  - process_B
                  - process_D

               - additional mappings:
                  - process_B
                     - DefaultFG::Verify
                  - process_D
                     - MachineFG::Startup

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
            - After started and sending the kRunning to the Execution Management it shall request the state transition InvalidFG::InvalidState via the StateClient API.
               - check the result of SetState is kInvalidArguments.
               - This shall test SWS_EM_02278.
            - After get error of state transition DefaultFG::InvalidState, stm_daemon_mock shall request the state transition DefaultFG::On via the StateClient API.
               - check the result of SetState is kInTransitionToSameState.
               - This shall test SWS_EM_02278.
            - After get error of state transition DefaultFG::On, stm_daemon_mock shall request the state transition DefaultFG::Verify via the StateClient API.
               - check the result of SetState is kAlreadyInState.
               - This shall test SWS_EM_02278.
            - The stm_daemon_mock shall wait until all other tests are performed and then request MachineFG::Shutdown via the StateClient API.
               - This is mandatory in order to stop all processes from the generic_platform, including the stm_daemon_mock itself.


   **Test Case Design**

      The Execution Management daemon shall spawn and start the process_A, process_B and process_D.
         - process_A is spawned and started with a state transition to DefaultFG::On.
         - process_B is spawned and started with a state transition to DefaultFG::Verify.
         - process_D is spawned and started with a state transition to MachineFG::Startup.

      All processes are reporting processes. As per the software requirements all implemented errors need to be verified.

      The stm_daemon_mock will check the function group state transition result using the state client API.
      Multiple failed scenarios will be reproduced to trigger error codes (such as kGeneralError, kMetaModelError, kAlreadyInState etc.).

   **Test Steps**

      1. Execution Management daemon is started, parses the given configuration and the MachineFG::Startup is started.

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

      8. Testing SWS_EM_02278: The stm_daemon_mock requests the state transition to InvalidFG::InvalidState via the StateClient API

         **Expected Result**

            * The state client API should return the ara::exec::ExecErrc::kInvalidArguments error.

      9. Testing SWS_EM_02278: The stm_daemon_mock requests state transition to DefaultFG::On, and then after 1 second requests again to make the same transition that is already in progress.

         **Expected Result**

            * The state client API should return the ara::exec::ExecErrc::kInTransitionToSameState error.

      10. Testing SWS_EM_02278: The stm_daemon_mock requests the state transition to DefaultFG::Verify, and then after the state transition to Verify has completed, the state transition to DefaultFG::Verify is requested again.

         **Expected Result**

            * The state client API should return the ara::exec::ExecErrc::kAlreadyInState error.


      11. The stm_daemon_mock requests the state transition to DefaultFG::Off via the StateClient API

         **Expected Result:**
                * process_A and process_B are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.


      12. The stm_daemon_mock must request the MachineFG::Shutdown via the StateClient API

            **Expected Result:**

                * process_D and stm_daemon_mock itself are terminated by the Execution Management daemon.
                * IMPORTANT: these results are not to be tested as part of this QT.


   **Post-conditions**

   - cleaning all deployed files.
   - terminating the Execution Management daemon and any still running child-process.


.. test-file:: 080004_ExM_ch8_error_codes_QT_report.xml
    :file: _test_reports/_bt_reports/080004_ExM_ch8_error_codes_QT_report.xml
    :id: BT_080004_ch8_error_codes_QT
    :auto_suites:
    :auto_cases: