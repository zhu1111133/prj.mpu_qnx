.. test_spec:: simple_agent_rename
   :id: TS_BINARY_DYNAMIC_SOTA_START_UPDATE_SESSION_REQUEST
   :status: accepted
   :tags: test_req_based
   :tests: SWS_SM_EXT_00002,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00205,
           SWS_SM_00206,
           SWS_SM_00209,
           SWS_SM_00630,
           SWS_SM_00631,
           SWS_SM_00632,
           SWS_SM_00633,
           SWS_SM_00634,
           SWS_SM_00636,
           SWS_SM_00637,
           SWS_SM_00638,
           SWS_SM_00640,
           SWS_SM_EXT_00646,
           SWS_SM_00647,
           SWS_SM_00649,
           PUB_ARA_STM_REQUESTUPDATE,
           PUB_ARA_STM_PREPAREUPDATE,
           PUB_ARA_STM_VERIFYUPDATE,
           PUB_ARA_STM_STOPUPDATE,
           PUB_ARA_STM_UPDATEALLOWED

   **Test Design**

       | This test covers a complete simple update procedure.
       | The update only consists of a new configuration (Agent_02 is being renamed to Agent_0B)

   **Test Details**

   .. uml::

      @startuml
      actor "UCMSMockApp" as ucm
      participant "<<ServiceInterface>>\nUpdateRequest" as ucm_if
      participant SMM as smm
      participant "<<ServiceInterface>>\nUpdateAllowedService" as updallow_if
      participant "<<ServiceInterface>>\nStateMachineService\nController" as controller_if
      actor "SmsMockApp" as app

      ucm --> ucm_if : StartUpdateSession()
      ucm_if --> updallow_if : EV_EH_START_UPDATE
      updallow_if -> updallow_if : Field UpdateAllowed\n kUpdateNotAllowed
      ucm_if <-- updallow_if : EV_EH_START_UPDATE_NOK
      ucm <-- ucm_if : STATUS_REJECTED (0)

      ucm --> ucm_if : StartUpdateSession()
      ucm_if --> updallow_if : EV_EH_START_UPDATE
      updallow_if -> updallow_if : Field UpdateAllowed\n kUpdateAllowed
      ucm_if <-- updallow_if : EV_EH_START_UPDATE_OK
      ucm_if --> smm : EV_EH_NOTIFY_UPDATE_SESSION_GRANTED
      smm -> smm : active blocking\n Shutdown and Restart\n requests
      ucm_if <-- smm : EV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK
      ucm <-- ucm_if : STATUS_SUCCESS (0)

      controller_if <-- app : RequestState(107)
      smm <-- controller_if : EV_EH_SET_SM_STATE;Controller;107
      smm -> smm : transition for Shutdown or Restart
      smm --> controller_if : EV_EH_SET_SM_UPDATE_IN_PROGRESS;Controller;107
      controller_if --> app : kUpdateInProgress

      ucm --> ucm_if : StartUpdateSession()
      ucm_if -> ucm_if: m_state == State::UpdateRunning
      ucm <-- ucm_if : STATUS_NOT_ALLOWED_MULTIPLE_UPDATE_SESSIONS (9)

      ucm --> ucm_if : PrepareUpdate({"FG2","FG3"})
      ucm <-- ucm_if : STATUS_SUCCESS (0)

      note across
          An update is being simulated by replacing cfg001 with cfg004.
      end note

      ucm --> ucm_if : VerifyUpdate({"FG2","FG3"})
      ucm <-- ucm_if : STATUS_SUCCESS (0)
      @enduml

