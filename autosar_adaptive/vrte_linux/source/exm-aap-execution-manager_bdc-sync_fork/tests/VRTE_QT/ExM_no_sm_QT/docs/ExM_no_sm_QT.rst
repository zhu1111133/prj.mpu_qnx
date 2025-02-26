ExM_no_sm_QT
=================================================

.. test_spec:: ExM_no_sm_QT
   :id: TS_QT_EXM_NO_SM
   :status: accepted
   :tests: SWS_EM_EXT_211576

    This test shall check that the ExM is properly operating in case that no state client is configured/executed.

    **Test Case Design**

        The test relies on a dedicated ExMConfig.so configuration, which provides the following configuration objects:

            * one-shot, non-reporting Process A assigned to MachineState::STARTUP
            * reporting Process B with terminated dependency to Process A and assignment to MachineState::STARTUP
            * no state client configured

        The test shall verify that both Processes are properly started with their belonging attributes (environment variables, arguments, …)

    **Test Design Decisions:**

        The purpose is to verify the correct ExM Process Mgmt in case that no state client is in use.

   **Test Steps**

        1. ExM daemon reads in static code configuration.

        Expected Result:

            * No error reported

        2. ExM daemon requests MachineState::STARTUP.

        Expected Result:

            * no error reported
            * Process A is started

        3. Process A is executed, verifies its Process attributes and self-terminates.

        Expected Result:

            * Process attributes are configured as expected
            * no error reported
            * Process B is started

        4. Process B is executed, verifies its Process attributes and reports PASS.

        Expected Result:

            Process attributes are configured as expected
            no error reported

