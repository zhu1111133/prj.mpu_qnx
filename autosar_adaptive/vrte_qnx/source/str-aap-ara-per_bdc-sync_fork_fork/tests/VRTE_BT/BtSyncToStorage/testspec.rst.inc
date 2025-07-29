.. test_spec:: BtSyncToStorage
   :id: TS_BINARY_SYNCTOSTORAGE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00049, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01079,
           PER_TPS_MANI_01138, PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01144, PER_TPS_MANI_01146, PER_TPS_MANI_01160,
           PER_TPS_MANI_01205,
           PER_TPS_MANI_01321
   :satisfied_by: TR_BINARY_SYNCTOSTORAGE
   :tags: ar20-11, test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if ``SyncToStorage()`` correctly resets the data of a key to its initial state defined in the manifest.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``SyncToStorage()`` is called on KeyValueStorage whose values have been modified
      - Scenario 2: ``SyncToStorage()`` is called on KeyValueStorage whose values have been modified, check if changes are permanent
      - Scenario 3: ``SyncToStorage()`` is called on a read-only KeyValueStorage
      - Scenario 4: ``SyncToStorage()`` is called on a reopened storage after new values were not synced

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

                   Port type: Read-write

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

                - Name: KeyValueStorage2

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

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
              - ``insKvs2Res = InstanceSpecifier::Create("KeyValueStorage2")``
              - ``insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value())``
              - ``insKvs2 = std::make_unique<InstanceSpecifier>(insKvs2Res.Value())``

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


      - Scenario 2: SyncToStorage() is called on KeyValueStorage whose values have been modified, check if changes are permanent

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open KeyValueStorage1

           **Description**

              Create the required shared handle with the function ``open = OpenKeyValueStorage(*insKvs1)``

           **Expected Result**

              Valid shared handle is returned

        #. Update values

           **Description**

              Update the values of the keys with (``SetValue()``) as follows:

              - ``Key1_i8`` = 100
              - ``Key2_i16`` = 200

           **Expected Result**

              All operations are successful

        #. Sync the changes

           **Description**

              Call ``SyncToStorage()``

           **Expected Result**

              Function is successful

        #. Close KeyValueStorage1

           **Description**

              Leaving the local scope closes KeyValueStorage1

           **Expected Result**

              Operation is successful

        #. Open KeyValueStorage1

           **Description**

              Create the required shared handle with the function ``open = OpenKeyValueStorage(*insKvs1)``

           **Expected Result**

              Valid shared handle is returned

        #. Check if the changed values were changed permanently

           **Description**

              Compare the values of the keys with (``GetValue()``) as follows:

              - ``Key1_i8`` with 100
              - ``Key2_i16`` with 200

           **Expected Result**

              All comparisons return true


      - Scenario 3: ``SyncToStorage()`` is called on a read-only KeyValueStorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs2)``

           **Expected Result**

              Function is successful

        #. Read the current KVS file with non-ara::per functionality to get its unmodified content

           **Description**

              Read the KVS file with non-ara::per functionality

           **Expected Result**

              Function is successful

        #. Update values

           **Description**

              Update the value of a key with (``SetValue()``) as follows:

              - ``Key1_i8`` = 0

           **Expected Result**

              Function returns error ``kIllegalWriteAccess``

        #. Sync the changes

           **Description**

              Call ``SyncToStorage()``

           **Expected Result**

              Function returns error ``kIllegalWriteAccess``

        #. Compare the original content to current content

           **Description**

              Read the KVS file with non-ara::per functionality and check that it's equal to the original content

           **Expected Result**

              Function is successful

      - Scenario 4: ``SyncToStorage()`` is called on a reopened storage after new values were not synced

        The intention of this test is to verify that if a key-value storage is closed, modified content that was not
        synced before closing the storage is lost when the storage is reopened and synced.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open KeyValueStorage1

           **Description**

              Create the required shared handle with the function ``open = OpenKeyValueStorage(*insKvs1)``

           **Expected Result**

              Valid shared handle is returned

        #. Set 0 to Key1_i8, Key2_i16 and Key3_i32

           **Description**

              Update the values of the keys with (``SetValue()``) as follows:

              - ``Key1_i8`` = 0
              - ``Key2_i16`` = 0
              - ``Key3_i32`` = 0

           **Expected Result**

              All operations are successful

        #. Call SyncToStorage

           **Description**

              Call ``SyncToStorage()``

           **Expected Result**

              Function is successful

        #. Set new values to Key1_i8, Key2_i16 and Key3_i32 without syncing

           **Description**

              Update the values of the keys with (``SetValue()``) as follows:

              - ``Key1_i8`` = 100
              - ``Key2_i16`` = 200
              - ``Key3_i32`` = 300

           **Expected Result**

              All operations are successful

        #. Close KeyValueStorage1

           **Description**

              Leaving the local scope closes KeyValueStorage1

           **Expected Result**

              Operation is successful

        #. Open KeyValueStorage1 again

           **Description**

              Create the required shared handle with the function ``open = OpenKeyValueStorage(*insKvs1)``

           **Expected Result**

              Valid shared handle is returned

        #. Call SyncToStorage

           **Description**

              Call ``SyncToStorage()``

           **Expected Result**

              Function is successful

        #. Confirm that new values were not written to storage

           **Description**

              Compare the values of the keys with (``GetValue()``) as follows:

              - ``Key1_i8`` with 0
              - ``Key2_i16`` with 0
              - ``Key3_i32`` with 0

           **Expected Result**

              All comparisons return true


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtSyncToStorage`` and execute ``BtSyncToStorage``

         **Expected Result**

            - Output: ``Execution of the binary './BtSyncToStorage' with filter '*' was successful``
            - File ``BtSyncToStorage.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtSyncToStorage_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 4 tests.``