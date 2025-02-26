ExM_fg_limits_QT
=================================================

.. test_spec:: ExM_fg_limits_QT
   :id: TS_QT_EXM_FG_LIMITS
   :status: accepted
   :tests: SWS_EM_EXT_180768, SWS_EM_EXT_180769

    The test verifies the function group/state related corner cases and configuration

    **Test Case Design**

    Sample applications which are configured as follows:

        * one being one shot application and not reporting
        * the other being a reporting application
        * More than one process created out of the same executable
        * The executable paths shall be parsed via the execution manifest (ExMConfig)
        * Tests to verify the different set/get state requests

   **Test Steps**

        1. Provide the configuration for Execution Manifest of each process

        **Expected Result:**

            * The Execution Manifest is loaded successfully.

        2. invoke GetStateTimeout for the function group MachineState

        **Expected Result:**

            * The state obtained is STARTUP and the status of the result is OK

        3. Invoke multiple SetState requests for different functiongroup-functiongroupstate combinations

        **Expected Result:**

            * The state changes are as expected and the status of the result is OK

        4. Invoke multiple SetState/GetState requests by setting them to a particular state and then set them to OFF

        **Expected Result:**

            * The state changes are as expected and the status of the result is OK

        5. Invoke the parallel multiple SetState requests for a particular function group state [the number of requests equals the maximum allowed number of parallel requests]

        **Expected Result:**

            * The SetState requests returns the status as OK in the result

        6. Invoke the parallel multiple GetState requests for a particular function group state [the number of requests equals the maximum allowed number of parallel requests]

        **Expected Result:**

            * The GetState requests returns the status as OK in the result

        7. Invoke the parallel multiple blocking GetState requests for a particular function group state [the number of requests equals the maximum allowed number of parallel requests]

        **Expected Result:**

            * The blocking GetState requests returns the status as OK in the result

        8. Set the function groups to OFF - in parallel requests

        **Expected Result:**

            * The transitions to OFF are as expected and the status of the result is OK

        9. Invoke SetState/GetState requests with invalid inputs to the API [nullptr for function group, nullptr for functiongroupstate, nullptr for state client notificator, …]

        **Expected Result:**

            * Errors are returned as expected

       10. Invoke SetState/GetState requests with non-configured function groups/ function groups states

        **Expected Result:**

            * The errors are returned as expected

