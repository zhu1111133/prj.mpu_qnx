.. test_spec:: BtRecoverKeyValueStorage
   :id: TS_BINARY_RECOVER_KEY_VALUE_STORAGE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00333, SWS_PER_00452, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01079,
           PER_TPS_MANI_01138, PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01144, PER_TPS_MANI_01146, PER_TPS_MANI_01160,
           PER_TPS_MANI_01205, PER_TPS_MANI_01206,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S1_TO_S6, TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S7, TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S8,
                  TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S9, TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S10, TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S11,
                  TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S12, TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S13, TR_BINARY_RECOVER_KEY_VALUE_STORAGE_S14
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks ``RecoverKeyValueStorage()`` correctly recovers the KeyValueStorage.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``RecoverKeyValueStorage()`` is called on non existing storage
      - Scenario 2: ``RecoverKeyValueStorage()`` is called on an already opened storage
      - Scenario 3: ``RecoverKeyValueStorage()`` recovers the storage which has corrupted Redundancy file
      - Scenario 4: ``RecoverKeyValueStorage()`` recovers the storage which has corrupted CRC and Master file
      - Scenario 5: ``RecoverKeyValueStorage()`` recovers the storage which has corrupted Master and one Redundancy file
      - Scenario 6: ``RecoverKeyValueStorage()`` recovers the storage which has corrupted Redundancy, CRC and Master files
      - Scenario 7: ``RecoverKeyValueStorage()`` is called on a CRC only storage where the crc file is removed before opening the storage
      - Scenario 8: ``RecoverKeyValueStorage()`` is called on a CRC only storage where the crc file is removed after opening the storage
      - Scenario 9: ``RecoverKeyValueStorage()`` is called on a CRC only storage where the user_data directory is removed before opening the storage
      - Scenario 10: ``RecoverKeyValueStorage()`` is called on a CRC only storage where the user_data directory is removed after opening the storage
      - Scenario 11: ``RecoverKeyValueStorage()`` recovers a CRC and MooN storage where the crc file is removed before opening the storage
      - Scenario 12: ``RecoverKeyValueStorage()`` recovers a CRC and MooN storage where the crc file is removed after opening the storage
      - Scenario 13: ``RecoverKeyValueStorage()`` recovers a CRC and MooN storage where the user_data directory is removed before opening the storage
      - Scenario 14: ``RecoverKeyValueStorage()`` recovers a CRC and MooN storage where the user_data directory is removed after opening the storage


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

                     Path: ``/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs1``

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-write

                     Storage.version = 1.0.0-0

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

                - Name: KeyValueStorage2

                   Path: ``/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs2``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

                   Redundancy: REDUNDANT

                   RedundancyHandling: CHECKSUM_CRC

                   CRC: ETHERNET(32)

                   ============  =====  ==============
                   Name          Value  UpdateStrategy
                   ============  =====  ==============
                   Key1_i8       1      KEEP_EXISTING
                   Key2_i16      2      KEEP_EXISTING
                   Key3_i32      3      KEEP_EXISTING
                   ============  =====  ==============

                - Name: KeyValueStorage3

                   Path: ``/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs3``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

                   Redundancy: REDUNDANT

                   RedundancyHandling: M_OUT_OF_N & CHECKSUM_CRC

                   M/N: 2/3

                   CRC: ETHERNET(32)

                   ============  =====  ==============
                   Name          Value  UpdateStrategy
                   ============  =====  ==============
                   Key1_i8       100    KEEP_EXISTING
                   Key2_i16      200    KEEP_EXISTING
                   Key3_i32      300    KEEP_EXISTING
                   ============  =====  ==============

                - Name: KeyValueStorage4

                   Path: ``/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs4``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

                   Redundancy: REDUNDANT

                   RedundancyHandling: CHECKSUM_CRC

                   CRC: ETHERNET(32)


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

      The intention of this test is to verify that trying to recover a non existing key/value storage returns the
      appropriate error.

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

      The intention of this test is to verify that trying to recover an already opened key/value storage returns the
      appropriate error.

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

      The intention of this test is to verify that the content of a key/value storage which has corrupted Redundancy file
      can be recovered successfully.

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

      The intention of this test is to verify that the content of a key/value storage which has corrupted CRC and Master
      files can be recovered successfully.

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

      The intention of this test is to verify that the content of a key/value storage which has corrupted Master and one
      Redundancy file can be recovered successfully.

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

      The intention of this test is to verify that the content of a Key/Value Storage can successfully be recovered after
      its Redundancy, CRC and Master files were corrupted. The corruption function which is used in this test case fills
      the full content of the files to be corrupted with random data.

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


        #. Get keys with initial value

           **Description**

              - Call ``GetAllKeys()``

           **Expected Result**

              - ``GetAllKeys()`` is successful


        #. Check values

           **Description**

              - Check the values of the keys with ``GetValue(<key>)`` calls

           **Expected Result**

              - ``GetValue(<key>)`` calls return success and the KeyValueStorage's values are the same as expected


        #. Set new keys

           **Description**

              - Call ``SetValue()`` for keys "Key11_test_string" ~ "Key45_test_string"
              - Call ``SyncToStorage()``
              - Close the storage

           **Expected Result**

              - ``SetValue()`` is successful
                 - Write keys 35 times repeatedly with ``SetValue(keyName, teststr)``
                    - ``ara::core::String teststr(500, 'a')``
                 - Sync the changes with ``SyncToStorage()``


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
              - Call ``GetAllKeys()`` and compare the KeyValueStorage's keys between before and after adding new keys + corruption + recover
              - Check the values of the keys with ``GetValue(<key>)`` calls
              - Close the storage

           **Expected Result**

              - ``RecoverKeyValueStorage()`` returns success
              - ``OpenKeyValueStorage()`` is successful
              - ``GetAllKeys()`` returns success and the KeyValueStorage's keys are the same before and after adding new keys + corruption + recover
              - ``GetValue(<key>)`` calls return success and the KeyValueStorage's values are the same as the initial values


      - Scenario 7: ``RecoverKeyValueStorage()`` is called on a CRC only storage where the crc file is removed before opening the storage

        The intention of this test is to check that if a KeyValueStorage has only CRC redundancy enabled and its CRC
        file is deleted, then ``RecoverKeyValueStorage()`` will reset the storage to initial values.

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" even if it was executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully

         #. Open KeyValueStorage2 to install it and set new values for keys

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs2)``
               - Call ``kvs->SetValue()`` with new values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"
               - Call ``SyncToStorage()``
               - Close storage

            **Expected Result**

               Functions return successfully

         #. Close the application and start it again

            **Description**

               Exit the application and start the application again

            **Expected Result**

               Application is running again

         #. Delete the crc file from the filesystem using a non-ara::per function

            **Description**

               Remove the following file using a non-ara::per function
               - "/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs2/user_data/crc"

            **Expected Result**

               The file was removed from the filesystem.

         #. Recover KeyValueStorage2

            **Description**

               Call ``RecoverKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns successfully

         #. Check that KeyValueStorage2 content has been reset to initial values

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs2)``
               - Call ``kvs->GetValue()`` to check values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"

            **Expected Result**

               Functions return successfully, and ``GetValue()`` returns the following initial values for keys:
               - Key1_i8: 1
               - Key1_i16: 2
               - Key1_i32: 3
               - NewKey: returns error ``PerErrc::kKeyNotFound``


      - Scenario 8: ``RecoverKeyValueStorage()`` is called on a CRC only storage where the crc file is removed after opening the storage

        The intention of this test is to check that if a KeyValueStorage has only CRC redundancy enabled and its CRC
        file is deleted, then ``RecoverKeyValueStorage()`` will reset the storage to initial values.

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" even if it was executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully

         #. Open KeyValueStorage2 to install it and set new values for keys

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs2)``
               - Call ``kvs->SetValue()`` with new values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"
               - Call ``SyncToStorage()``
               - Close storage

            **Expected Result**

               Functions return successfully

         #. Delete the crc file from the filesystem using a non-ara::per function

            **Description**

               Remove the following file using a non-ara::per function
               - "/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs2/user_data/crc"

            **Expected Result**

               The file was removed from the filesystem.

         #. Recover KeyValueStorage2

            **Description**

               Call ``RecoverKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns successfully

         #. Check that KeyValueStorage2 content has been reset to initial values

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs2)``
               - Call ``kvs->GetValue()`` to check values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"

            **Expected Result**

               Functions return successfully, and ``GetValue()`` returns the following initial values for keys:
               - Key1_i8: 1
               - Key1_i16: 2
               - Key1_i32: 3
               - NewKey: returns error ``PerErrc::kKeyNotFound``


      - Scenario 9: ``RecoverKeyValueStorage()`` is called on a CRC only storage where the user_data directory is removed before opening the storage

        The intention of this test is to check that if a KeyValueStorage has only CRC redundancy enabled and its
        user_data directory is deleted, then ``RecoverKeyValueStorage()`` will reset the storage to initial values.
        status.

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" even if it was executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully

         #. Open KeyValueStorage2 to install it and set new values for keys

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs2)``
               - Call ``kvs->SetValue()`` with new values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"
               - Call ``SyncToStorage()``
               - Close storage

            **Expected Result**

               Functions return successfully

         #. Close the application and start it again

            **Description**

               Exit the application and start the application again

            **Expected Result**

               Application is running again

         #. Delete the user_data directory from the filesystem using a non-ara::per function

            **Description**

               Remove the following directory using a non-ara::per function
               - "/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs2/user_data"

            **Expected Result**

               The directory was removed from the filesystem.

         #. Recover KeyValueStorage2

            **Description**

               Call ``RecoverKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns successfully

         #. Check that KeyValueStorage2 content has been reset to initial values

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs2)``
               - Call ``kvs->GetValue()`` to check values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"

            **Expected Result**

               Functions return successfully, and ``GetValue()`` returns the following initial values for keys:
               - Key1_i8: 1
               - Key1_i16: 2
               - Key1_i32: 3
               - NewKey: returns error ``PerErrc::kKeyNotFound``


      - Scenario 10: ``RecoverKeyValueStorage()`` is called on a CRC only storage where the user_data directory is removed after opening the storage

        The intention of this test is to check that if a KeyValueStorage has only CRC redundancy enabled and its
        user_data directory is deleted, then ``RecoverKeyValueStorage()`` will reset the storage to initial values.

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" even if it was executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully

         #. Open KeyValueStorage2 to install it and set new values for keys

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs2)``
               - Call ``kvs->SetValue()`` with new values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"
               - Call ``SyncToStorage()``
               - Close storage

            **Expected Result**

               Functions return successfully

         #. Delete the user_data directory from the filesystem using a non-ara::per function

            **Description**

               Remove the following directory using a non-ara::per function
               - "/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs2/user_data"

            **Expected Result**

               The directory was removed from the filesystem.

         #. Recover KeyValueStorage2

            **Description**

               Call ``RecoverKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns successfully

         #. Check that KeyValueStorage2 content has been reset to initial values

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs2)``
               - Call ``kvs->GetValue()`` to check values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"

            **Expected Result**

               Functions return successfully, and ``GetValue()`` returns the following initial values for keys:
               - Key1_i8: 1
               - Key1_i16: 2
               - Key1_i32: 3
               - NewKey: returns error ``PerErrc::kKeyNotFound``


      - Scenario 11: ``RecoverKeyValueStorage()`` recovers a CRC and MooN storage where the crc file is removed before opening the storage

        The intention of this test is to check that if a KeyValueStorage has CRC and MOutOfN redundancy enabled and its
        CRC file is deleted, then ``RecoverKeyValueStorage()`` will successfully recover the files from the redundant
        copies.

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" even if it was executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully

         #. Open KeyValueStorage3 to install it and set new values for keys

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs3)``
               - Call ``kvs->SetValue()`` with new values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"
               - Call ``SyncToStorage()``
               - Close storage

            **Expected Result**

               Functions return successfully

         #. Close the application and start it again

            **Description**

               Exit the application and start the application again

            **Expected Result**

               Application is running again

         #. Delete the crc file from the filesystem using a non-ara::per function

            **Description**

               Remove the following file using a non-ara::per function
               - "/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs3/user_data/crc"

            **Expected Result**

               The file was removed from the filesystem.

         #. Recover KeyValueStorage3

            **Description**

               Call ``RecoverKeyValueStorage(insKvs3)``

            **Expected Result**

               Function returns successfully

         #. Check that KeyValueStorage3 content was recovered

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs3)``
               - Call ``kvs->GetValue()`` to check values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"

            **Expected Result**

               Functions return successfully, and ``GetValue()`` returns the new values that were set in the previous steps.


      - Scenario 12: ``RecoverKeyValueStorage()`` recovers a CRC and MooN storage where the crc file is removed after opening the storage

        The intention of this test is to check that if a KeyValueStorage has CRC and MOutOfN redundancy enabled and its
        CRC file is deleted, then ``RecoverKeyValueStorage()`` will successfully recover the files from the redundant
        copies.

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" even if it was executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully

         #. Open KeyValueStorage3 to install it and set new values for keys

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs3)``
               - Call ``kvs->SetValue()`` with new values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"
               - Call ``SyncToStorage()``
               - Close storage

            **Expected Result**

               Functions return successfully

         #. Delete the crc file from the filesystem using a non-ara::per function

            **Description**

               Remove the following file using a non-ara::per function
               - "/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs3/user_data/crc"

            **Expected Result**

               The file was removed from the filesystem.

         #. Recover KeyValueStorage3

            **Description**

               Call ``RecoverKeyValueStorage(insKvs3)``

            **Expected Result**

               Function returns successfully

         #. Check that KeyValueStorage3 content was recovered

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs3)``
               - Call ``kvs->GetValue()`` to check values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"

            **Expected Result**

               Functions return successfully, and ``GetValue()`` returns the new values that were set in the previous steps.


      - Scenario 13: ``RecoverKeyValueStorage()`` recovers a CRC and MooN storage where the user_data directory is removed before opening the storage

        The intention of this test is to check that if a KeyValueStorage has  CRC and MOutOfN redundancy enabled and its
        user_data directory is deleted, then ``RecoverKeyValueStorage()`` will reset the storage to initial values.

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" even if it was executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully

         #. Open KeyValueStorage3 to install it and set new values for keys

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs3)``
               - Call ``kvs->SetValue()`` with new values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"
               - Call ``SyncToStorage()``
               - Close storage

            **Expected Result**

               Functions return successfully

         #. Close the application and start it again

            **Description**

               Exit the application and start the application again

            **Expected Result**

               Application is running again

         #. Delete the user_data directory from the filesystem using a non-ara::per function

            **Description**

               Remove the following directory using a non-ara::per function
               - "/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs3/user_data"

            **Expected Result**

               The directory was removed from the filesystem.

         #. Recover KeyValueStorage3

            **Description**

               Call ``RecoverKeyValueStorage(insKvs3)``

            **Expected Result**

               Function returns successfully

         #. Check that KeyValueStorage3 content has been reset to initial values

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs3)``
               - Call ``kvs->GetValue()`` to check values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"

            **Expected Result**

               Functions return successfully, and ``GetValue()`` returns the following initial values for keys:
               - Key1_i8: 100
               - Key1_i16: 200
               - Key1_i32: 300
               - NewKey: returns error ``PerErrc::kKeyNotFound``


      - Scenario 14: ``RecoverKeyValueStorage()`` recovers a CRC and MooN storage where the user_data directory is removed after opening the storage

        The intention of this test is to check that if a KeyValueStorage has  CRC and MOutOfN redundancy enabled and its
        user_data directory is deleted, then ``RecoverKeyValueStorage()`` will reset the storage to initial values.

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" even if it was executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully

         #. Open KeyValueStorage3 to install it and set new values for keys

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs3)``
               - Call ``kvs->SetValue()`` with new values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"
               - Call ``SyncToStorage()``
               - Close storage

            **Expected Result**

               Functions return successfully

         #. Delete the user_data directory from the filesystem using a non-ara::per function

            **Description**

               Remove the following directory using a non-ara::per function
               - "/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs3/user_data"

            **Expected Result**

               The directory was removed from the filesystem.

         #. Recover KeyValueStorage3

            **Description**

               Call ``RecoverKeyValueStorage(insKvs3)``

            **Expected Result**

               Function returns successfully

         #. Check that KeyValueStorage3 content has been reset to initial values

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs3)``
               - Call ``kvs->GetValue()`` to check values for keys "Key1_i8", "Key2_i16", "Key3_i32" and "NewKey"

            **Expected Result**

               Functions return successfully, and ``GetValue()`` returns the following initial values for keys:
               - Key1_i8: 100
               - Key1_i16: 200
               - Key1_i32: 300
               - NewKey: returns error ``PerErrc::kKeyNotFound``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtRecoverKeyValueStorage` and execute ``run.sh``

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtRecoverKeyValueStorage' with filter 'BtRecoverKeyValueStorage.*' was successful
                 Execution of the binary 'BtRecoverKeyValueStorage' with filter 'BtRecoverKeyValueStorageIsolated.*S7_' was successful
                 Execution of the binary 'BtRecoverKeyValueStorage' with filter 'BtRecoverKeyValueStorageIsolated.*S8_' was successful
                 Execution of the binary 'BtRecoverKeyValueStorage' with filter 'BtRecoverKeyValueStorageIsolated.*S9_' was successful
                 Execution of the binary 'BtRecoverKeyValueStorage' with filter 'BtRecoverKeyValueStorageIsolated.*S10_' was successful
                 Execution of the binary 'BtRecoverKeyValueStorage' with filter 'BtRecoverKeyValueStorageIsolated.*S11_' was successful
                 Execution of the binary 'BtRecoverKeyValueStorage' with filter 'BtRecoverKeyValueStorageIsolated.*S12_' was successful
                 Execution of the binary 'BtRecoverKeyValueStorage' with filter 'BtRecoverKeyValueStorageIsolated.*S13_' was successful
                 Execution of the binary 'BtRecoverKeyValueStorage' with filter 'BtRecoverKeyValueStorageIsolated.*S14_' was successful

            - File ``BtRecoverKeyValueStorage_S1_to_S6.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverKeyValueStorage_S7.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverKeyValueStorage_S8.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverKeyValueStorage_S9.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverKeyValueStorage_S10.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverKeyValueStorage_S11.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverKeyValueStorage_S12.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverKeyValueStorage_S13.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverKeyValueStorage_S14.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)

            - File ``BtRecoverKeyValueStorage_S1_to_S6_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 6 tests.``
            - File ``BtRecoverKeyValueStorage_S7_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverKeyValueStorage_S8_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverKeyValueStorage_S9_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverKeyValueStorage_S10_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverKeyValueStorage_S11_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverKeyValueStorage_S12_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverKeyValueStorage_S13_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverKeyValueStorage_S14_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
