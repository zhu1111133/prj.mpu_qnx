.. test_spec:: RequestUpdateSession_StartupNotFinished_Rejected
   :id: TS_COMPONENT_SOTA_REQUESTUPDATESESSION_STARTUPNOTFINISHED_REJECTED
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST

   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine is starting up and UCM request an update
      | Expected result: request of UCM is rejected (because SMM did not yet finish startup)

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      end box

      group Test execution
      sota_CT -> ucmif: RequestUpdateSession
      ucmif -> ucmif: State != StartupCompleted
      sota_CT <- ucmif: STATUS_REJECTED
      end group


.. test_spec:: RequestUpdateSession_UpdateAllowedIfRejects_Rejected
   :id: TS_COMPONENT_SOTA_REQUESTUPDATESESSION_UPDATEALLOWEDIFREJECTS_FAILED
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SC_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE

   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM request an update
      | Expected result: request of UCM fails (because UpdateAllowed interface rejects it)

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      participant "UpdateAllowed-Interface" as update_allowed order 4
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      ucmif -> ucmif: State == StartupCompleted
      ucmif -> update_allowed: EV_EH_START_UPDATE
      ucmif <- update_allowed: EV_EH_START_UPDATE_NOK
      sota_CT <- ucmif: STATUS_START_UPDATE_FAILED
      end group


.. test_spec:: RequestUpdateSession_StartupFinished_Success
   :id: TS_COMPONENT_SOTA_REQUESTUPDATESESSION_STARTUPFINISHED_SUCCESS
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SC_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE

   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM request an update
      | Expected result: request of UCM succeeds

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      participant "UpdateAllowed-Interface" as update_allowed order 4
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      ucmif -> ucmif: State == StartupCompleted
      ucmif -> update_allowed: EV_EH_START_UPDATE
      ucmif <- update_allowed: EV_EH_START_UPDATE_OK
      ucmif -> smm: EV_EH_NOTIFY_UPDATE_SESSION_GRANTED
      ucmif <- smm: EV_EH_NOTIFY_UPDATE_SESSION_GRANTED_OK
      sota_CT <- ucmif: STATUS_SUCCESS
      end group


.. test_spec:: PrepareUpdate_UpdateNotActive_Rejected
   :id: TS_COMPONENT_SOTA_PREPAREUPDATE_UPDATENOTACTIVE_REJECTED
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST

    ..
        Add these links as soon as AR2311 requirements are added.
           SWS_SM_00635,
           SWS_SM_00206


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is not in update state and UCM request a PrepareUpdate
      | Expected result: request of UCM is rejected

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: PrepareUpdate({"FG1", "FG2"})
      ucmif -> ucmif: State != UpdateRunning
      sota_CT <- ucmif: STATUS_REJECTED
      end group


.. test_spec:: PrepareUpdate_OneFgDoesNotExist_Rejected
   :id: TS_COMPONENT_SOTA_PREPAREUPDATE_ONEFGDOESNOTEXIST_REJECTED
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST

    ..
        Add these links as soon as AR2311 requirements are added.
           SWS_SM_00635,
           SWS_SM_00206


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a PrepareUpdate with FG names of which one is not known.
      | Expected result: request of UCM is rejected

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: PrepareUpdate({"FG1", "FG2", "this-fg-does-not-exist"})
      ucmif -> smm: EV_EH_PREPARE_UPDATE
      note right of smm: Not all given FGs exist.
      ucmif <- smm: EV_EH_PREPARE_UPDATE_FAILURE
      sota_CT <- ucmif: STATUS_REJECTED
      end group


.. test_spec:: PrepareUpdate_SomeFGsOfAgent02_Success
   :id: TS_COMPONENT_SOTA_PREPAREUPDATE_SOMEFGSOFAGENT02_SUCCESS
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST

    ..
        Add these links as soon as AR2311 requirements are added.
           SWS_SM_00636,
           SWS_SM_00206


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a PrepareUpdate
      | Expected result: request of UCM is performed successfully. Agent_02 is not running afterwards.

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: PrepareUpdate({"FG1", "FG2", "this-fg-does-not-exist"})
      ucmif -> smm: EV_EH_PREPARE_UPDATE
      note right of smm: 1. Perform action items of Agent_02 states defined as PrepareUpdate.\n2. Stop Agent_02
      sota_CT <- ucmif: STATUS_SUCCESS
      end group


