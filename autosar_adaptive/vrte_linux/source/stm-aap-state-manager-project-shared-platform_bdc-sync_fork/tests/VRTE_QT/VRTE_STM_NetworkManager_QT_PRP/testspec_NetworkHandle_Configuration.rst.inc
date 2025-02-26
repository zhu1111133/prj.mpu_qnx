.. test_spec:: verify_networkhandle_informations_and_notify_for_the_changes_trigger_network_handle_change_when_function_group_state_is_changed
   :id: TS_BINARY_NETWORK_HANDLE_CONFIGURATION
   :status: accepted
   :tests: SWS_SM_00300, SWS_SM_00303, SWS_SM_91004,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_NETWORK_STATE,
           SB_LIB_STM_PROJECT_PLUGIN_OSM_FSM

  

   **Test Design**

     This test verifies that NetworkHandle Configuration gets informations about the NetworkHandles and the associated FunctionGroup States and responds to changes done to them.
     When a Function Group is mapped to a Network Handle, if the Function Group State is changed, the Network Handle's value will be changed too.
      - Requirement based Test

   **Test Details**

      - Test setup

         Default QT setup
         rb_stm_network_state_mockapp is running
         

   **Test Execution**

      #. **Description**

            # Wait for STM to reach RUN state by waiting a second and checking trace.
            # Trigger DefaultFG state changes via ExampleApp

      #. **Expected Result**

            * DefaultFG has been set to Off.
            * NetworkState gets notified of the change and DefaultFG's network handle is set to kNoCom.
            * DefaultFG has been set to On.
            * NetworkState gets notified of the change and DefaultFG's network handle is set to kFullCom.