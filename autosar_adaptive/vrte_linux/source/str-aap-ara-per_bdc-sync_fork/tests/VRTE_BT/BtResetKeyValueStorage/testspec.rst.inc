.. test_spec:: BtResetKeyValueStorage
   :id: TS_BINARY_RESET_KVS
   :status: accepted
   :tests: SWS_PER_00334, SWS_PER_00456, SB_LIB_RB_PER, TPS_MANI_01000, TPS_MANI_01019, TPS_MANI_01020, TPS_MANI_01065, TPS_MANI_01079
   :satisfied_by: TR_BINARY_RESET_KEY_VALUE_STORAGE_S1_TO_S4, TR_BINARY_RESET_KEY_VALUE_STORAGE_S5, TR_BINARY_RESET_KEY_VALUE_STORAGE_S6,
                  TR_BINARY_RESET_KEY_VALUE_STORAGE_S7, TR_BINARY_RESET_KEY_VALUE_STORAGE_S8

   **Test Design**

      This test checks if ``ResetKeyValueStorage()`` correctly resets the data of a KVS to its initial state defined in the manifest.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``ResetKeyValueStorage()`` is called with wrong InstanceSpecifier
      - Scenario 2: ``ResetKeyValueStorage()`` is called while KVS is in use
      - Scenario 3: ``ResetKeyValueStorage()`` is called on an empty KVS (Restore initial state)
      - Scenario 4: ``ResetKeyValueStorage()`` is called on a modified KVS (new key-value-pairs added)
      - Scenario 5: ``ResetKeyValueStorage()`` is called after DeInitialization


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

              Delete any data stored for the application by removing all content in the folder `/opt/vrte/apps/ResetKeyValueStorage/var``

           **Expected Result**

              No data is stored for the application

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Create instance specifiers

           **Description**

              Create the required instance specifiers with the following functions:

              -  ``insKvs1 = InstanceSpecifier::Create("KeyValueStorage1")``
              -  ``insKvsUnknown = InstanceSpecifier::Create("KVS_unknown")``

           **Expected Result**

              Functions are successful


       - Scenario 1: ``ResetKeyValueStorage()`` is called with a non-existent KVS InstanceSpecifier

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully


         #. Call ResetKeyValueStorage on the non-existent KSV

            **Description**

               Call ``ResetKeyValueStorage(insKvsUnknown)``

            **Expected Result**

               Function returns error ``kStorageNotFound``


       - Scenario 2: ``ResetKeyValueStorage()`` is called while KVS is in use

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully


         #. Open KVS to put it in use

            **Description**

               Call ``OpenKeyValueStorage(insKvs1)``

            **Expected Result**

               Function is successful


         #. Call ResetKeyValueStorage

            **Description**

               Call ``ResetKeyValueStorage(insKvs1)``

            **Expected Result**

               Function returns error ``kResourceBusy``


       - Scenario 3: ``ResetKeyValueStorage()`` is called on an empty KVS

         #. Prepare test environment

            **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully


         #. Call ResetKeyValueStorage

            **Description**

               Call ``ResetKeyValueStorage(insKvs1)``

            **Expected Result**

               Function is successful


         #. Check that the KVS content is as expected

            **Description**

               Check the key-value-pairs for valid content

            **Expected Result**

               - KeyValueStorage1 contains the following keys and their values
                 (check with ``GetValue(<key>)``):

                 - Key1_i8 = -127
                 - Key2_i16 = -32767
                 - Key3_i32 = -100000
                 - Key7_float = 100.23456
                 - Key8_double = 400.345647368568
                 - Key9_bool = true
                 - Key10_string = "Prenom Nom"

               - KeyValueStorage1 does not contain the following keys with update strategy DELETE
                 (check with ``GetValue(<key>)``):

                 - Key4_u8
                 - Key5_u16
                 - Key6_u32

       - Scenario 4: ``ResetKeyValueStorage(insKvs1)`` is called on the modified KVS

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully


         #. Install/Open KVS

            **Description**

               Call ``OpenKeyValueStorage(insKvs1)``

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


         #. Remove keys

            **Description**

               Delete the following keys with (``RemoveKey()``):

                 - ``Key7_float``
                 - ``Key8_double``

            **Expected Result**

               All operations are successful


         #. Sync the changes

            **Description**

               Call ``SyncToStorage()``

            **Expected Result**

               Function is successful


         #. Close KVS

            **Description**

               Close open KVS by destructing the SharedHandle<KeyValueStorage> object

            **Expected Result**

               The KVS is not open


         #. Call ResetKeyValueStorage

            **Description**

               Call ``ResetKeyValueStorage(insKvs1)``

            **Expected Result**

               Function is successful


         #. Open KVS

            **Description**

               Call ``OpenKeyValueStorage(insKvs1)``

            **Expected Result**

               Function is successful


         #. Check that the KVS content is as expected

            **Description**

               Check the key-value-pairs for valid content

            **Expected Result**

               - KeyValueStorage1 contains the following keys and their values
                 (check with ``GetValue(<key>)``):

                 - Key1_i8 = -127
                 - Key2_i16 = -32767
                 - Key3_i32 = -100000
                 - Key7_float = 100.23456
                 - Key8_double = 400.345647368568
                 - Key9_bool = true
                 - Key10_string = "Prenom Nom"

               - KeyValueStorage1 does not contain the following keys with update strategy DELETE
                 (check with ``GetValue(<key>)``):

                 - Key4_u8
                 - Key5_u16
                 - Key6_u32


       - Scenario 5: ``ResetKeyValueStorage()`` is called after Deinitialization

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully


         #. Deinitialize persistency

            **Description**

               Call ``Deinitialize()``.

            **Expected Result**

               Function is successful


         #. Call ResetKeyValueStorage

            **Description**

               Call ``ResetKeyValueStorage(insKvs1)``

            **Expected Result**

               Function returns error ``kNotInitialized``



   **Test Execution**


      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtResetKeyValueStorage`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtResetKeyValueStorage' with filter '*' was successful``
            - File ``BtResetKeyValueStorage.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetKeyValueStorage_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 5 tests.``
