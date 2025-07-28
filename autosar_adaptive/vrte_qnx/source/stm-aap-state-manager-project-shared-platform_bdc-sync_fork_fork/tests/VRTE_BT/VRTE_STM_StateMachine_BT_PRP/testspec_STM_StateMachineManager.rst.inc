.. test_spec:: validates_that_state_machine_manager_receives_requests_from_proxy
   :id: TS_BINARY_STATEMACHINE_PROXY_REQUESTS
   :status: accepted
   :tests: SB_EXE_STM, 
           SWS_SM_EXT_91010, 
           SWS_SM_00603, 
           SWS_SM_00604, 
           SWS_SM_00607, 
           SWS_SM_00608, 
           SWS_SM_00648,
           SWS_SM_00400,
           SWS_SM_00401,
           SWS_SM_00001,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_STATE_MACHINE,
           PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE
   :tags: test_interface, test_req_based

   **Test Design**
      
      This test verifies that the StateMachineService skeleton receives requests from proxy, send them to state machine manager and then triggers FG transitions based on ARXML configuration.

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

            # manually starting SMS proxy app with args 64555 which is the Service Instance ID of the Controller state machine. Requesting a State Transition for trigger 12345

            #. **Expected Result**
               * The SMS proxy app is started thus we should get the log "SMSP: startup complete" in the dlt.txt
               * Read 12345 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * RequestState returns 10 since the trigger is not configured in the ARXML for Controller.
      
      #. **Test step**

            # Requesting a State Transition for trigger 101

            #. **Expected Result**
               * Read 101 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * Agent 2 is started and the service is offered through Service ID 64553. The log can be found in dlt.txt [OfferService successful for 64553]
               * FG transitions in the Agent2 initial state succeed. 
               * RequestState returns 0 (success)

      #. **Test step**

            # Requesting a State Transition for trigger 101

            #. **Expected Result**
               * Read 101 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * RequestState returns 11 because the current state isn't configured for trigger 101.
      
      #. **Test step**

            # Requesting a State Transition for trigger 100

            #. **Expected Result**
               * Read 100 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * Agent2 is set to S_Off state (final state)
               * FG transitions for S_Off succeed
               * Service is not being offered anymore for service ID 64553
               * RequestState returns 0. The log is "RequestState response from SMM is 0"

.. test_spec:: stop_start_same_agent_in_same_actionitemlist
   :id: TS_BINARY_STATEMACHINE_START_SAME_AGENT
   :status: accepted
   :tests: SB_EXE_STM,SWS_SM_91021, SWS_SM_91022, SWS_SM_91023, SWS_SM_00607, SWS_SM_00608, SWS_SM_00609, SWS_SM_00610, SWS_SM_00611, SWS_SM_00648, SWS_SM_00651
   :tags: test_req_based, test_interface

   **Test Design**
      
      This test verifies that the StateMachineService skeleton receives requests from proxy, send them to state machine manager and then triggers FG transitions based on ARXML configuration.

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

            # manually starting SMS proxy app with args 64555 which is the Service Instance ID of the Controller state machine. Requesting a State Transition for trigger 109

            #. **Expected Result**
               * The SMS proxy app is started thus we should get the log "SMSP: startup complete" as well "<Controller;start>" in the dlt.txt
               * Read 109 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * STM starts processing the action_items configured in order for trigger 109
               * STM sequentially processed items based the SYNC
               * Agents 1 and 2 are stoped and started again
               * FGs successfuly transition from one state to another based on the initial state configured for the agents.
               * RequestState for trigger 109 returns 0 (success)