.. test_spec:: PrepareUpdate_SomeFGsOfAgent02_StateChangeForFG1fails_Failure
   :id: TS_COMPONENT_SOTA_PREPAREUPDATE_SOMEFGSOFAGENT02_STATECHANGEFORFG1FAILS_FAILURE
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST

    ..
        Add these links as soon as AR2311 requirements are added.
           SWS_SM_00206


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a PrepareUpdate but the state change for one of the FGs fails.
      | Expected result: request of UCM fails. Agent_02 is still running afterwards.

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      participant "FunctionGroupManager" as fgm order 4
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: PrepareUpdate({"FG1", "FG2", "this-fg-does-not-exist"})
      ucmif -> smm: EV_EH_PREPARE_UPDATE
      note right of smm: 1. Perform action items of Agent_02 states defined as PrepareUpdate.
      smm -> fgm: EV_EH_SET_FG_STATE, "FG1"
      smm <- fgm: EV_FGM_SET_FG_STATE_FAIL, "FG1"
      sota_CT <- ucmif: STATUS_PREPARE_UPDATE_FAILED
      end group


.. test_spec:: PrepareUpdate_SomeFGsOfAgent02_Agent02IsOffInitially_Success
   :id: TS_COMPONENT_SOTA_PREPAREUPDATE_SOMEFGSOFAGENT02_AGENT02ISOFFINITIALLY_SUCCESS
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST

    ..
        Add these links as soon as AR2311 requirements are added.
           SWS_SM_00645,
           SWS_SM_00206


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a PrepareUpdate of an agent which is not started initially.
      | Expected result: request of UCM is performed successfully. Agent_02 is not running afterwards.

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: PrepareUpdate({"FG1", "FG2", "this-fg-does-not-exist"})
      ucmif -> smm: EV_EH_PREPARE_UPDATE
      note right of smm: 1. Perform action items of Agent_02 states defined as PrepareUpdate.
      sota_CT <- ucmif: STATUS_SUCCESS
      end group


.. test_spec:: PrepareRollback_UpdateNotActive_Rejected
   :id: TS_COMPONENT_SOTA_PREPAREROLLBACK_UPDATENOTACTIVE_REJECTED
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST

    ..
        Add these links as soon as AR2311 requirements are added.
           SWS_SM_00208


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is not in update state and UCM request a PrepareRollback
      | Expected result: request of UCM is rejected

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: PrepareRollback({"FG1", "FG2"})
      ucmif -> ucmif: State != UpdateRunning
      sota_CT <- ucmif: STATUS_REJECTED
      end group


.. test_spec:: PrepareRollback_OneFgDoesNotExist_Rejected
   :id: TS_COMPONENT_SOTA_PREPAREROLLBACK_ONEFGDOESNOTEXIST_REJECTED
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST

    ..
        Add these links as soon as AR2311 requirements are added.
           SWS_SM_00208


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a PrepareRollback with FG names of which one is not known.
      | Expected result: request of UCM is rejected

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: PrepareRollback({"FG1", "FG2", "this-fg-does-not-exist"})
      ucmif -> smm: EV_EH_PREPARE_UPDATE
      note right of smm: Not all given FGs exist.
      ucmif <- smm: EV_EH_PREPARE_UPDATE_FAILURE
      sota_CT <- ucmif: STATUS_REJECTED
      end group


.. test_spec:: PrepareRollback_SomeFGsOfAgent02_Success
   :id: TS_COMPONENT_SOTA_PREPAREROLLBACK_SOMEFGSOFAGENT02_SUCCESS
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST

    ..
        Add these links as soon as AR2311 requirements are added.
           SWS_SM_00208


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a PrepareRollback
      | Expected result: request of UCM is performed successfully. Agent_02 is not running afterwards.

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: PrepareRollback({"FG1", "FG2", "this-fg-does-not-exist"})
      ucmif -> smm: EV_EH_PREPARE_UPDATE
      note right of smm: 1. Perform action items of Agent_02 states defined as PrepareRollback.\n2. Stop Agent_02
      sota_CT <- ucmif: STATUS_SUCCESS
      end group


.. test_spec:: PrepareRollback_SomeFGsOfAgent02_StateChangeForFG1fails_Failure
   :id: TS_COMPONENT_SOTA_PREPAREROLLBACK_SOMEFGSOFAGENT02_STATECHANGEFORFG1FAILS_FAILURE
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST

    ..
        Add these links as soon as AR2311 requirements are added.
           SWS_SM_00644,
           SWS_SM_00208


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a PrepareRollback but the state change for one of the FGs fails.
      | Expected result: request of UCM is performed successfully. Agent_02 is not running afterwards.

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      participant "FunctionGroupManager" as fgm order 4
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: PrepareRollback({"FG1", "FG2", "this-fg-does-not-exist"})
      ucmif -> smm: EV_EH_PREPARE_UPDATE
      note right of smm: 1. Perform action items of Agent_02 states defined as PrepareRollback.
      smm -> fgm: EV_EH_SET_FG_STATE, "FG1"
      smm <- fgm: EV_FGM_SET_FG_STATE_FAIL, "FG1"
      sota_CT <- ucmif: STATUS_PREPARE_ROLLBACK_FAILED
      end group


