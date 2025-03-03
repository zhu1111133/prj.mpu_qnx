ExM_standalone_QT
=================================================

.. test_spec:: ExM_standalone_QT
   :id: TS_QT_EXM_STANDALONE
   :status: accepted
   :tests: SWS_EM_EXT_208486, SWS_EM_EXT_180771

    **Test Case Design**

    The Test contains the following Processes:

        * State Manager that initiates function group state transitions
        * Different applications assigned to different function group states

    The function groups consist of MachineState (with states Startup, Running), Diagnostics (with states Workshop, Idle), CruiseControl(with states Highway, Parking)

    The test verifies:

        * ExM runs as a standalone with no dependency to other vrte component clusters
        * Basic functionalities of Execution Manager
        * Execution state reporting from applications
        * Function group state transitions

   **Test Steps**

        1. Check the current function group state for MachineState function group using the API GetState_Timeout

        **Expected Result:**

        The retrieved state for the applications registered for MachineState is Startup

        2. Set the function group state for the function group MachineState to RUNNING

        **Expected Result:**

        The function group state transition to RUNNING is successful and the applications registered for RUNNING state are running

        3. Set the function group MachineState back to Startup state

        **Expected Result:**

        The applications are transitioned to Startup state

        4. Set the following fg transitions:

            * MachineState -> Running
            * CruiseControl -> Highway
            * Diagnostics -> Idle

        **Expected Result:**

        The function group state transitions are successful and the corresponding registered applications are running as expected.

        5. Set the following bulk transitions:

        -MachineState -> Startup

            * CruiseControl -> Off
            * Diagnostics -> Off

        **Expected Result:**

        The function group state transitions are successful and the corresponding registered applications are back to Off state as expected.

        6. Set the function group state of the “DefaultFunctionGroup” (which doesnt have any process attached to it) to “Default” and then set it back to “Off”

        **Expected Result:**

        The function group state is set successfully

        7. Check Initial States of FGs

        Check for the initial states for the function groups:

            * CruiseControl
            * Diagnostics
            * DefaultFunctionGroup

        **Expected Result:**

        The initial states for the function groups are “Off”

