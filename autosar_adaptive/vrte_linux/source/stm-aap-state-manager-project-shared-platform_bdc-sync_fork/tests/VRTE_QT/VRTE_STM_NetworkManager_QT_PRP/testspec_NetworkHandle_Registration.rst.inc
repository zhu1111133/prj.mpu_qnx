.. test_spec:: validate_that_stm_is_sending_a_subscribe_method_after_it_was_found_a_networkhandle
   :id: TS_BINARY_NETWORK_HANDLE_REGISTRATION
   :status: accepted
   :tests: SWS_SM_00301,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_NETWORK_STATE,
           SB_LIB_STM_PROJECT_PLUGIN_OSM_FSM


   **Test Design**
      
      This test verifies that the subscribe service is call with founded NetworkHandle and also verifies that no error logs are thrown during this proccess
      Used Methods to determine the test content:
      - Requirement based Test


   **Test Details**

      - Test setup

         Default QT setup
		   rb_stm_network_state_mockapp is running

   **Test Execution**

      #. **Description**

            # Wait for STM to reach RUN state by waiting a second and checking trace.

      #. **Expected Result**

            * Network Handle is found and subscribed
            * No error logs are thrown