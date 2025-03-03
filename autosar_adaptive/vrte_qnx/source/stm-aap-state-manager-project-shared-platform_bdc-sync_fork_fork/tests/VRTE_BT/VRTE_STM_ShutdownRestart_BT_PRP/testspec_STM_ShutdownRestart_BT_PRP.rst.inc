
.. test_spec:: request_shutdown
   :id: TS_BINARY_SHUTDOWN_RESTART
   :status: accepted
   :tags: test_req_based
   :tests: SB_EXE_STM,
           SWS_SM_91001,
           SWS_SM_91007

**Test Design**

      | This test checks if shutdown requests successfully performed
      | StateManagement is up and running and  a shutdown of the Machine is requested
      | Expected result: StateManagement sets all FunctionGroups to Off State and afterwards MachineFG to shutdown/shutdownOS state

   **Test Details**

   .. uml::

      box StateManagement #LightBlue
      participant STM order 1
      participant MachineFG_TriggerInOut_IF order 3
      end box
      participant ExM

      STM -[#Black]> STM: 'StartupFinished Reached'

      group Test execution
      MachineFG_TriggerInOut_IF -[#Black]> STM: MachineFG shutdown
      STM -[#Black]> MachineFG_TriggerInOut_IF: okay
      ExM -[#Black]> STM: SIGTERM
      end group   

.. test_spec:: request_restart
   :id: TS_BINARY_RESTART
   :status: accepted
   :tags: test_req_based
   :tests: SB_EXE_STM,
           SWS_SM_91001,
           SWS_SM_91007

**Test Design**

      | This test checks if restart requests successfully performed
      | StateManagement is up and running and  a restart of the Machine is requested
      | Expected result: StateManagement sets all FunctionGroups to Off State and afterwards MachineFG to restart/restartOS state

   **Test Details**

   .. uml::

      box StateManagement #LightBlue
      participant STM order 1
      participant MachineFG_TriggerInOut_IF order 3
      end box
      participant ExM

      STM -[#Black]> STM: 'StartupFinished Reached'

      group Test execution
      MachineFG_TriggerInOut_IF -[#Black]> STM: MachineFG restart
      STM -[#Black]> MachineFG_TriggerInOut_IF: okay
      ExM -[#Black]> STM: SIGTERM
      end group   


   