.. test_spec:: notify_clients_based_on_the_arxml_configuration
   :id: TS_BINARY_FG_STATE_CHANGE_BASED_ON_NETWORK_CONFIG
   :status: accepted
   :tests: SWS_SM_00302,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_NETWORK_STATE,
           SB_LIB_STM_PROJECT_PLUGIN_OSM_FSM,
           PUB_ARA_STM_NETWORKCURRENTSTATE,
           PUB_ARA_STM_NETWORKREQUESTEDTSTATE

           
   

   **Test Design**

     This test verifies that network state plugin will send an event that will trigger a function group state change based on the mapped configuration, if it receives a notification from ara::nm::proxy::NetworkStateProxy
      - Requirement based Test

   **Test Details**

      - Test setup

         Default QT setup
         rb_stm_network_state_mockapp is running
         

   **Test Execution**

      #. **Description**

            # Wait for STM to reach RUN state by waiting a second and checking trace.
            # Wait for rb_stm_network_state_mockapp to send an notification 

      #. **Expected Result**

            * NetworkState gets notified about a network state change to kFullCom and will request a FG state change with the mapped FG to networkHandle from the arxml configuration
            * <EV_NM_NOTIFY_NMH_STATE><DefaultFG;On> is broadcasted after the notification is received and processed