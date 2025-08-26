.. test_spec:: validates_sleep_state
   :id: TS_BINARY_STATEMACHINE_SLEEP
   :status: accepted
   :tests: SB_EXE_STM, SWS_SM_00624
   :tags: test_req_based

   **Test Design**
      
      This test verifies that STM state machine manager is able to process Sleep action item

   **Pre-Conditions**

      This test uses the configuration found in cfg001.
      
      .. literalinclude:: tests/VRTE_BT/config/Readme.md

   **Test Details**

      - Test setup

      .. literalinclude:: /tests/Readme.md

   **Test Execution**

      #. **Test step**

         # starting exm daemon and MachineFG::Startup transition therefore starts

         #. **Expected Result**
            * Exm daemon is started.
            * MachineFG transition to FG State Startup is initialized
            * State Machine Service creates a StateMachineService instance for each configured state machine. 

      #. **Test step**

            # manually starting SMS proxy app with args 64555 which is the Service Instance ID of the Controller state machine. Requesting a State Transition for trigger 106

            #. **Expected Result**
               * The SMS proxy app is started thus we should get the log "SMSP: startup complete" in the dlt.txt
               * Read 106 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * Two simultaneos requests are sent to state machine service skeleton
               * First request starts the sleep process
               * Second request cancels the ongoing operation (sleep process as well)
               * While processing the second request we observe that while sleeping, no other requests are sent until sleep is finished.
               * RequestState returns 0. The log is "RequestState response from SMM is 0"