.. test_spec:: PrepareRollback_SomeFGsOfAgent02_Agent02IsOffInitially_Success
   :id: TS_COMPONENT_SOTA_PREPAREROLLBACK_SOMEFGSOFAGENT02_AGENT02ISOFFINITIALLY_SUCCESS
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST

    ..
        Add these links as soon as AR2311 requirements are added.
           SWS_SM_00208


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a PrepareRollback of an agent which is not started initially.
      | Expected result: request of UCM is performed successfully. Agent_02 is not running afterwards.

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: PrepareRollback({"FG1", "FG2", "this-fg-does-not-exist"})
      ucmif -> smm: EV_EH_PREPARE_UPDATE
      note right of smm: 1. Perform action items of Agent_02 states defined as PrepareRollback.
      sota_CT <- ucmif: STATUS_SUCCESS
      end group


.. test_spec:: VerifyUpdate_UpdateNotActive_Rejected
   :id: TS_COMPONENT_SOTA_VERIFYUPDATE_UPDATENOTACTIVE_REJECTED
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00207


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is not in update state and UCM request a VerifyUpdate
      | Expected result: request of UCM is rejected

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: VerifyUpdate({"FG1", "FG2"})
      ucmif -> ucmif: State != UpdateRunning
      sota_CT <- ucmif: STATUS_REJECTED
      end group



.. test_spec:: VerifyUpdate_OneFgIsInRejectedList_Rejected
   :id: TS_COMPONENT_SOTA_VERIFYUPDATE_ONEFGISINREJECTEDLIST_REJECTED
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00207


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a VerifyUpdate.
      | One of the requested FGs is in the rejected FG list though.
      | Expected result: request of UCM is rejected

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: VerifyUpdate({"FG1", "MachineFG"})
      ucmif -> ucmif: "MachineFG" is in the list of rejected FGs.
      sota_CT <- ucmif: STATUS_REJECTED
      end group


.. test_spec:: VerifyUpdate_OneFgDoesNotExist_Rejected
   :id: TS_COMPONENT_SOTA_VERIFYUPDATE_ONEFGDOESNOTEXIST_REJECTED
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00207


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a VerifyUpdate with FG names of which one is not known.
      | Expected result: request of UCM is rejected

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: VerifyUpdate({"FG1", "FG2", "this-fg-does-not-exist"})
      ucmif -> smm: EV_EH_VERIFY_UPDATE
      note right of smm: Not all given FGs exist.
      ucmif <- smm: EV_EH_VERIFY_UPDATE_FAILURE
      sota_CT <- ucmif: STATUS_VERIFY_UPDATE_FAILED
      end group


.. test_spec:: VerifyUpdate_ReloadEcuCfgFails_Failure
   :id: TS_COMPONENT_SOTA_VERIFYUPDATE_RELOARDECUCFGFAILS_FAILURE
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00207


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a VerifyUpdate. 
      | The config reload during VerifyUpdate fails.
      | Expected result: request of UCM is failed

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: VerifyUpdate({"FG1", "FG2", "this-fg-does-not-exist"})
      note right of ucmif: reload configuration fails
      sota_CT <- ucmif: STATUS_VERIFY_UPDATE_FAILED
      end group


.. test_spec:: VerifyUpdate_SomeFGsOfAgent02_StateChangeForFG1fails_Failure
   :id: TS_COMPONENT_SOTA_VERIFYUPDATE_SOMEFGSOFAGENT02_STATECHANGEFORFG1FAILS_FAILURE
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00207


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a VerifyUpdate. 
      | The state transition of one of the affected function groups fails.
      | Expected result: request of UCM is failed

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: VerifyUpdate({"FG1", "FG2", "this-fg-does-not-exist"})
      ucmif -> smm: EV_EH_VERIFY_UPDATE
      note right of smm: State change failed for FG1
      ucmif <- smm: EV_EH_VERIFY_UPDATE_FAILURE
      sota_CT <- ucmif: STATUS_VERIFY_UPDATE_FAILED
      end group