.. test_spec:: prepare_rollback
   :id: TS_BINARY_DYNAMIC_SOTA_PREPARE_ROLLBACK
   :status: accepted
   :tags: test_req_based
   :tests: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00641,
           SWS_SM_00642,
           SWS_SM_00643,
           SWS_SM_00645,
           SWS_SM_00208,
           SWS_SM_91010,
           SWS_SM_91016,
           SWS_SM_91017,
           SWS_SM_91018,
           SWS_SM_91019,
           PUB_ARA_STM_REQUESTUPDATE,
           PUB_ARA_STM_PREPAREROLLBACK,
           PUB_ARA_STM_UPDATEALLOWED

   **Test Design**

       | This test covers a PrepareRollback call

   **Test Details**

   .. uml::

      @startuml
      actor "UCMSMockApp" as ucm
      participant "<<ServiceInterface>>\nUpdateRequest" as ucm_if
      participant SMM as smm
      participant "<<ServiceInterface>>\nUpdateAllowedService" as updallow_if
      participant "<<ServiceInterface>>\nStateMachineService\nController" as controller_if
      actor "SmsMockApp" as app

      ucm --> ucm_if : PrepareRollback({"FG2","FG3"})
      ucm <-- ucm_if : STATUS_REJECTED (5)

      ucm --> ucm_if : StartUpdateSession()
      ucm_if --> updallow_if : EV_EH_START_UPDATE
      updallow_if -> updallow_if : Field UpdateAllowed\n kUpdateAllowed
      ucm_if <-- updallow_if : EV_EH_START_UPDATE_OK
      ucm_if --> smm : EV_EH_NOTIFY_UPDATE_SESSION_GRANTED
      smm -> smm : active blocking\n Shutdown and Restart\n requests
      ucm_if <-- smm : EV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK
      ucm <-- ucm_if : STATUS_SUCCESS (0)

      ucm --> ucm_if : PrepareRollback({"FG2","FG3"})
      ucm <-- ucm_if : STATUS_SUCCESS (0)

      controller_if <-- app : RequestState(101)
      controller_if --> app : kUpdateInProgress
      @enduml

.. test_spec:: overall_timeout
   :id: TS_BINARY_DYNAMIC_SOTA_OVERALL_TIMEOUT
   :status: accepted
   :tags: test_req_based
   :tests: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00203,
           SWS_SM_00209,
           SWS_SM_00204,
           SWS_SM_EXT_00073,
           PUB_ARA_STM_REQUESTUPDATE,
           PUB_ARA_STM_UPDATEALLOWED

   **Test Design**

       | This test covers a SOTA timeout. After the timeout, we check that the controller SMS interface is active again.

   **Test Details**

   .. uml::

      @startuml
      actor "UCMSMockApp" as ucm
      participant "<<ServiceInterface>>\nUpdateRequest" as ucm_if
      participant SMM as smm
      participant "<<ServiceInterface>>\nUpdateAllowedService" as updallow_if

      ucm --> ucm_if : StartUpdateSession()
      ucm_if --> updallow_if : EV_EH_START_UPDATE
      updallow_if -> updallow_if : Field UpdateAllowed\n kUpdateAllowed
      ucm_if <-- updallow_if : EV_EH_START_UPDATE_OK
      ucm_if --> smm : EV_EH_NOTIFY_UPDATE_SESSION_GRANTED
      smm -> smm : active blocking\n Shutdown and Restart\n requests
      ucm_if <-- smm : EV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK
      ucm <-- ucm_if : STATUS_SUCCESS (0)

      ucm_if -> ucm_if : EV_EH_UPDATE_TIMEOUT_INTERNAL
      ucm_if -> smm : EV_EH_UPDATE_TIMEOUT
      note right of smm: set m_updateActive to false\nThis unblocks the controller in SMM

      ucm_if -> sms : EV_EH_UPDATE_TIMEOUT
      note right of sms: unblock all interfaces
      @enduml

