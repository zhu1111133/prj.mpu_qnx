ExM_state_client_r2111_QT
=================================================

.. test_spec:: ExM_state_client_r2111_QT
   :id: TS_QT_EXM_STATE_CLIENT_R2111
   :status: accepted
   :tests: SWS_EM_02276, SWS_EM_02277, SWS_EM_02278, SWS_EM_02545, SWS_EM_02265, SWS_EM_02266, SWS_EM_02267, SWS_EM_02269, SWS_EM_02270, SWS_EM_02271, SWS_EM_02272

    Validation for the StateClient API from ARA R2111.

    **Test Case Design**

    This test is used to check that the interface (state client) between the application and the execution management is implemented correctly and fulfills the standard defined by AUTOSAR R2111

    To test this, an application will use try to use the interface and checks that the following elements adhere to the AUTOSAR specification:

            * the header file which is to be included
            * the StateClient interface APIs: SetState() and GetExecutionError()

    This qualification test is set up via arxml ecu config with the following processes:

            * Process T_STATECLT_ErrorApp -> Process fails with unexpected termination and cause function group CruiseControl in error state for CruiseControl::City state.
            * Process T_STATECLT_StateManager -> to test the function group MachineState and CruiseControl state transitions.
            * Process T_STATECLT_WorkingApp -> normal reporting process which run under CruiseControl::HighWay state .

    The test comprises of:

            * Invocation of the GetExecutionError API to check for a successful report of a execution error.
            * Trigger of a couple of state transitions via the SetState API, which also shall be as per the AUTOSAR specification.

   **Test Steps**

        1. API GetExecutionError:

        Perform a state transition to CruiseControl::City State.

        Initiate an API request of GetExecutionError for CruiseControl function group and validate the correctness of the returned values.

        **Expected Result:**

        The requested state transition is succesful.

        execution error value receieved as configured for T_STATECLT_ErrorApp.

        2. API GetExecutionError:

        Perform a state transition to CruiseControl::HighWay State.

        Initiate an API request of GetExecutionError for CruiseControl function group and validate the correctness of the returned values.

        **Expected Result:**

        The requested state transition is succesful.

        ara::exec::ExecErrc::kFailed receieved.

        

