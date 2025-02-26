.. test_spec:: validates_agent_start_with_a_parameter
   :id: TS_BINARY_STATEMACHINE_AGENT_PARAMETER
   :status: accepted
   :tests: SB_EXE_STM, SWS_SM_00622, SWS_SM_00623
   :tags: test_req_based


   **Test Design**
      
      This test verifies that an agent can be started with a parameter, that agent is started in state provided through parameter
      and if agent is already running, then shall transition to the state, which is provided as parameter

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

            # manually starting SMS proxy app with args 64555 which is the Service Instance ID of the Controller state machine. Requesting a State Transition for trigger 104

            #. **Expected Result**
               * The SMS proxy app is started thus we should get the log "SMSP: startup complete" in the dlt.txt
               * Read 104 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * Agent 2 is started and the service is offered. The log can be found in dlt.txt [OfferService successful for 64553]
               * FG transitions succeed
               * RequestState returns 0. The log is "RequestState response from SMM is 0"

      #. **Test step**

            # Requesting a State Transition for trigger 105

            #. **Expected Result**
               * Read 105 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * Agent 2 is stopped and the service is not offered anymore.
               * FG transitions in the actionitemlist for Agent2 new state succeed
               * RequestState returns 0.
