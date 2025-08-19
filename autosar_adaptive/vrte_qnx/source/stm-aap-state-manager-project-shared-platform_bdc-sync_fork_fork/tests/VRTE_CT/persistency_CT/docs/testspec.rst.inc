.. test_spec:: StartUpOrderVerification/0
   :id: TS_COMPONENT_PERSISTENCY_STARTUPORDERVERIFICATION_0
   :status: accepted
   :tags: test_req_based, test_equi_class
   :tests: SC_STM_PH,
           SC_STM_ECUCFG,
           SWS_SM_EXT_00004,
           SWS_SM_EXT_00007


   **Test Design**

      | This test checks behaviour of StartupManager, depending on peristed values
      | StateManagement is starting up, persistency does return no storage and sets FunctionGroup PlatformFG to state On
      | Expected result: No storage for update session is found, thus only PlatformFG is set to On state

   **Test Details**

   .. uml::

      participant "ExtIf" order 1
      box StateManagement #LightBlue
      participant Persistency_CT order 2
      participant SM order 3
      participant PersistencyMock order 4
      participant FGM order 5
      participant EH order 6
      end box
 
      group Test execution
      Persistency_CT -[#Black]> EH : run()
      Persistency_CT -[#Black]> ExtIf : registerAtEH()
      Persistency_CT -[#Black]> PersistencyMock : Setting return of readFromFile()
      note right
      return: false
      persisted data: "true"
      end note

      SM -[#Black]> SM : configureStartupFG()
      SM -[#Black]> PersistencyMock : readFromFile() with key "update_session"
      PersistencyMock -[#Black]> SM : persisted data = "true" and return false
      SM -> SM: addToFGDatabase() ["PlatformFG": "on"]
      Persistency_CT -[#Black]> EH : registerClient()
      Persistency_CT -[#Black]> SM : run()
      SM -[#Black]> EH : EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT
      EH -[#Black]> FGM : EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT
      FGM -[#Black]> EH : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS
      EH -[#Black]> SM : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS
      SM -[#Black]> SM : machineStateStartupReached()
      SM -[#Black]> SM : activateFG() ["PlatformFG": "on"]
      SM -[#Black]> EH : EV_EH_SET_FG_STATE
      Persistency_CT -[#Black]> ExtIf : waitForResponse
      note right
      Set expected event/data based on persisted information
      Expected event: EV_EH_SET_FG_STATE
      data:["PlatformFG":"on"]
      end note
      EH -[#Black]> ExtIf : acceptEventFromEh
      note right
      event/data received:
      event:EV_EH_SET_FG_STATE
      data:["PlatformFG":"on"]
      Compare received event/data with
      what expected to decide response
      end note
      ExtIf -[#Black]> Persistency_CT : response
      Persistency_CT -[#Black]> Persistency_CT : EXPECT_TRUE(response)
      end group


.. test_spec:: StartUpOrderVerification/1
   :id: TS_COMPONENT_PERSISTENCY_STARTUPORDERVERIFICATION_1
   :status: accepted
   :tags: test_req_based, test_equi_class
   :tests: SC_STM_PH,
           SC_STM_ECUCFG,
           SWS_SM_EXT_00004,
           SWS_SM_EXT_00007


   **Test Design**

      | This test checks behaviour of StartupManager, depending on peristed values
      | StateManagement is starting up, persistency does return update session active and sets FunctionGroup PlatformFG to state On
      | Expected result: Update session active is found, thus only PlatformFG is set to On state

   **Test Details**

   .. uml::

      participant "ExtIf" order 1
      box StateManagement #LightBlue
      participant Persistency_CT order 2
      participant SM order 3
      participant PersistencyMock order 4
      participant FGM order 5
      participant EH order 6
      end box

      group Test execution
      Persistency_CT -[#Black]> EH : run()
      Persistency_CT -[#Black]> ExtIf : registerAtEH()
      Persistency_CT -[#Black]> PersistencyMock : Setting return of readFromFile()
      note right
      return: true
      persisted data: "true"
      end note

      SM -[#Black]> SM : configureStartupFG()
      SM -[#Black]> PersistencyMock : readFromFile() with key "update_session"
      PersistencyMock -[#Black]> SM : persisted data = "true" and return = true
      SM -> SM: addToFGDatabase() ["PlatformFG": "on"]
      Persistency_CT -[#Black]> EH : registerClient()
      Persistency_CT -[#Black]> SM : run()
      SM -[#Black]> EH : EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT
      EH -[#Black]> FGM : EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT
      FGM -[#Black]> EH : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS
      EH -[#Black]> SM : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS
      SM -[#Black]> SM : machineStateStartupReached()
      SM -[#Black]> SM : activateFG() ["PlatformFG": "on"]
      SM -[#Black]> EH : EV_EH_SET_FG_STATE
      Persistency_CT -[#Black]> ExtIf : waitForResponse
      note right
      Set expected event/data based on persisted information
      Expected event: EV_EH_SET_FG_STATE
      data:["PlatformFG":"on"]
      end note
      EH -[#Black]> ExtIf : acceptEventFromEh
      note right
      event/data received:
      event:EV_EH_SET_FG_STATE
      data:["PlatformFG":"on"]
      Compare received event/data with
      what expected to decide response
      end note
      ExtIf -[#Black]> Persistency_CT : response
      Persistency_CT -[#Black]> Persistency_CT : EXPECT_TRUE(response)
      end group


.. test_spec:: StartUpOrderVerification/2
   :id: TS_COMPONENT_PERSISTENCY_STARTUPORDERVERIFICATION_2
   :status: accepted
   :tags: test_req_based, test_equi_class
   :tests: SC_STM_PH,
           SC_STM_ECUCFG,
           SWS_SM_EXT_00004,
           SWS_SM_EXT_00007


   **Test Design**

      | This test checks behaviour of StartupManager, depending on peristed values
      | StateManagement is starting up, persistency does return no storage and sets FunctionGroup PlatformFG to state On
      | Expected result: No storage for update session is found, thus only PlatformFG is set to On state

   **Test Details**

   .. uml::

      participant "ExtIf" order 1
      box StateManagement #LightBlue
      participant Persistency_CT order 2
      participant SM order 3
      participant PersistencyMock order 4
      participant FGM order 5
      participant EH order 6
      end box

      group Test execution
      Persistency_CT -[#Black]> EH : run()
      Persistency_CT -[#Black]> ExtIf : registerAtEH()
      Persistency_CT -[#Black]> PersistencyMock : Setting return of readFromFile()
      note right
      return: true
      persisted data: "wrong"
      end note

      SM -[#Black]> SM : configureStartupFG()
      SM -[#Black]> PersistencyMock : readFromFile() with key "update_session"
      PersistencyMock -[#Black]> SM : persisted data = "wrong" and return = "true"
      SM -> SM: addToFGDatabase() ["PlatformFG": "on", "DefaultFG": "on"]
      Persistency_CT -[#Black]> EH : registerClient()
      Persistency_CT -[#Black]> SM : run()
      SM -[#Black]> EH : EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT
      EH -[#Black]> FGM : EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT
      FGM -[#Black]> EH : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS
      EH -[#Black]> SM : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS
      SM -[#Black]> SM : machineStateStartupReached()
      SM -[#Black]> SM : activateFG() ["PlatformFG": "on", "DefaultFG": "on"]
      SM -[#Black]> EH : EV_EH_SET_FG_STATE
      Persistency_CT -[#Black]> ExtIf : waitForResponse
      note right
      Set expected event/data based on persisted information
      Expected event: EV_EH_SET_FG_STATE
      data:["PlatformFG":"on", "DefaultFG;On"]
      end note
      EH -[#Black]> ExtIf : acceptEventFromEh
      note right
      event/data received:
      event:EV_EH_SET_FG_STATE
      data:["PlatformFG":"on", "DefaultFG;On"]
      Compare received event/data with
      what expected to decide response
      end note
      ExtIf -[#Black]> Persistency_CT : response
      Persistency_CT -[#Black]> Persistency_CT : EXPECT_TRUE(response)
      end group


.. test_spec:: StartUpOrderVerification/3
   :id: TS_COMPONENT_PERSISTENCY_STARTUPORDERVERIFICATION_3
   :status: accepted
   :tags: test_req_based, test_equi_class
   :tests: SC_STM_PH,
           SC_STM_ECUCFG,
           SWS_SM_EXT_00004,
           SWS_SM_EXT_00007


   **Test Design**

      | This test checks behaviour of StartupManager, depending on peristed values
      | StateManagement is starting up, persistency does return no storage and sets FunctionGroup PlatformFG to state On
      | Expected result: No storage for update session is found, thus only PlatformFG is set to On state

   **Test Details**

   .. uml::

      participant "ExtIf" order 1
      box StateManagement #LightBlue
      participant Persistency_CT order 2
      participant SM order 3
      participant PersistencyMock order 4
      participant FGM order 5
      participant EH order 6
      end box

      group Test execution
      Persistency_CT -[#Black]> EH : run()
      Persistency_CT -[#Black]> ExtIf : registerAtEH()
      Persistency_CT -[#Black]> PersistencyMock : Setting return of readFromFile()
      note right
      return: false
      persisted data: ""
      end note

      SM -[#Black]> SM : configureStartupFG()
      SM -[#Black]> PersistencyMock : readFromFile() with key "update_session"
      PersistencyMock -[#Black]> SM : persisted data = "" and return false
      SM -> SM: addToFGDatabase() ["PlatformFG": "on", "DefaultFG": "on"]
      Persistency_CT -[#Black]> EH : registerClient()
      Persistency_CT -[#Black]> SM : run()
      SM -[#Black]> EH : EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT
      EH -[#Black]> FGM : EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT
      FGM -[#Black]> EH : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS
      EH -[#Black]> SM : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS
      SM -[#Black]> SM : machineStateStartupReached()
      SM -[#Black]> SM : activateFG() ["PlatformFG": "on", "DefaultFG": "on"]
      SM -[#Black]> EH : EV_EH_SET_FG_STATE
      Persistency_CT -[#Black]> ExtIf : waitForResponse
      note right
      Set expected event/data based on persisted information
      Expected event: EV_EH_SET_FG_STATE
      data:["PlatformFG":"on", "DefaultFG;On"]
      end note
      EH -[#Black]> ExtIf : acceptEventFromEh
      note right
      event/data received:
      event:EV_EH_SET_FG_STATE
      data:["PlatformFG":"on", "DefaultFG;On"]
      Compare received event/data with
      what expected to decide response
      end note
      ExtIf -[#Black]> Persistency_CT : response
      Persistency_CT -[#Black]> Persistency_CT : EXPECT_TRUE(response)
      end group


.. test_spec:: StartUpOrderVerification/4
   :id: TS_COMPONENT_PERSISTENCY_STARTUPORDERVERIFICATION_4
   :status: accepted
   :tags: test_req_based, test_equi_class
   :tests: SC_STM_PH,
           SC_STM_ECUCFG,
           SWS_SM_EXT_00004,
           SWS_SM_EXT_00007


   **Test Design**

      | This test checks behaviour of StartupManager, depending on peristed values
      | StateManagement is starting up, persistency does return no storage 
      | Expected result: No active update session is found, thus only PlatformFG and DefaultFG is set to On state

   **Test Details**

   .. uml::

      participant "ExtIf" order 1
      box StateManagement #LightBlue
      participant Persistency_CT order 2
      participant SM order 3
      participant PersistencyMock order 4
      participant FGM order 5
      participant EH order 6
      end box
      group Test execution
      Persistency_CT -[#Black]> EH : run()
      Persistency_CT -[#Black]> ExtIf : registerAtEH()
      Persistency_CT -[#Black]> PersistencyMock : Setting return of readFromFile()
      note right
      return: false
      persisted data: "false"
      end note

      SM -[#Black]> SM : configureStartupFG()
      SM -[#Black]> PersistencyMock : readFromFile() with key "update_session"
      PersistencyMock -[#Black]> SM : persisted data = "false" and return false
      SM -> SM: addToFGDatabase() ["PlatformFG": "on", "DefaultFG": "on"]
      Persistency_CT -[#Black]> EH : registerClient()
      Persistency_CT -[#Black]> SM : run()
      SM -[#Black]> EH : EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT
      EH -[#Black]> FGM : EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT
      FGM -[#Black]> EH : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS
      EH -[#Black]> SM : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS
      SM -[#Black]> SM : machineStateStartupReached()
      SM -[#Black]> SM : activateFG() ["PlatformFG": "on", "DefaultFG": "on"]
      SM -[#Black]> EH : EV_EH_SET_FG_STATE
      Persistency_CT -[#Black]> ExtIf : waitForResponse
      note right
      Set expected event/data based on persisted information
      Expected event: EV_EH_SET_FG_STATE
      data:["PlatformFG":"on", "DefaultFG;On"]
      end note
      EH -[#Black]> ExtIf : acceptEventFromEh
      note right
      event/data received:
      event:EV_EH_SET_FG_STATE
      data:["PlatformFG":"on", "DefaultFG;On"]
      Compare received event/data with
      what expected to decide response
      end note
      ExtIf -[#Black]> Persistency_CT : response
      Persistency_CT -[#Black]> Persistency_CT : EXPECT_TRUE(response)
      end group


.. test_spec:: StartUpOrderVerification/5
   :id: TS_COMPONENT_PERSISTENCY_STARTUPORDERVERIFICATION_5
   :status: accepted
   :tags: test_req_based, test_equi_class
   :tests: SC_STM_PH,
           SC_STM_ECUCFG,
           SWS_SM_EXT_00004,
           SWS_SM_EXT_00007


   **Test Design**

      | This test checks behaviour of StartupManager, depending on peristed values
      | StateManagement is starting up, persistency does return non active update session 
      | Expected result: No active update session is found, thus only PlatformFG and DefaultFG is set to On state

   **Test Details**

   .. uml::

      participant "ExtIf" order 1
      box StateManagement #LightBlue
      participant Persistency_CT order 2
      participant SM order 3
      participant PersistencyMock order 4
      participant FGM order 5
      participant EH order 6
      end box

      group Test execution
      Persistency_CT -[#Black]> EH : run()
      Persistency_CT -[#Black]> ExtIf : registerAtEH()
      Persistency_CT -[#Black]> PersistencyMock : Setting return of readFromFile()
      note right
      return: true
      persisted data: "false"
      end note

      SM -[#Black]> SM : configureStartupFG()
      SM -[#Black]> PersistencyMock : readFromFile() with key "update_session"
      PersistencyMock -[#Black]> SM : persisted data = "false" and return true
      SM -> SM: addToFGDatabase() ["PlatformFG": "on", "DefaultFG": "on"]
      Persistency_CT -[#Black]> EH : registerClient()
      Persistency_CT -[#Black]> SM : run()
      SM -[#Black]> EH : EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT
      EH -[#Black]> FGM : EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT
      FGM -[#Black]> EH : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS
      EH -[#Black]> SM : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS
      SM -[#Black]> SM : machineStateStartupReached()
      SM -[#Black]> SM : activateFG() ["PlatformFG": "on", "DefaultFG": "on"]
      SM -[#Black]> EH : EV_EH_SET_FG_STATE
      Persistency_CT -[#Black]> ExtIf : waitForResponse
      note right
      Set expected event/data based on persisted information
      Expected event: EV_EH_SET_FG_STATE
      data:["PlatformFG":"on", "DefaultFG;On"]
      end note
      EH -[#Black]> ExtIf : acceptEventFromEh
      note right
      event/data received:
      event:EV_EH_SET_FG_STATE
      data:["PlatformFG":"on", "DefaultFG;On"]
      Compare received event/data with
      what expected to decide response
      end note
      ExtIf -[#Black]> Persistency_CT : response
      Persistency_CT -[#Black]> Persistency_CT : EXPECT_TRUE(response)
      end group


 