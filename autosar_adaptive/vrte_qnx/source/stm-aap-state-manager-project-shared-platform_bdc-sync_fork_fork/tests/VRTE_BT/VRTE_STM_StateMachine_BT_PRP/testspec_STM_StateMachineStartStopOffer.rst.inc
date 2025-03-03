.. test_spec:: validates_start_stop_offer_state_machine_instances
   :id: TS_BINARY_STATEMACHINE_OFFER_INSTANCES
   :status: accepted
   :tests: SB_EXE_STM, SWS_SM_00600, SWS_SM_00614, SWS_SM_00615, SWS_SM_00618, SWS_SM_00619
   :tags: test_req_based, test_interface

   **Test Design**
      
      This test verifies that all configured StateMachines instances are offered and stopped offered based on the lifecycle of the Agents (StateMachine)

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
               * State Machine Service creates a StateMachineService instance for each configured state machine. [SWS_SM_00600]

       #. **Test step**

            # manually starting SMS proxy app with args 64555 which is the Service Instance ID of the Controller state machine. Requesting a State Transition [SWS_SM_00600] by writing into /opt/vrte/share/test/stm/RequestState file value 101

            #. **Expected Result**
               * The SMS proxy app is started thus we should get the log "SMSP: startup complete" in the dlt.txt
               * Read 101 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt

      #. **Test step**

            # Starting an Agent depending on the given trigger that is requested to Controller State Machine. The trigger 101 is written into /opt/vrte/share/test/stm/RequestState

            #. **Expected Result**
               * Trigger 101 is requested to the Controller
               * Agent1 is already started from the init mode. Controller starts Agent 2
               * StateMachineService creates a service with ID 64553 as configured for Agent 2. [SWS_SM_00618] The log can be found in dlt.txt [OfferService successful for 64553]
               * RequestState was successfull, returing 0 (success) to the SMS proxy app. [LOG: RequestState(101) returned: 0]
               
               
               
      #. **Test step**

            # Stopping an Agent depending on the given trigger that is requested to Controller State Machine. The trigger 100 is written into /opt/vrte/share/test/stm/RequestState

            #. **Expected Result**
               * Trigger 100 is requested to the Controller.
               * Agent 2 is stopped following the configuration for this trigger.
               * All configured action item lists for Agent_02 final mode are set to Off state
               * StateMachineService removes the previously created service for Agent 2 [SWS_SM_00619] thus any application subscribed to the service for Agent 2 loses connection to the interface
