.. test_spec:: FGM_FunctionGroupList_isEmpty
   :id: TS_COMPONENT_CONFIGMANAGER_FGLIST_EMPTY
   :status: accepted
   :tags: test_req_based, test_equi_class, test_boundary
   :tests: SC_STM_ECUCFG,
           SWS_SM_00001,
           SC_STM_DAEMON

   **Test Design**

      | This test cover retrieving of configuration element and evaluation of received elements
      |  Expected result: No FunctionGroups are received from config, thus no FunctionGroup StateMachine is started 

   **Test Details**

   .. uml::

      box StateManagement #LightBlue
      participant ConfigManager_CT as CT order 1
      participant ConfigManagerMock as CFG order 2
      participant FGM order 3
      participant EH order 4
      end box
      participant MockExtIf as ExtIf order 5


      group Test execution
      FGM -[#Black]> CFG : getFGDataInfoList()
      CFG --[#Black]> FGM : List of configured function groups
      CT -[#Black]> FGM : Get list of function groups
      CT -[#Black]> CT : Verify list of function groups got from config is empty
      end group

.. test_spec:: FGM_FunctionGroupList_isNotEmpty
   :id: TS_COMPONENT_CONFIGMANAGER_FGLIST_NOT_EMPTY
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_ECUCFG,
           SWS_SM_00001

   **Test Design**

      | This test cover retrieving of configuration element and evaluation of received elements
      |  Expected result: FunctionGroups are received from config, thus corresponding FunctionGroup StateMachines are started 

   **Test Details**

   .. uml::

      box StateManagement #LightBlue
      participant ConfigManager_CT as CT order 1
      participant ConfigManagerMock as CFG order 2
      participant FGM order 3
      participant EH order 4
      end box
      participant MockExtIf as ExtIf order 5


      group Test execution
      FGM -[#Black]> CFG : getFGDataInfoList()
      CFG --[#Black]> FGM : List of configured function groups
      CT -[#Black]> FGM : Get list of function groups
      CT -[#Black]> CT : Verify list of function groups got from config is NOT empty
      end group


