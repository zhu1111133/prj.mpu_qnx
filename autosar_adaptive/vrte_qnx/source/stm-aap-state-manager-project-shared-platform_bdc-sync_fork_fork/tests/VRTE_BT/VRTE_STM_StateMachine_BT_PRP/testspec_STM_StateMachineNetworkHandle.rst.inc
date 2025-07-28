.. test_spec:: validates_network_handle_request
   :id: TS_BINARY_STATEMACHINE_NETWORK_HANDLE_REQUEST
   :status: accepted
   :tests: SB_EXE_STM, 
           SWS_SM_00625, 
           SWS_SM_00626, 
           SWS_SM_00303,
           SWS_SM_91004
   :tags: test_req_based

   **Test Design**
      
      This test verifies that STM state machine manager is able to activate/deactivate a network handle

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

            # manually starting SMS proxy app with args 64553 which is the Service Instance ID of the Agent_02 state machine. Requesting a State Transition for trigger 2003

            #. **Expected Result**
               * The SMS proxy app is started thus we should get the log "SMSP: startup complete" in the dlt.txt
               * Read 2003 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * Network state change to kFullCom is sent to NetworkState interface
               * RequestState returns 0. The log is "RequestState response from SMM is 0"

      #. **Test step**

            # Requesting a State Transition for trigger 2003

            #. **Expected Result**
               * Read 2003 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * Network state change to kNoCom is sent to NetworkState interface
               * RequestState returns 0. The log is "RequestState response from SMM is 0"

.. test_spec:: validates_network_handle_notification
   :id: TS_BINARY_STATEMACHINE_NETWORK_HANDLE_NOTIFICATION
   :status: accepted
   :tests: SB_EXE_STM, 
           SWS_SM_00620, 
           SWS_SM_00621, 
           SWS_SM_00300, 
           SWS_SM_00301, 
           SWS_SM_00302, 
           SWS_SM_91004
   :tags: test_req_based

   **Test Design**
      
      This test verifies that STM state machine manager is able to change state machine states based on network state notifications

   .. uml::
   
      box "StateManagement" #LightBlue
         participant "<<StateMachine>>\nAgent_01" as agent1
         participant StateMachineManager as smm
         participant "<<ServiceInterface>>\nNetworkState" as nm_if
      end box
      participant NM as nm
      entity "NM_NetworkHandle_PN1" as pn1 #00FFFF
      activate agent1
      activate nm
      activate smm
      == STM-NM ara::com phase ==
      nm_if --> nm : subscribe to all offered \nService Instances from the \nNetworkState Service Interface
      activate nm_if
      nm_if <-- nm
      deactivate nm_if
      == NM_NetworkHandle_PN1 gets inactive ==
      loop nm messages periodically received
         pn1 -> nm : nm_message
         activate pn1
      end
      nm -> nm : recognizes NM_NetworkHandle_PN1 is inactive
      nm -> nm_if : NetworkCurrentState(kNoCom)
      activate nm_if
      == NM interacts with SMM ==
      nm_if -> smm : EV_NM_NOTIFY_NMH_STATE, "60000;kNoCom"
      deactivate nm_if
      smm -> smm : getNetworkHandleByInstanceId("60000")
      note right of smm : 60000 --> NM_NetworkHandle_PN1
      smm -> smm : getStateMachinesByNetworkHandle("NM_NetworkHandle_PN1")
      note right of smm : NM_NetworkHandle_PN1 --> Agent_01
      smm -> smm : construct trigger
      == StateMachineState transition triggered by NM ==
      smm -> agent1 : transition request\n(NM_NetworkHandle_PN1/noCom)
      agent1 -> agent1 : verifyTrigger()
      agent1 -> agent1 : PlatformFG_Off ActionList complete
      == NM_NetworkHandle_PN1 gets active ==
      loop nm messages periodically received
         pn1 -> nm : nm_message
         activate pn1
      end
      nm -> nm : recognizes NM_NetworkHandle_PN1 is active
      nm -> nm_if : NetworkCurrentState(kFullCom)
      activate nm_if
      == NM interacts with SMM ==
      nm_if -> smm : EV_NM_NOTIFY_NMH_STATE, "60000;kFullCom"
      deactivate nm_if
      smm -> smm : getNetworkHandleByInstanceId("60000")
      note right of smm : 60000 --> NM_NetworkHandle_PN1
      smm -> smm : getStateMachinesByNetworkHandle("NM_NetworkHandle_PN1")
      note right of smm : NM_NetworkHandle_PN1 --> Agent_01
      smm -> smm : construct trigger
      == StateMachineState transition triggered by NM ==
      smm -> agent1 : transition request\n(NM_NetworkHandle_PN1/fullCom)
      agent1 -> agent1 : verifyTrigger()
      agent1 -> agent1 : PlatformFG_On ActionList complete

   **Pre-Conditions**

      This test uses the configuration found in cfg003.
      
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

            # manually starting SMS proxy app with args 64555 which is the Service Instance ID of the Agent_01 state machine. Requesting a State Transition for trigger 1001

            #. **Expected Result**
               * The SMS proxy app is started thus we should get the log "SMSP: startup complete" in the dlt.txt
               * Read 1001 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * Transition to state Agent_01/PlatformFG_On is successfull
               * An notification event EV_NM_NOTIFY_NMH_STATE with kNoCom is received from network state
               * A valid trigger is found inside Agent_01 look-up table
               * Transition from Agent_01/PlatformFG_On to Agent_01/PlatformFG_Off successfully

      #. **Test step**

            #Requesting a State Transition for trigger 1002

            #. **Expected Result**
               * Read 1002 from /opt/vrte/share/test/stm/RequestState log is created in the dlt.txt
               * Transition to state Agent_01/S_PN1_On is successfull
               * An notification event EV_NM_NOTIFY_NMH_STATE with kFullCom is received from network state
               * A valid trigger is found inside Agent_01 look-up table
               * Transition from Agent_01/S_PN1_On to Agent_01/PlatformFG_On successfull