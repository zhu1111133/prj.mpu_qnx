.. test_spec:: validates_that_triggerout_proxy_app_gets_current_state_of_Controller_sm
   :id: TS_BINARY_TRIGGEROUT_STATEMACHINE_STATE_CONTROLLER
   :status: accepted
   :tags: test_req_based, test_interface
   :tests: SWS_SM_00616,
           SWS_SM_00617,
           SWS_SM_91008,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_TRIGGEROUT_STATE_MACHINE,
           PUB_ARA_STM_TRIGGEROUT_STATE_MACHINE_STATE_NOTIFIER

   .. warning:: Add SWS_SM_00402 once feature #71596 is implemented.

      **Test Design**
      
      This test shall verify that an external application is able to get the state of a state machine through the configured TriggerOut interface for that state machine[SWS_SM_91008] [SWS_SM_00020]. This test is specific to the Controller State Machine.
      During a Controller state transition, when it has been started, the value of the "Notifier" field will be kInTransition, thus the external application will know that action items are being processed at the moment. [SWS_SM_00616]
      Once all action items have been sucessfully processed, so executed and all responses were successful, the value of the "Notifier" field will be set to the current state of the Controller state machine. [SWS_SM_00617]

      This test uses the configuration found in cfg001.

      :ref:`cfg001 configuration<cfg001_machine_configuration>`

   **Test Environment & Preparation:**

      .. literalinclude:: /tests/Readme.md

   **Test Steps**

      #. **Test step**

            # starting exm daemon and MachineFG::Startup and testing SWS_SM_91008

            #. **Expected Result**
               * stm daemon in running. It starts the Controller in InitialMode.
               * Controller TriggerOut service is being offered. In this test, the service is configured at instanceId 64556 so the following log will have to be found "OfferService successful for 64556"
               * Controller finishes InitialMode transitions

      #. **Test step**

            # Starting manually state_machine_triggerout_controller application and getting the current state from the Notiifer field in the TriggerOut service from the Controller.

            #. **Expected Result**
               * Due to Controller having finished the transitions for InitialMode, following log has to be found "Get current SM state: S_Startup, inTransition: false"

       #. **Test step**

            # Starting manually state_machine_smsproxy-controller process and starting a transition by calling RequestState with trigger 111. The trigger 111 requests STM to set state S_AgentStopWaitStart for Controller

            #. **Expected Result**
               * Following log has to be found "Skeleton RequestState called for instanceID: 64555 with trigger: 111"
               * Next log message to be found is, 'Broadcasting <EV_EH_SET_SM_STATE><Controller;111>'. 
               

      #. **Test step**

            # Getting the value from the 'Notifier' field via a notification due to change in it's value

            #. **Expected Result**
               * Following log has to be found "Callback of current state of SM: S_Startup, inTransition: true"


      #. **Test step**

            # Requesting the current state from the TriggerOut service from Controller and testing SWS_SM_00616

            #. **Expected Result**
               * Following log has to be found "Get current SM state: S_Startup, inTransition: true"

      #. **Test step**

            # Getting the value from the 'Notifier' field via a notification due to change in it's value after transition was successfull

            #. **Expected Result**
               * Following log has to be found "Callback of current state of SM: S_AgentStopWaitStart, inTransition: false"

      #. **Test step**

            # Requesting the current state from the TriggerOut service from Controller after all transitions have been successfully completed and testing SWS_SM_00617

            #. **Expected Result**
               * Following log has to be found "Get current SM state: S_AgentStopWaitStart, inTransition: false'"

   **Post Conditions**

      # Terminate any running processes that are running.

.. test_spec:: validates_that_SMs_are_correctly_notified
   :id: TS_BINARY_TRIGGEROUT_STATEMACHINE_STATE_MULTIPLE_SERVICES_OFFERED
   :status: accepted
   :tags: test_req_based, test_interface
   :tests: SWS_SM_00617,
           SWS_SM_91008,
           SWS_SM_00020,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_TRIGGEROUT_STATE_MACHINE,
           PUB_ARA_STM_TRIGGEROUT_STATE_MACHINE_STATE_NOTIFIER

   .. warning:: Add SWS_SM_00402 once feature #71596 is implemented.

      **Test Design**
      
      This test shall verify that an external application is able to get the state of a state machine through the configured TriggerOut interface for that state machine[SWS_SM_91008] [SWS_SM_00020].
      This test covers the scenario where Controller starts or stops agents and each agent has a TriggerOut interface configured that correctly gives the information about the state of the state machine.
      Once all action items from Controller and Agents have been sucessfully processed, so executed and all responses were successful, the value of the "Notifier" field will be set to the current state of the respective state machine. [SWS_SM_00617]

      This test uses the configuration found in cfg001.

      :ref:`cfg001 configuration<cfg001_machine_configuration>`

   **Test Environment & Preparation:**

      .. literalinclude:: /tests/Readme.md

   **Test Steps**

      #. **Test step**

            # starting exm daemon and MachineFG::Startup and testing SWS_SM_91008

            #. **Expected Result**
               * stm daemon in running. It starts the Controller in InitialMode.
               * Controller finishes InitialMode transitions
               * The following logs will be found as a result of the finalization of the transitions: "Broadcasting <EV_SMM_SM_STARTUP_FINISHED>", "Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_01;S_On>", "Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_02;S_On>", "Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Controller;S_Startup>"

       #. **Test step**

            # Starting manually state_machine_smsproxy-controller process and starting a transition by calling RequestState with trigger 100. The trigger 100 requests STM to set state S_Agents_Off for Controller

            #. **Expected Result**
               * Following log has to be found "Processing requests for Controller - S_Startup - 100 - S_Agents_Off"
               * Next log message to be found is, 'Success processing requests for Controller - S_Agents_Off - 100'.
               * Next log message to be found is, 'RequestState response from SMM is 0' 
               

      #. **Test step**

            # Starting manually state_machine_trigger_out_one_shot_agent_02_proxy_process and testing SWS_SM_00617 and SWS_SM_00020

            #. **Expected Result**
               * Following log has to be found "Get current SM state: S_Off, inTransition: false"

      #. **Test step**

            # Starting manually state_machine_trigger_out_one_shot_agent_01_proxy_process and testing SWS_SM_00617 and SWS_SM_00020

            #. **Expected Result**
               * Following log has to be found "Get current SM state: S_Off, inTransition: false"

      #. **Test step**

            # Starting manually state_machine_trigger_out_one_shot_agent_02_proxy_process and testing SWS_SM_00617 and SWS_SM_00020

            #. **Expected Result**
               * Following log has to be found "Get current SM state: S_Agents_Off, inTransition: false"

   **Post Conditions**

      # Terminate any running processes that are running.