.. test_spec:: VerifyUpdate_SomeFGsOfAgent02_StartInterfaceForAgent02Fails_Failure
   :id: TS_COMPONENT_SOTA_VERIFYUPDATE_SOMEFGSOFAGENT02_STARTINTERFACEFORAGENT02FAILS_FAILURE
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00207


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a VerifyUpdate. 
      | Starting the interface for Agent_02 fails.
      | Expected result: request of UCM is failed

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: VerifyUpdate({"FG1", "FG2", "this-fg-does-not-exist"})
      ucmif -> smm: EV_EH_VERIFY_UPDATE
      note right of smm: Activating interface of Agent_02 fails.
      ucmif <- smm: EV_EH_VERIFY_UPDATE_FAILURE
      sota_CT <- ucmif: STATUS_VERIFY_UPDATE_FAILED
      end group


.. test_spec:: VerifyUpdate_SomeFGsOfAgent02_Success
   :id: TS_COMPONENT_SOTA_VERIFYUPDATE_SOMEFGSOFAGENT02_SUCCESS
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00207


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a VerifyUpdate. 
      | Expected result: request of UCM is successful

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: VerifyUpdate({"FG1", "FG2", "this-fg-does-not-exist"})
      ucmif -> smm: EV_EH_VERIFY_UPDATE
      ucmif <- smm: EV_EH_VERIFY_UPDATE_SUCCESS
      sota_CT <- ucmif: STATUS_SUCCESS
      end group


.. test_spec:: StopUpdateSession_UpdateNotActive_Rejected
   :id: TS_COMPONENT_SOTA_STOPUPDATESESSION_UPDATENOTACTIVE_REJECTED
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00205


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is not yet in update state and UCM request a StopUpdateSession. 
      | Expected result: request of UCM is rejected

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: StopUpdateSession
      sota_CT <- ucmif: STATUS_REJECTED
      end group


.. test_spec:: StopUpdateSession_UpdateActive_Success
   :id: TS_COMPONENT_SOTA_STOPUPDATESESSION_UPDATEACTIVE_SUCCESS
   :status: accepted
   :tags: test_req_based, test_interface, test_equi_class
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00205


   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is in update state and UCM request a StopUpdateSession. 
      | Expected result: request of UCM is successful

   **Test Details**

   .. uml::

      box "STM"
      participant sota_CT order 1
      participant "UpdateRequest-Interface" as ucmif order 2
      participant StateMachineManager as smm order 3
      end box

      group Test execution
      ucmif <- smm: EV_SMM_SM_STARTUP_FINISHED
      sota_CT -> ucmif: RequestUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      sota_CT -> ucmif: StopUpdateSession
      sota_CT <- ucmif: STATUS_SUCCESS
      end group


.. test_spec:: ResetMachine_UpdateNotActive_Rejected
   :id: TS_COMPONENT_SOTA_RESETMACHINE_UPDATENOTACTIVE_REJECTED
   :status: accepted
   :tags: test_equi_class, test_interface
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00202

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely and UCM is not yet in update state and UCM request a ResetMachine. 
      | Expected result: request of UCM is rejected

   **Test Steps**

   1. **Test step**
      - SMM and UpdateRequest are started. Persistency mock returns update_session equals to false 
      - **Expected Results**

         - SMM starts Controller transition to state marked as InitialMode, which is S_Startup
         - Controller reaches state S_Startup as InitialMode state and is set to initialized
         - UpdateRequest plugin is also initialized

   2. **Test step**
      - Mocking ResetMachine incoming call
      - **Expected Results**

         - UpdateRequest plugin rejects the call.

   
.. test_spec:: ResetMachine_UpdateActive_Success
   :id: TS_COMPONENT_SOTA_RESETMACHINE_UPDATENOTACTIVE_SUCCESS
   :status: accepted
   :tags: test_equi_class, test_interface
   :tests: SC_STM_EH,
           SC_STM_SMM,
           SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
           SWS_SM_00202

   **Test Environment**

      **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!

   **Test Design**

      | This tests checks interaction of UpdateRequest interface with StateMachineManager (SMM) under certain conditions
      | Machine has started up completely in update session mode and UCM requests ResetMachine. 
      | Expected result: request of UCM is accepted

   **Test Steps**

   1. **Test step**
      - SMM and UpdateRequest are started. Persistency mock returns update_session equals to true 
      - **Expected Results**

         - SMM starts Controller transition to state marked as ContinueUpdate, which is S_Startup
         - Controller reaches state S_Startup as ContinueUpdate state and is set to initialized
         - UpdateRequest plugin is also initialized in update session mode

   2. **Test step**
      - Mocking ResetMachine incoming call
      - **Expected Results**

         - UpdateRequest plugin accepts the call