.. test_spec:: failed_fg_state_changes
   :id: TS_BINARY_DYNAMIC_SOTA_FAILED_FG_STATE_CHANGES
   :status: accepted
   :tags: test_req_based
   :tests: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00203,
           SWS_SM_00635,
           SWS_SM_00644,
           SWS_SM_00006,
           SWS_SM_91010,
           SWS_SM_91016,
           SWS_SM_91017,
           SWS_SM_91018,
           SWS_SM_91019,
           PUB_ARA_STM_REQUESTUPDATE,
           PUB_ARA_STM_PREPAREUPDATE,
           PUB_ARA_STM_UPDATEALLOWED

   **Test Design**

       | This test uses a configuration in which PrepareUpdate and PrepareRollback try set FGs into states that are not defined.

   **Test Details**

   .. uml::

      @startuml
      actor "UCMSMockApp" as ucm
      participant "<<ServiceInterface>>\nUpdateRequest" as ucm_if
      participant SMM as smm
      participant "<<ServiceInterface>>\nUpdateAllowedService" as updallow_if

      ucm --> ucm_if : StartUpdateSession()
      ucm_if --> updallow_if : EV_EH_START_UPDATE
      updallow_if -> updallow_if : Field UpdateAllowed\n kUpdateAllowed
      ucm_if <-- updallow_if : EV_EH_START_UPDATE_OK
      ucm_if --> smm : EV_EH_NOTIFY_UPDATE_SESSION_GRANTED
      smm -> smm : active blocking\n Shutdown and Restart\n requests
      ucm_if <-- smm : EV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK
      ucm <-- ucm_if : STATUS_SUCCESS (0)

      ucm --> ucm_if : PrepareUpdate({"FG2","FG3"})
      ucm <-- ucm_if : STATUS_PREPARE_UPDATE_FAILED (7)

      ucm --> ucm_if : PrepareRollback({"FG2","FG3"})
      ucm <-- ucm_if : STATUS_PREPARE_ROLLBACK_FAILED (8)
      @enduml

.. test_spec:: verify_update_fails
   :id: TS_BINARY_DYNAMIC_SOTA_VERIFY_UPDATE_FAILS
   :status: accepted
   :tags: test_req_based
   :tests: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00639,
           SWS_SM_00207,
           SWS_SM_91010,
           SWS_SM_91016,
           SWS_SM_91017,
           SWS_SM_91018,
           SWS_SM_91019,
           PUB_ARA_STM_REQUESTUPDATE,
           PUB_ARA_STM_PREPAREUPDATE,
           PUB_ARA_STM_VERIFYUPDATE,
           PUB_ARA_STM_UPDATEALLOWED

   **Test Design**

       | This test uses a configuration in which VerifyUpdate tries set FGs into states that are not defined.

   **Test Details**

   .. uml::

      @startuml
      actor "UCMSMockApp" as ucm
      participant "<<ServiceInterface>>\nUpdateRequest" as ucm_if
      participant SMM as smm
      participant "<<ServiceInterface>>\nUpdateAllowedService" as updallow_if

      ucm --> ucm_if : StartUpdateSession()
      ucm_if --> updallow_if : EV_EH_START_UPDATE
      updallow_if -> updallow_if : Field UpdateAllowed\n kUpdateAllowed
      ucm_if <-- updallow_if : EV_EH_START_UPDATE_OK
      ucm_if --> smm : EV_EH_NOTIFY_UPDATE_SESSION_GRANTED
      smm -> smm : active blocking\n Shutdown and Restart\n requests
      ucm_if <-- smm : EV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK
      ucm <-- ucm_if : STATUS_SUCCESS (0)

      ucm --> ucm_if : PrepareUpdate({"FG2","FG3"})
      ucm <-- ucm_if : STATUS_PREPARE_UPDATE_SUCCESS (0)

      ucm --> ucm_if : VerifyUpdate({"FG2","FG3"})
      ucm <-- ucm_if : STATUS_VERIFY_UPDATE_FAILED (6)
      @enduml
      
