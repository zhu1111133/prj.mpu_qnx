ExM_func_group_QT
=================================================

.. test_spec:: ExM_func_group_QT
   :id: TS_QT_EXM_FUNC_GROUP
   :status: accepted
   :tests: SWS_EM_01107, SWS_EM_01013

   This test is intended to check the multiple parallel get/set state calls with in the function group.


   **Test Case Design**

      The test consists of different get set configuration validation with multiple state clients parallely. 

   **Test Steps**

      1. The test application shall retrieve the state timeout value. 

      **Expected Result:**

         * The function call GetState_timeout shall return the value 0.
         * The function group state should be STARTUP. 

      2. The test application shall set the function group state.

      **Expected Result:**

         * The function group state should changed to running and return the value 0.

      3. The test application shall get the function group state.

      **Expected Result:**

         * The returned value should be 0 and the state sholud be running.

      4. Validate the multiple set state calls.

      **Expected Result:**

         * The state should be set to Highway then changed to Idel, both the state shouldbe properly set and return value 0.

      5. Validate the multiple parallel get state calls.

      **Expected Result:**

         * Get the multiple state client state parallely and should return value 0.

      6. Validate the multiple parallel set state calls.

      **Expected Result:**

         * Set the multple state client's state (Highway, Idle, Parking, Workshop, OFF) parallely and should return value 0.
