ExM_int_arg_env_QT
=================================================

.. test_spec:: ExM_int_arg_env_QT
   :id: TS_QT__EXM_INT_ARG_ENV
   :status: accepted
   :tests: SWS_EM_01012, SWS_EM_02246, SWS_EM_02249, SWS_EM_01072

    This Test validates the provided arguments and environment variables for an application.
    
    **Test Case Design**

    The test contains a reporting app, “some_app”, where combinations of options and arguments are configured;

        * Valid option and valid argument
        * Option with no argument.
        * Option with invalid argument.
        * Option with valid argument.
        * Argument of length ARG_ENV_SIZE without option.

    Currently the test works with libExMConfig.so configuration only.

   **Test Steps**

        1. The Execution Manager Daemon shall read the given configuration and set up the environment accordingly.

        **Expected Result:**

            * MachineState::Startup is reached without errors .

        2. Start the App “some_app”

        **Expected Result:**

            * “kRunning” is reported by process.

        3. Verify the configured arguments.

        **Expected Result:**

            * The expected values should be as;

                    * argc -> total number of configured parameters.
                    * argv[0] -> app name i.e. “some_app”
                    * Length of non-option argument -> equal to ARG_ENV_SIZE.

        4. Verify the configured options against their respective arguments.

        **Expected Result:**

            * All provided arguments match with their options.
            * The non-argument options don’t have any argument.
            * Option index for non-option argument is as per sequence number of argument .

        5. Check whether some_app reports terminating (as it is one-shot and reporting)

        **Expected Result:**

            * Reported state by process should be “kTerminating”

