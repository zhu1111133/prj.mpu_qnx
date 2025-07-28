.. test_spec:: validate_mappings_from_networkhandle_to_instanceid
   :id: TS_BINARY_NETWORK_HANDLE_TO_INSTANCE_ID_MAPPING
   :status: accepted
   :tests: SWS_SM_EXT_00049,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_NETWORK_STATE,
           SB_LIB_STM_PROJECT_PLUGIN_OSM_FSM

   

   **Test Design**
      
      This test verifies that the parsed configuration matches the ARXML modelled configuration and also verifies that no error logs are thrown during this proccess
      Used Methods to determine the test content:
      - Requirement based Test


   **Test Details**

      - Test setup

      .. literalinclude:: /tests/Readme.md

   **Test Execution**

      #. **Description**

            # Wait for STM to reach RUN state by waiting a second and checking trace.

      #. **Expected Result**

            * Parsed elements match ARXML modelled configuration
            * All parsed instances are stored inside the internal container
            * No error logs are thrown