.. test_spec:: test_controller_blocked_in_nm_changes
   :id: TS_BINARY_DYNAMIC_SOTA_CONTROLLER_BLOCKED
   :status: accepted
   :tags: test_req_based
   :tests: SWS_SM_00627,
           SWS_SM_00628,
           PUB_ARA_STM_REQUESTUPDATE,
           PUB_ARA_STM_PREPAREUPDATE,
           PUB_ARA_STM_VERIFYUPDATE,
           PUB_ARA_STM_UPDATEALLOWED

   **Test Design**

       This test covers the partial and full blocking of the controller SM to NM Handle state changes during an 
       update session as well as that an Agent shall keep its state when it is in VerifyUpdate state and NMNetworkHandle
       chnages are received
       This test will only consider the prepare update stage  and verify update of an update session.

   **Test Details**

   .. uml::

        @startuml
            actor "UCMSMockApp" as ucm
            actor "NMMockApp" as nm
            actor "SmsMockApp" as app
            box "StateManagement" #LightBlue
                participant "<<ServiceInterface>>\nUpdateRequest" as ucm_if
                participant SMM as smm
                participant "Controller" as controller <<StateMachine>>
                participant "Agent1" as agent1 <<StateMachine>>
                participant "<<ServiceInterface>>\nUpdateAllowedService" as updallow_if
                participant "Controller" as controller_if <<StateMachineService>>
                participant "Agent1" as agent1_if <<StateMachineService>>
                participant "NetworkState" as network_state <<ServiceInterface>>
            end box
            
            ucm --> ucm_if : StartUpdateSession()
            ucm_if --> updallow_if : EV_EH_START_UPDATE
            updallow_if -> updallow_if : Field UpdateAllowed\n kUpdateAllowed
            ucm_if <-- updallow_if : EV_EH_START_UPDATE_OK
            ucm_if --> smm : EV_EH_NOTIFY_UPDATE_SESSION_GRANTED
            smm -> smm : active blocking\n Shutdown and Restart\n requests
            ucm_if <-- smm : EV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK
            ucm <-- ucm_if : STATUS_SUCCESS (0)
            
            controller_if <-- app : RequestState(113)
            smm <-- controller_if : EV_EH_SET_SM_STATE;Controller;113
            smm -> controller : transition to S_Agent01_Off
            controller -> controller : transition to S_Agent01_Off Success
            
            note across
                Controller can react to kNoCom when it is in state S_Agent01_Off
            end note
            nm -> network_state : ID 60000;kNoCom
            network_state -> smm : ID 60000;kNoCom
            smm -> controller : transition to S_Startup
            controller -> controller : transition to S_Startup Sucess
            
            controller_if <-- app : RequestState(114)
            smm <-- controller_if : EV_EH_SET_SM_STATE;Controller;114
            smm -> controller : transition to S_PN1_On
            controller -> controller : transition to S_PN1_On Sucess
            nm -> network_state : ID 60000;kFullCom
            network_state -> smm : ID 60000;kFullCom
            smm -> smm : transition for Shutdown or Restart
            smm --> controller_if : EV_EH_SET_SM_UPDATE_IN_PROGRESS;Controller;107
            controller_if --> app : kUpdateInProgress
            
            note across
                Shutdown PN1 to try to cgnage the state of the controller during prepare update.
            end note
            
            controller_if <-- app : RequestState(115)
            smm <-- controller_if : EV_EH_SET_SM_STATE;Controller;115
            smm -> controller : transition to S_PN1_Off
            controller -> controller : transition to S_PN1_Off Sucess
            nm -> network_state : ID 60000;kNoCom
            
            ucm --> ucm_if : PrepareUpdate({"FG2","FG3"})
            ucm <-- ucm_if : STATUS_SUCCESS (0)
            note across
                An update is being simulated by replacing cfg001 with cfg004.
            end note
            app -> agent1_if: RequestState(1002)
            smm <-- agent1_if : EV_EH_SET_SM_STATE;Agent01;1002
            smm -> agent1 : transition to S_PN1_On
            agent1 -> agent1 : transition to S_PN1_On Sucess
            nm -> network_state : ID 60000;kFullCom
            network_state -> smm : ID 60000;kFullCom
            smm -> smm : Controller is involved in the current SOTA, state change request will not be processed
            note across
                Agent_0B (renamed from Agent_02) is set to VerifyUpdate state
            end note
            ucm --> ucm_if : VerifyUpdate({"FG2","FG3"})
            network_state -> smm : ID 60000;kFullCom
            smm -> smm : Agent_0B is involved in the current SOTA, state change request will not be processed
        @enduml