.. test_spec:: validates_that_triggerout_proxy_app_gets_current_state_of_Agent02_sm
   :id: TS_BINARY_TRIGGEROUT_STATEMACHINE_STATE_AGENT
   :status: accepted
   :tags: test_req_based, test_interface
   :tests: SWS_SM_00616,
           SWS_SM_00617,
           SWS_SM_91008,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_TRIGGEROUT_STATE_MACHINE,
           PUB_ARA_STM_TRIGGEROUT_STATE_MACHINE_STATE_NOTIFIER

   .. warning:: Add SWS_SM_00402 once feature #71596 is implemented.

      **Test Design**
      
      This test shall verify that an external application is able to get the state of a state machine through the configured TriggerOut interface for that state machine[SWS_SM_91008] [SWS_SM_00020].
      This test covers the scenario for when the external application is using the TriggerOut service offered by an Agent.
      Once all action items from the Agent have been sucessfully processed, so executed and all responses were successful, the value of the "Notifier" field will be set to the current state of the agent state machine. [SWS_SM_00617]
      If requested while not all transitions are done, the response will be "kInTransition" [SWS_SM_00616]

      This test uses the configuration found in cfg001.

      :ref:`cfg001 configuration<cfg001_machine_configuration>`

   **Test Environment & Preparation:**

      .. literalinclude:: /tests/Readme.md

   **Test Steps**

      #. **Test step**

            # starting exm daemon and MachineFG::Startup and testing SWS_SM_91008

            #. **Expected Result**
               * stm daemon in running. It starts the Controller in InitialMode.
               * Controller finishes InitialMode transitions
               * Agent_01 TriggerOut service is being offered. In this test, the service is configured at instanceId 64558 so the following log will have to be found "OfferService successful for 64558"
               * The following logs will be found as a result of the finalization of the transitions: "Broadcasting <EV_SMM_SM_STARTUP_FINISHED>", "Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_01;S_On>", "Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_02;S_On>", "Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Controller;S_Startup>"

      #. **Test step**

            # Starting manually triggerOut_agent_02_proxy process.

            #. **Expected Result**
               * Adaptive application is sucessfully started

       #. **Test step**

            # Starting manually state_machine_smsproxy-agent_02 process and starting a transition by calling RequestState with trigger 2004. The trigger 2004 requests STM to set state FG1_Off for Agent_02

            #. **Expected Result**
               * Following log has to be found "Skeleton RequestState called for instanceID: 64553 with trigger: 2004"
               * Next log message to be found is, 'Broadcasting <EV_EH_SET_SM_STATE><Agent_02;2004>'.
               * Next log message to be found is, 'Broadcasting <EV_EH_SET_SM_STATE_SUCCESS><Agent_02;2004>' 
               * Next log message to be found is, 'Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_02;FG1_Off>' 
      
       #. **Test step**

            # Getting the value from the 'Notifier' field via a notification due to change in it's value

            #. **Expected Result**
               * Following log has to be found "Callback of current state of SM: FG1_Off, inTransition: false"
               

      #. **Test step**

            # Requesting the current state from the 'Notifier' field from the Agent_02 TriggerOut service and testing SWS_SM_00617

            #. **Expected Result**
               * Following log has to be found "Get current SM state: FG1_Off, inTransition: false"

      #. **Test step**

            # Requesting a transition by calling RequestState with trigger 2004. The trigger 2004 requests STM to set state FG1_On for Agent_02

            #. **Expected Result**
               * Following log has to be found "Skeleton RequestState called for instanceID: 64553 with trigger: 2004"
               * Next log message to be found is, 'Broadcasting <EV_EH_SET_SM_STATE><Agent_02;2004>'.
               * Next log message to be found is, 'Broadcasting <EV_EH_SET_SM_STATE_SUCCESS><Agent_02;2004>' 
               * Next log message to be found is, 'Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_02;FG1_On>' 
               

      #. **Test step**

            # Requesting the current state from the 'Notifier' field from the Agent_02 TriggerOut service and testing SWS_SM_00617

            #. **Expected Result**
               * Following log has to be found "Get current SM state: FG1_On, inTransition: false"


   **Post Conditions**

      # Terminate any running processes that are running.