ExM_config_plausibility_check_QT
=================================================

.. test_spec:: ExM_config_plausibility_check_QT
   :id: TS_QT_EXM_CONFIG_PLAUSIBILITY_CHECK
   :status: accepted
   :tests: SWS_EM_02254, SWS_EM_EXT_180773, SWS_EM_EXT_181158

   This test shall verify that the configuration interface of the Execution Manager checks each configuration element for plausiblity.

   **Test Steps**

        1. Create a new instance instance_test_app and configure one valid and at least one invalid parameter set for each configuration method, which the Instance class provides.

        Register it.

        **Expected Result:**

            * The instance instance_test_app is created successfully.

            * Each invalid parameter setting returns a value indicating an error.

            * Each valid parameter setting returns a value indicating a success.

            * Registration via the registerInstance interface returns a value indicating success.

        2. Create a new instance multiple_fg_test_app and assign it to states from 2 different Function Groups.

        Register it.

        **Expected Result:**

            * The first assignment returns a value indicating a success.

            * The second assignment returns a value indicating an error.

            * Registration via the registerInstance interface returns a value indicating success.

        3. Create 2 new instances unique_name_app_0 and unique_name_app_1, initialize them with the same unique_name.

            * Register both instances.

            * Reassign unique_name_app_1 with a different unique_name and register it again.

        **Expected Result:**

            * Both initializations return a value indicating a success.

            * Registering unique_name_app_0 via the registerInstance interface returns a value indicating a success.

            * Registering unique_name_app_1 via the registerInstance interface returns a value indicating an error.

            * Registering unique_name_app_1 via the registerInstance interface the second time returns a value indicating a success.

        4. Configure a new instance completion_app and register it.

        **Expected Result:**

            * The instance configures and registers successfully.

        5. Start the system with the configuration provided.

        **Expected Result:**

            * All registered apps run successfully.