.. test_spec:: test_resetmachine_and_continueupdate
   :id: TS_BINARY_DYNAMIC_SOTA_RESETMACHINE_AND_CONTINUEUPDATE
   :status: accepted
   :tags: test_req_based, test_interface
   :tests: SWS_SM_EXT_00646,
           SWS_SM_EXT_00078,
           SWS_SM_EXT_00079,         
           SWS_SM_00202,
           SWS_SM_00204,
           SWS_SM_00209,
           SWS_SM_91016,
           PUB_ARA_STM_REQUESTUPDATE,
           PUB_ARA_STM_RESETMACHINE,
           PUB_ARA_STM_STOPUPDATE,
           PUB_ARA_STM_UPDATEALLOWED

    **Test Design**
      
        This test shall execute the complete sequence triggered after receiving from the UCM (UCM mock) the request
        for the method ResetMachine() during an active update session. The internal logic from the STM daemon shall 
        accept the request and bring the Controller to the StateMachineState marked as RestartState; which shall
        contain, among other ActionItems, the MachineFG::Restart and MachineFG::RestartOS. The target hosting The
        deployment of this test shall restart. The EXM daemon will be started and it will start the rest of the 
        MachineFG processes (STM daemon among them). The STM daemon shall recognize via the persisted value update_session
        that there is an ongoing update session and shall bring the Controller to the ContinueUpdate StateMachineState.
        The UpdateRequest plugin as well as the SMM should be ready to proceed with any UCM call, except for RequestUpdateSession
        which shall return the error kNotAllowedMultipleUpdateSessions if called.
    

    **Preconditions**

        This test uses the configuration found in cfg001.

        :ref:`cfg001 configuration<cfg001_machine_configuration>`

        Hints about the configuration: 

        Since persistency works in the context of a process, it may not be so easy to manipulate the persisted update_session 
        manually or via other process. Therefore the restart has to be tested within the same test. Testing the restart from the 
        STM daemon perspective means, that the stm daemon is stopped and started again. But once the STM daemon is terminated, it 
        cannot be started by the EXM daemon, since there is no process requesting a new MachineFG state transition. The EXM daemon
        has to be restarted as well, in order to force a MachineFG::Startup, where the STM daemon will be started again.

    **Test Environment & Preparation:**

        .. literalinclude:: /tests/Readme.md

    **Test Steps**

        1. **Test step**

            - starting exm daemon and MachineFG::Startup. The STM daemon initialization will start and among other components, the UpdateRequest plugin and SMM will be initialized.
            - **Expected Results**

                * STM daemon is started
                * No active update session is found by the SMM and therefore the Controller will go to its InitialMode
                * No active update session is found by the UpdateRequest plugin
                * UpdateRequest service interface is offered
                * ActionItemList from InitialMode is processed
                * Verifying that Controller::InitialMode state was successfully reached by finding the log "Broadcasting <EV_SMM_SM_STARTUP_FINISHED>"
        
        2. **Test step**

            - Starting manually UpdateAllowed mock process and updating kUpdateAllowed allowing an update session
            - **Expected Results**

                * UpdateAllowed mock process finds UpdateAllowed service 
                * Field UpdateAllowed is updated with kUpdateAllowed 

        3. **Test step**

            - Starting manually UCM mock process and requesting to start an update session
            - **Expected Results**

                * UCM mock process finds UpdateRequest service 
                * UCM gets granted an update session as return value from the RequestUpdateSession method call. 
               

        4. **Test step**

            - SWS_SM_91016, SWS_SM_00202, SWS_SM_00204, SWS_SM_EXT_00079: the UCM mock process shall request the ResetMachine method call.
            - **Expected Results**

                * UpdateRequest plugin accepts the ResetMachine and triggers EV_EH_RESET_MACHINE (SWS_SM_00202, SWS_SM_91016)
                * STM internal logic executes transition to RestartState state from the Controller (SWS_SM_EXT_00079)
                * STM internal logic prints update session value during shutdown phase (SWS_SM_00204)
                * MachineFG::Restart and MachineFG::RestartOS shall be reached
                * All processes started by the EXM daemon are terminated

        5. **Test step** 

            - Stop manually the UCM mock and UpdateAllowed mock processes
            - **Expected Results**

                - no process used in this test shall run, except for the EXM daemon.

        
        6. **Test step**

            - Call for restart the host target where the adaptive machine is deployed
            - **Expected Results**

                - the host target is restarted.
                - notes:
                    - this can be achieved either via the shutdown_handler process or via system calls using the test-framework.

        7. **Test step**

            - SWS_SM_EXT_00079, SWS_SM_00204: Starting exm daemon and MachineFG::Startup within an ongoing update session. Among other components the SMM and UpdateRequest plugin will be initialized.
            - **Expected Results**

                * stm daemon in started. 
                * SMM retrieves the persisted update_session value and since it is true, it starts the Controller in ContinueUpdate state. (SWS_SM_EXT_00079, SWS_SM_00204)
                * ActionItemList from ContinueUpdate is processed
                * Verifying that Controller::ContinueUpdate state was successfully reached by finding the log "Broadcasting <EV_SMM_SM_STARTUP_FINISHED>"
                * the UpdateRequest plugin recognize the persisted update_session == true 
                * once EV_SMM_SM_STARTUP_FINISHED is received, the UpdateRequest is fully functional
                
        8. **Test step**

            - SWS_SM_00209: Starting manually UCM mock process and requesting a new update session via RequestUpdateSession()
            - **Expected Results**

                * the UpdateRequest plugin shall reject the call with the error kNotAllowedMultipleUpdateSessions
        
        9. **Test step**

            - SWS_SM_EXT_00646: Requesting via the UCM mock process to stop the ongoing update session
            - **Expected Results**

                * the StopUpdateSession is accepted by the UpdateRequest plugin SWS_SM_EXT_00646
                * the update session is finalized

        10. **Test step**

            - Starting manually Controller StateMachineService Proxy process as self terminating process and request a Controller shutdown
            - **Expected Results**

                * the Controller performs the shutdown
                * MachineFG::Shutdown and MachineFG::ShutdownOS shall be reached. 
                * All processes started by the EXM daemon are terminated
        

   **Post Conditions**

    Terminate any still running process.


