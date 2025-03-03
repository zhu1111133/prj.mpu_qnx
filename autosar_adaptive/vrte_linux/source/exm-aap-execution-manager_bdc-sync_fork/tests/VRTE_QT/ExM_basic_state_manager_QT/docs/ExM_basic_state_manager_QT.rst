ExM_basic_state_manager_QT
=================================================

.. test_spec:: ExM_basic_state_manager_QT
   :id: TS_QT_EXM_BASIC_STATE_MANAGER
   :status: accepted
   :tests: SWS_EM_EXT_180771

   The test describes the basic proces state transitions of ExM.

   **Test Case Design**

      * State Manager that initiates function group state transitions
      * Different applications assigned to different function group states
      * Execution state reporting from applications
      * Function group state transitions

   **Test Steps**

      1. Check if startup state is complete

      **Expected Result:**

         * GetState_timeout function should return the 0 (Success) response.

      2. Set state of Function Group to running

      **Expected Result:**

         * It should initiate the  process state change to running and return Success.

      3. See if running state has been reached

      **Expected Result:**

         * The GetState function should return the success if the process reached running state.

      4. Set state of Function Group back to startup

      **Expected Result:**

         * ChangeStateTo function should return success once the function group state is changed to startup.

      5. See if startup state has been reached.

      **Expected Result:**

         * The GetState function should return the success if the process is in startup state.

        