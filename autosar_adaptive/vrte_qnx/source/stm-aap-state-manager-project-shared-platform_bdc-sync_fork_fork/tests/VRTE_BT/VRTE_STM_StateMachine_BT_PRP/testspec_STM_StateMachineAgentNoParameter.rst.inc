.. test_spec:: validates_agent_start_without_parameter
   :id: TS_BINARY_STATEMACHINE_AGENT_NO_PARAMETER
   :status: accepted
   :tests: SB_EXE_STM, SWS_SM_00612, SWS_SM_00613
   :tags: test_req_based


   **Test Design**
      
      This test verifies that an agent can be started without a parameter, that agent is started in the configured 
      initial mode and that if agent is already running, the processing action will be skipped.

   **Pre-Conditions**

      This test uses the configuration found in cfg001. The processes for FG1, FG2 and FG3 also have to be created within their Execution Manifest.
      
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

            # manually starting SMS proxy app with args 64555 which is the Service Instance ID of the Controller state machine. Requesting a State Transition for trigger 102

            #. **Expected Result** 
               * The SMS proxy app is started thus we should get the log "SMSP: startup complete" in the dlt.txt
               * Read 102 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * Agent 2 is started and the service is offered. The log can be found in dlt.txt [OfferService successful for 64553]
               * FG transitions succeed
               * RequestState returns 0. The log is "RequestState response from SMM is 0"

      #. **Test step**

            # Requesting a State Transition for trigger 103

            #. **Expected Result**
               * Read 103 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * Agent 2 is already running so nothing do to