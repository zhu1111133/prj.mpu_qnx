.. test_spec:: validates_that_state_machine_manager_cancels_ongoing_request
   :id: TS_BINARY_STATEMACHINE_CANCEL_REQUEST
   :status: accepted
   :tests: SB_EXE_STM, SWS_SM_EXT_91010, SWS_SM_00606
   :tags: test_req_based

   **Test Design**
      
      This test verifies that during an ongoing request from an application, if there's a new one coming through for a state machine,
      the current request gets canceled and the new one is started.

   **Test Details**

      - Test setup

      .. literalinclude:: /tests/Readme.md

      .. uml:: 
         @startuml

         actor "App" as req1

         box "StateManagement" #LightBlue
            participant "<<Service Instance>>\nController" as sms0
            participant "<<plugin>>\nStateMachineService" as smsplugin
            participant "<<sw_comp>>\nStateMachineManager" as smm
            participant "<<StateMachine>>\nController" as controller
         end box

         note over sms0, controller : For more clarity between the relevant components, the EventHandler is not displayed

         activate smsplugin
         activate sms0
         activate smm
         activate controller

         req1 <--> sms0 : service offered/found

         == SEND REQUEST TO CONTROLLER FOR TRIGGER 106 ==
         note right of req1 : Controller transition requested.

         req1 -> sms0 : RequestState(CONTROLLER::106)
         sms0 -> smm : EV_EH_SET_SM_STATE;Controller;106
         smm -> controller : EV_EH_SET_SM_STATE;Controller;106

         controller -> controller : retrieve Controller's\n look-up table
         controller -> controller : start sending events to FGM


         == SEND REQUEST TO CONTROLLER FOR TRIGGER 106 ==

         req1 -> sms0 : RequestState(CONTROLLER::106)

         note right of req1 : At this point SMM hasn't sent an event for success/failure about the previous request

         sms0 -> smm : EV_EH_SET_SM_STATE;Controller;106
         smm -> smm : Check if there's a transition ongoing for the controller
         smm -> controller : stop the current transition
         controller -> sms0 : EV_EH_SET_SM_STATE_CANCELED;Controller;106
         sms0 ---> req1 : RequestState(Controller::106) CANCELED

         smm -> controller : EV_EH_SET_SM_STATE;Controller;106

         controller -> controller : retrieve Controller's\n look-up table
         controller -> controller : start sending events to FGM

         note left of controller
            The rest of ActionItems from the Controller
            are out of scope for this diagram!
         end note

         controller -> controller : transition OK

         controller -> sms0 : EV_EH_SET_SM_STATE_SUCCESS;Controller;106
         sms0 ---> req1 : RequestState(Controller::106) OK


         @enduml