.. test_spec:: verify_reject_update_request
   :id: TS_BINARY_DYNAMIC_SOTA_VERIFY_REJECT_UPDATE_REQUEST
   :status: accepted
   :tags: test_req_based
   :tests: SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00206,
           SWS_SM_00207,
           SWS_SM_00208,
           SWS_SM_91010,   
           SWS_SM_91016,
           SWS_SM_91017,
           SWS_SM_91018,
           SWS_SM_91019,
           SWS_SM_EXT_00077,
           PUB_ARA_STM_REQUESTUPDATE,
           PUB_ARA_STM_PREPAREUPDATE,
           PUB_ARA_STM_VERIFYUPDATE,
           PUB_ARA_STM_PREPAREROLLBACK,
           PUB_ARA_STM_UPDATEALLOWED,
           PUB_ARA_STM_STOPUPDATE

    **Test Design**

        This test shall execute verify that the PrepareUpdate, VerifyUpdate, and PrepareRollback functions fail 
        any calls containing a FunctionGroup parameter listed in the rejectUpdateFGList.
        The function calls to PrepareUpdate, VerifyUpdate, and PrepareRollback with FunctionGroups listed in 
        rejectUpdateFGList should consistently result in failures.
    
   **Test Details**

   .. uml::

      @startuml
      actor "UCMSMockApp" as ucm
      participant "<<ServiceInterface>>\nUpdateRequest" as ucm_if
      participant SMM as smm
      participant "<<ServiceInterface>>\nUpdateAllowedService" as updallow_if

      ucm --> ucm_if : StartUpdateSession()
      ucm_if --> updallow_if : EV_EH_START_UPDATE
      updallow_if -> updallow_if : Field UpdateAllowed\n kUpdateAllowed
      ucm_if <-- updallow_if : EV_EH_START_UPDATE_OK
      ucm_if --> smm : EV_EH_NOTIFY_UPDATE_SESSION_GRANTED
      smm -> smm : active blocking\n Shutdown and Restart\n requests
      ucm_if <-- smm : EV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK
      ucm <-- ucm_if : STATUS_SUCCESS (0)

      ucm --> ucm_if : PrepareUpdate({"PlatformFG, DefaultFG"})
      ucm <-- ucm_if : STATUS_PREPARE_UPDATE_FAILED (7)

      ucm --> ucm_if : VerifyUpdate({"PlatformFG, DefaultFG"})
      ucm <-- ucm_if : STATUS_VERIFY_UPDATE_FAILED (6)

      ucm --> ucm_if : PrepareRollback({"PlatformFG, DefaultFG"})
      ucm <-- ucm_if : STATUS_PREPARE_ROLLBACK_FAILED (8)
      @enduml


    **Preconditions**

        This test uses the configuration found in cfg001.

        :ref:`cfg001 configuration<cfg001_machine_configuration>`

        Hints about the configuration: 

        The PlatformFG is configured for rejectUpdateFGList that should trigger a rejection.

    **Test Environment & Preparation:**

        .. literalinclude:: /tests/Readme.md

    **Test Steps**

        1. **Test step**

            - starting exm daemon and MachineFG::Startup. The STM daemon initialization will start and among other components, the UpdateRequest plugin and SMM will be initialized.
            - **Expected Results**

                * STM daemon is started
                * No active update session is found by the SMM and therefore the Controller will go to its InitialMode
                * No active update session is found by the UpdateRequest plugin
                * UpdateRequest service interface is offered
                * ActionItemList from InitialMode is processed
                * Verifying that Controller::InitialMode state was successfully reached by finding the log "Broadcasting <EV_SMM_SM_STARTUP_FINISHED>"
       
        2. **Test step**

            - SWS_SM_EXT_00077: Call for PrepareUpdate with the FunctionGroups DefaultFG and PlatformFG.
            - **Expected Results**

                * UpdateRequest receives an prepare update sesion with PlatformFG and DefaultFG FunctionGroup
                * PlatformFG is recognized as a protected FunctionGroup, since it belongs to the rejectUpdateFGList
                * The UpdateRequest plugin shall reject the PrepareUpdate request with the error STATUS_PREPARE_UPDATE_FAILED

        3. **Test step**

            - SWS_SM_EXT_00077: Call for VerifyUpdate with the FunctionGroups DefaultFG and PlatformFG.
            - **Expected Results**

                * UpdateRequest receives an prepare update sesion with PlatformFG and DefaultFG FunctionGroup
                * PlatformFG is recognized as a protected FunctionGroup, since it belongs to the rejectUpdateFGList
                * The UpdateRequest plugin shall reject the VerifyUpdate request with the error STATUS_VERIFY_UPDATE_FAILED
               
        4. **Test step**

            - SWS_SM_EXT_00077: Call for PrepareRollback with the FunctionGroups DefaultFG and PlatformFG.
            - **Expected Results**

                * UpdateRequest receives an prepare update sesion with PlatformFG and DefaultFG FunctionGroup
                * PlatformFG is recognized as a protected FunctionGroup, since it belongs to the rejectUpdateFGList
                * The UpdateRequest plugin shall reject the PrepareRollback request with the error STATUS_PREPARE_ROLLBACK_FAILED

        5. **Test step**

            - SWS_SM_EXT_00646: Requesting via the UCM mock process to stop the ongoing update session
            - **Expected Results**

                * the StopUpdateSession is accepted by the UpdateRequest plugin SWS_SM_EXT_00646
                * the update session is finalized

        6. **Test step**

            - Starting manually Controller StateMachineService Proxy process as self terminating process and request a Controller shutdown
            - **Expected Results**

                * the Controller performs the shutdown
                * MachineFG::Shutdown and MachineFG::ShutdownOS shall be reached. 
                * All processes started by the EXM daemon are terminated


   **Post Conditions**

    Terminate any still running process.