ExM_abilities_QT
=================================================

.. test_spec:: ExM_abilities_QT
   :id: TS_QT_EXM_ABILITY
   :status: accepted
   :tests: SWS_EM_EXT_175212, SWS_EM_EXT_184464, SWS_EM_01030

   This test shall check that the abilities of a Process are defined correctly by the Execution Manager

   
   **Test Case Design**


        There shall be three Processes which each have different security policy types:

        * The Process spawnTest shall have a security policy which allows the Process to spawn another Process.
        * The Process noSpawnTest shall have a security policy which DOES NOT allow the Process to spawn another Process.
        * The Process noSecPolTest shall not have a security policy, it should inherit the security policy of Execution Manager.

   **Test Steps**


        1. The Process spawnTest shall be started and spawn a child Process using the POSIX call “posix_spawn”

        **Expected Result:**

            * The return value of the POSIX function call “posix_spawn” shall be equal to 0

        2. The Process shall use the command secpol_type_id() to get the secpol id

        **Expected Result:**

            * Type Id of the process is obtained

        3. The Process shall use the secpol_id from Step 2 and get the name using secpol_get_type_name()

        **Expected Result:**

            * Secpol name for the type Id shall not be nullptr

        4. The Process shall compare the secpol name with the one configured in the configuration file

        **Expected Result:**

            * The actual Secpol name should match with the one configured in the ExMConfig shared library

        5. The Process noSpawnTest shall be started and spawn a child Process using the POSIX call “posix_spawn

        **Expected Result:**

            * The return value of the POSIX function call “posix_spawn” shall Not be equal to 0

        6. The Process shall use the command secpol_type_id() to get the secpol id

        **Expected Result:**

            * Type Id of the process is obtained

        7. The Process shall use the secpol_id from Step 2 and get the name using secpol_get_type_name()

        **Expected Result:**

            * Secpol name for the type Id shall not be nullptr

        8. The Process shall compare the secpol name with the one configured in the configuration file

        **Expected Result:**

            * The actual Secpol name should match with the one configured in the ExMConfig shared library

        9. The Process noSecPolTest shall be started

        **Expected Result:**

            * noSecPolTest reports Running

        10. The Process shall use the command secpol_type_id() to get the secpol id

        **Expected Result:**

            * Type Id of the process is obtained

        11. The Process shall use the secpol_id from Step 2 and get the name using secpol_get_type_name()

        **Expected Result:**

            * Secpol name for the type Id shall not be nullptr

        12. The Process shall compare the secpol name with the ExM SecPol name.

        **Expected Result:**

            * The actual Secpol name should match with the SecPol name of the Execution Manager

