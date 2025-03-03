.. test_spec:: BtRecoverKeyValueStorage
   :id: TS_BINARY_RECOVER_KEY_VALUE_STORAGE
   :status: accepted
   :tests: SWS_PER_00333, SB_LIB_RB_PER, TPS_MANI_01000, TPS_MANI_01019, TPS_MANI_01020, TPS_MANI_01065, TPS_MANI_01079
   :satisfied_by: TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S1_TO_S6, TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S7, TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S8,
                  TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S9, TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S10

   **Test Design**

      This test checks ``RecoverKeyValueStorage()`` correctly recovers the KeyValueStorage.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``RecoverKeyValueStorage()`` is called on non existing storage
      - Scenario 2: ``RecoverKeyValueStorage()`` is called on an already opened storage
      - Scenario 3: ``RecoverKeyValueStorage()`` recovers the storage which has corrupted Redundancy file
      - Scenario 4: ``RecoverKeyValueStorage()`` recovers the storage which has corrupted CRC and Master file
      - Scenario 5: ``RecoverKeyValueStorage()`` recovers the storage which has corrupted Master and one Redundancy file
      - Scenario 6: ``RecoverKeyValueStorage()`` recovers the storage which has corrupted Redundancy, CRC and Master files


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

              - AppDesign

                - KVS

                  - Name: KeyValueStorage1

                     Path: ``/opt/vrte/share/demo/str-aap-ara-per/recover_keyvalue/kvs1``

                     UpdateStrategy: KEEP_EXISTING

                     SoftwareCluster.version = 1.0.0-0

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
                     Key9_bool     TRUE              OVERWRITE
                     Key10_string  "Prenom Nom"
                     ============  ================  ==============

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtRecoverKeyValueStorage/var``

           **Expected Result**

              No data is stored for the application


        #. Initialize persistency

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Create instance specifiers

           **Description**

              Create the required instance specifier with following:

              - ``insKvs1 = InstanceSpecifier::Create("KeyValueStorage1")``
              - ``insKvsUnknown = InstanceSpecifier::Create("KVS_unknown")``

           **Expected Result**

              Functions are successful


      - Scenario 1: ``RecoverKeyValueStorage()`` is called on non existing storage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully

        #. Try to recover KeyValueStorage for non existing storage

           **Description**

              Call ``RecoverKeyValueStorage(insKvsUnknown)``

           **Expected Result**

              Function returns ``ara::per::PerErrc::kStorageNotFound``


      - Scenario 2: ``RecoverKeyValueStorage()`` is called on an already opened storage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful


        #. Try to recover KeyValueStorage for already opened storage

           **Description**

              Call ``RecoverKeyValueStorage(insKvs1)``

           **Expected Result**

              Function returns ``ara::per::PerErrc::kResourceBusy``


      - Scenario 3: ``RecoverKeyValueStorage()`` recovers the storage which has corrupted Redundancy file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful


        #. Alter values

           **Description**

              - Call ``SetValue()`` for key-value "Key1_i8, 0", "Key2_i16, 0xFF", "Key3_i32, 0"
              - Call ``SyncToStorage()``
              - Close the storage

           **Expected Result**

              - Functions are successful
              - Set the following value for keys:

                 - Key1_i8 = 0
                 - Key2_i16 = 255
                 - Key3_i32 = 0


        #. Corrupt all the redundant files

           **Description**

              Corrupt the content of the all redundant files

           **Expected Result**

              Redundant files 1,2 & 3 are corrupted


        #. Try reading after corruption

           **Description**

              - Call ``GetValue()`` for key "Key1_i8", "Key2_i16", "Key3_i32", "Key7_float", "Key8_double", "Key9_bool", "Key10_string"
              - Close the storage

           **Expected Result**

              Each key contains the following value:

              - Key1_i8 = 0
              - Key2_i16 = 255
              - Key3_i32 = 0
              - Key7_float = 100.23456
              - Key8_double = 400.345647368568
              - Key9_bool = TRUE
              - Key10_string = "Prenom Nom"


        #. Recover the KeyValueStorage and if original data is restored after corruption

           **Description**

              - Call ``RecoverKeyValueStorage(insKvs1)``
              - Call ``OpenKeyValueStorage(insKvs1)``
              - Read and verify the content of KeyValueStorage with ``GetValue()``
              - Close the storage

           **Expected Result**

              - ``RecoverKeyValueStorage()`` returns success
              - ``OpenKeyValueStorage()`` is successful
              - Verify the data is recovered
              - Each ``GetValue()`` returns following values:

                 - Key1_i8 = 0
                 - Key2_i16 = 255
                 - Key3_i32 = 0
                 - Key7_float = 100.23456
                 - Key8_double = 400.345647368568
                 - Key9_bool = TRUE
                 - Key10_string = "Prenom Nom"


      - Scenario 4: ``RecoverKeyValueStorage()`` recovers the storage which has corrupted CRC and Master file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful


        #. Alter values

           **Description**

              - Call ``SetValue()`` for key-value "Key1_i8, 1", "Key2_i16, 0x0F", "Key3_i32, 1"
              - Call ``SyncToStorage()``
              - Close the storage

           **Expected Result**
              - Functions are successful
              - Set the following value for keys:

                 - Key1_i8 = 1
                 - Key2_i16 = 15
                 - Key3_i32 = 1


        #. Corrupt master and crc files

           **Description**

              Corrupt the content of the master and crc files.

           **Expected Result**

              master and crc files are corrupted


        #. Try reading after corruption

           **Description**

              - Call ``GetValue()`` for key "Key1_i8", "Key2_i16", "Key3_i32", "Key7_float", "Key8_double", "Key9_bool", "Key10_string"
              - Close the storage

           **Expected Result**

              - Functions are successful
              - Each key contains the following value:

                 - Key1_i8 = 1
                 - Key2_i16 = 15
                 - Key3_i32 = 1
                 - Key7_float = 100.23456
                 - Key8_double = 400.345647368568
                 - Key9_bool = TRUE
                 - Key10_string = "Prenom Nom"


        #. Recover the KeyValueStorage and check if original data is restored after corruption

           **Description**

              - Call ``RecoverKeyValueStorage(insKvs1)``
              - Call ``OpenKeyValueStorage(insKvs1)``
              - Read and verify the content of KeyValueStorage with ``GetValue()``
              - Close the storage

           **Expected Result**

              - ``RecoverKeyValueStorage()`` returns success
              - ``OpenKeyValueStorage()`` is successful
              - Verify the data is recovered
              - Each ``GetValue()`` returns following values:

                 - Key1_i8 = 1
                 - Key2_i16 = 15
                 - Key3_i32 = 1
                 - Key7_float = 100.23456
                 - Key8_double = 400.345647368568
                 - Key9_bool = TRUE
                 - Key10_string = "Prenom Nom"


      - Scenario 5: ``RecoverKeyValueStorage()`` recovers the storage which has corrupted Master and one Redundancy file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful


        #. Alter values

           **Description**

              - Call ``SetValue()`` for key-value "Key1_i8, 0", "Key2_i16, 0xFF", "Key3_i32, 0"
              - Call ``SyncToStorage()``
              - Close the storage

           **Expected Result**

              - Functions are successful
              - Set the following value for keys:

                 - Key1_i8 = 0
                 - Key2_i16 = 255
                 - Key3_i32 = 0


        #. Corrupt master and one of redundant files

           **Description**

              Corrupt master and one redundant files

           **Expected Result**

              Master and one redundant files are corrupted


        #. Try reading after corruption

           **Description**

              - Call ``GetValue()`` for key "Key1_i8", "Key2_i16", "Key3_i32", "Key7_float", "Key8_double", "Key9_bool", "Key10_string"
              - Close the storage

           **Expected Result**

              - Each key contains the following value:

                 - Key1_i8 = 0
                 - Key2_i16 = 255
                 - Key3_i32 = 0
                 - Key7_float = 100.23456
                 - Key8_double = 400.345647368568
                 - Key9_bool = TRUE
                 - Key10_string = "Prenom Nom"


        #. Recover the KeyValueStorage and check if original data is restored after corruption

           **Description**

              - Call ``RecoverKeyValueStorage(insKvs1)``
              - Call ``OpenKeyValueStorage(insKvs1)``
              - Read and verify the content of KeyValueStorage with ``GetValue()``
              - Close the storage

           **Expected Result**

              - ``RecoverKeyValueStorage()`` returns success
              - ``OpenKeyValueStorage()`` is successful
              - Verify the data is recovered
              - Each ``GetValue()`` returns following values:

                 - Key1_i8 = 0
                 - Key2_i16 = 255
                 - Key3_i32 = 0
                 - Key7_float = 100.23456
                 - Key8_double = 400.345647368568
                 - Key9_bool = TRUE
                 - Key10_string = "Prenom Nom"


      - Scenario 6: ``RecoverKeyValueStorage()`` recovers the storage which has corrupted Redundancy, CRC and Master files

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful


        #. Set new keys and get all keys

           **Description**

              - Call ``SetValue()`` for keys "Key11_test_string" ~ "Key45_test_string"
              - Call ``SyncToStorage()``
              - Call ``GetAllKeys()``
              - Close the storage

           **Expected Result**

              - ``SetValue()`` is successful
                 - Write keys 35 times repeatedly with ``SetValue(keyName, teststr)``
                    - ``ara::core::String teststr(500, 'a')``
                 - Sync the changes with ``SyncToStorage()``

              - ``GetAllKeys()`` is successful


        #. Corrupt master, crc and all the redundant files

           **Description**

              Corrupt master, crc and all redundancy files

           **Expected Result**

              Master, crc and all redundancy files are corrupted


        #. Try reading after corruption

           **Description**

              - Call ``OpenKeyValueStorage(insKvs1)``
              - Close the storage

           **Expected Result**

              ``OpenKeyValueStorage(insKvs1)`` fails and returns ``ara::per::PerErrc::kValidationFailed``


        #. Recover the KeyValueStorage and check if original data is restored after corruption

           **Description**

              - Call ``RecoverKeyValueStorage(insKvs1)``
              - Call ``OpenKeyValueStorage(insKvs1)``
              - Read and verify the content of KeyValueStorage with ``GetValue()``
              - Close the storage

           **Expected Result**

              - ``RecoverKeyValueStorage()`` returns success
              - ``OpenKeyValueStorage()`` is successful
              - Verify the data is recovered
              - Each ``GetValue()`` returns following values:

                 - Key1_i8 = -127
                 - Key2_i16 = -32767
                 - Key3_i32 = -100000
                 - Key7_float = 100.23456
                 - Key8_double = 400.345647368568
                 - Key9_bool = TRUE
                 - Key10_string = "Prenom Nom"


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtRecoverKeyValueStorage` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtRecoverKeyValueStorage' with filter '*' was successful``
            - File ``BtRecoverKeyValueStorage.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverKeyValueStorage_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 6 tests.``
