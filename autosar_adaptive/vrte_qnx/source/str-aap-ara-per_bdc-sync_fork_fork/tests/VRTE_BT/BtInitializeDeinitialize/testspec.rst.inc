.. test_spec:: BtInitializeAndDeinitialize
   :id: TS_BINARY_INITIALIZE_DEINITIALIZE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00408, SC_PER_PIPELINE, SC_PER_FILE_STORAGE, SB_LIB_RB_PER,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01067,
           PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01142
   :satisfied_by: TR_BINARY_INITIALIZE_DEINITIALIZE
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      This test checks if ``ara::core::Initialize(...)`` reads the contents of the manifest file.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``ara::core::Initialize(...)`` called -> manifest accessed (loaded into memory)

      Used methods to determine the test content:

      - Requirement based testing
      - Scenario testing


   **Test Details**

      - Test Preparation: Create the manifest

        This "scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with any valid content with the name:
                ``str_btinitializedeinitialize__SWCL_1_flatcfg.bin``
              in the directory referenced by the location variable:
                ``ECUCFG_ENV_VAR_ROOTFOLDER``.

           **Expected Result**

              Manifest with specified name exists in specified location.

        #. Delete application data

           **Description**

              Delete any data store for the application by removing the following folders and their contents:
              - ``/opt/vrte/apps/BtInitializeDeinitialize/var``,
              - ``/opt/vrte/apps/BtInitializeDeinitialize/per``,
              - ``/opt/vrte/dynamic/apps/BtInitializeDeinitialize``,
              - ``/opt/vrte/str-aap-ara-per/var/BtInitializeDeinitialize``

           **Expected Result**

              No data is stored for the application.


      - Scenario 1: ``ara::core::Initialize(...)`` called -> manifest accessed (loaded into memory)

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Get manifest file's last access time

           **Description**

              Call ``stat`` to get the last access time of the manifest file.

           **Expected Result**

              Last access time is obtained successfully.

        #. Sleep to ensure last access time differs from current time

           **Description**

              Sleep for 1 second in the current thread of execution.

           **Expected Result**

              1 second passes before execution continues.

        #. Read manifest file into memory

           **Description**

              Read contents of manifest file into string.

           **Expected Result**

              File read successfully and string is not empty.

        #. Check manifest file's last access time

           **Description**

              Call ``stat`` to get the last access time of the manifest file.

           **Expected Result**

              Last access time obtained successfully and is greater than previous access time.

        #. Check manifest file contents exists once in memory, not including file mappings

           **Description**

              Search all process memory for contents of manifest file read into string previously, discarding mappings
              that correspond to file mappings (we only care about what is copied from the files).

           **Expected Result**

              Contents exists in process memory at a single location (in the string).

        #. Sleep to ensure last access time differs from current time

           **Description**

              Sleep for 1 second in the current thread of execution.

           **Expected Result**

              1 second passes before execution continues.

        #. Initialize persistency

           **Description**

              Call ``ara::core::Initialize()``.

           **Expected Result**

              Function succeeds.

        #. Check manifest file's last access time

           **Description**

              Call ``stat`` to get the last access time of the manifest file.

           **Expected Result**

              Last access time obtained successfully and is greater than previous access time.

        #. Check manifest file contents exists twice in memory, not including file mappings

           **Description**

              Search all process memory for contents of manifest file read into string previously, discarding mappings
              that correspond to file mappings (we only care about what is copied from the files).

           **Expected Result**

              Contents exists in process memory at two locations (in the string, and wherever Initialize() stored it).


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtInitializeDeinitialize`` and execute ``BtInitializeDeinitialize``.

         **Expected Result**

            - Output: ``Execution of the binary './BtInitializeDeinitialize' with filter '*' was successful``
            - File ``BtInitializeDeinitialize.xml`` was created anc contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtInitializeDeinitialize_stdout.log`` was created and contains the lines ``[  PASSED  ] 1 test.`` on QNX and ``[  SKIPPED ] 1 test`` on Linux
