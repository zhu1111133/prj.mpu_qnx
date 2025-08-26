ExM_state_client_vrte_QT
=================================================

.. test_spec:: ExM_state_client_vrte_QT
   :id: TS_QT_EXM_STATE_CLIENT_VRTE
   :status: accepted
   :tests: SWS_EM_01032, SWS_EM_02297, SWS_EM_01067, SWS_EM_02241, SWS_EM_01023, SWS_EM_01110, SWS_EM_01107

    This Test verifies the working of the vrte state client.

    **Test Case Design**

    The test case verifies the working and behavior of stateClient by using SetState and GetState in different conditions.

    The objective of test case is to check the below aspects:

        1. SetState and GetState works fine with MachineState.
        2. Check the SetState bulk working.
        3. StateClient working is fine with Function group having no process.
        4. Behaviour of StateClient for process without SM.

   **Test Steps**

        1. Create Function group MachineState, CruiseControl, Diagnostics and populate with states. Create a Process instance without setting role to “SM”. Create a Process instance with setting role to “SM”.

        **Expected Result:**

        No configuration error reported

        2. In the SM, Check the initial state with StateClient::GetState (with timeout).

        **Expected Result:**

            * GetState returns StateClientResult::OK
            * Current state is “Startup”.

        3. Set the state to “Running” and set it back to “Startup”.

        Check all the updated states with StateClient::GetState.

        **Expected Result:**

            * Transitions of the states for function group are done successfully.
            * After each transition, SetState and GetState returns StateClientResult::OK

        4. Perform state transition using SetState for all Function groups (bulk transition).

        **Expected Result:**

            * All transitions of the states for function groups are done successfully.
            * After each transition, SetState and GetState returns StateClientResult::OK

        5. In the Process without SM role, use GetState to get current state of Function Group.

        **Expected Result:**

        Returns StateClientResult::FAILED

        6. Create Function Group without any process and check the GetState and SetState functionalities.

        **Expected Result:**

            * Transitions of the states for function group are done successfully.
            * After each transition, SetState and GetState returns StateClientResult::OK.

        7. Check the initial state of Function Groups with StateClient::GetState.

        **Expected Result:**

            * GetState API returns value = StateClientResult::OK.
            * Function Group state is : “Off”

        8. Check that a transition to MachineState::Restart is behaving as a regular fg state transition

        Go back to MachineState::Startup

        **Expected Result:**

        All state transitions are successful

        9. Check that a transition to MachineState::Shutdown is behaving as a regular fg state transition

        Go back to MachineState::Startup

        **Expected Result:**

        All state transitions are successful

