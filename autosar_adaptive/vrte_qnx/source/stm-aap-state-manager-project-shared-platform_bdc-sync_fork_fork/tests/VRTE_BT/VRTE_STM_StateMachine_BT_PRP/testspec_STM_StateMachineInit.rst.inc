.. test_spec:: validates_that_stm_is_parsing_all_elements_from_the_state_machine_configuration
   :id: TS_BINARY_STATEMACHINE
   :status: accepted
   :tests: SB_EXE_STM, SWS_SM_00006
   :tags: test_req_based, test_equi_class

   **Test Design**
      
      This test verifies that the state machine parsed configuration matches the ARXML modelled configuration 

   **Test Details**

      - Test setup

      .. literalinclude:: /tests/Readme.md

   **Test Execution**

      #. **Description**

            # Wait for STM to reach RUN state by waiting a second and checking trace.

      #. **Expected Result**

            * Parsed elements match ARXML modelled configuration
            * All parsed instances are stored inside the internal container
