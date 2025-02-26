.. test_spec:: BtSyncToStorage
   :id: TS_BINARY_SYNCTOSTORAGE
   :tags: ar20-11
   :status: accepted
   :tests: SWS_PER_00049, SB_LIB_RB_PER, TPS_MANI_01000, TPS_MANI_01019, TPS_MANI_01020, TPS_MANI_01065, TPS_MANI_01079
   :satisfied_by: TR_BINARY_SYNCTOSTORAGE

   **Test Design**

      This test checks if ``SyncToStorage()`` correctly resets the data of a key to its initial state defined in the manifest.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``SyncToStorage()`` is called on KeyValueStorage whose values have been modified

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation: Create the manifest
        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with following content:

              - KVS

                - Name: KeyValueStorage1

                   UpdateStrategy: KEEP_EXISTING

                   ============  ================  ==============
                   Name          Value             UpdateStrategy
                   ============  ================  ==============
                   Key1_i8       -127              KEEP_EXISTING
                   Key2_i16      -32767            KEEP_EXISTING
                   Key3_i32      -100000           KEEP_EXISTING
                   Key4_u8                         DELETE
                   Key5_u16                        DELETE
                   Key6_u32                        DELETE
                   Key7_float    100.23456         OVERWRITE
                   Key8_double   400.345647368568  OVERWRITE
                   Key9_bool     true              OVERWRITE
                   Key10_string  "Prenom Nom"
                   ============  ================  ==============

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder `/opt/vrte/apps/SyncToStorage/var``

           **Expected Result**

              No data is stored for the application

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Create instance specifiers

           **Description**

              Create the required instance specifier with the following calls:

              - ``insKvs1Res = InstanceSpecifier::Create("KeyValueStorage1")``
              - ``insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value())``

           **Expected Result**

              Function is successful

      - Scenario 1: ``SyncToStorage()`` is called on KeyValueStorage whose values have been modified

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful

        #. Read the current KVS file with non-ara::per functionality to get its unmodified content

           **Description**

              Read the KVS file with non-ara::per functionality

           **Expected Result**

              Function is successful

        #. Update values

           **Description**

              Update the values of the keys with (``SetValue()``) as follows:

              - ``Key1_i8`` = 0
              - ``Key2_i16`` = 255
              - ``Key3_i32`` = 0

           **Expected Result**

              All operations are successful

        #. Sync the changes

           **Description**

              Call ``SyncToStorage()``

           **Expected Result**

              Function is successful

        #. Compare the original content to current content

           **Description**

              Read the KVS file with non-ara::per functionality and check that it's not equal to the original content

           **Expected Result**

              Function is successful

   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtSyncToStorage`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtSyncToStorage' with filter '*' was successful``
            - File ``BtSyncToStorage.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtSyncToStorage_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``