ExM_ecucfg_no_codegen_QT
=================================================

.. test_spec:: ExM_ecucfg_no_codegen_QT
   :id: TS_QT_EXM_ECUCFG_NO_CODEGEN
   :status: accepted
   :tests: SWS_EM_01013, SWS_EM_EXT_180768, SWS_EM_EXT_194501, SWS_EM_EXT_180772, SWS_EM_EXT_180771, SWS_EM_EXT_180769, SWS_EM_02249, SWS_EM_01107, SWS_EM_01032

    Qualification test of the configuration via ecucfg without static code configuration.

    **Test Case Design**

    This test provides an arxml configuration covering all configurable elements supported by the exm ecucfg model. These are:

        * Multiple Function Groups, States
        * Multiple Processes: name, path

                * Scheduling parameters
                * Parameters, Environment Variables
                * uid, gid, sgid
                * one shot flag, reporting flag
                * Role
                * Dependencies
                * Mapping to Func Group State
                * Timeouts (enter, exit)
                * Logging info

    At runtime, each started Process checks if these configuration elements are set correctly.

    This test covers the generated ecucfg part only.


   **Test Steps**

        1. Exm daemon loads all static code configuration.

        Expected Result:

            * No error reported

        2. Exm daemon requests MachineFG::Startup.

        Expected Result:

            * State manager is started and no error are reported

        3. Test state manager requests other Function group states.

        Expected Result:

            * All state transitions are successful

            * Processes are started/stopped according to their dependencies

            * All process attributes are correctly set

            * No error reported


        