.. test_spec:: BtResetKeyValueStorage
   :id: TS_BINARY_RESET_KVS
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00334, SWS_PER_00456, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01079,
           PER_TPS_MANI_01138, PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01144, PER_TPS_MANI_01146, PER_TPS_MANI_01160,
           PER_TPS_MANI_01205,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_RESET_KEY_VALUE_STORAGE_S1_TO_S4, TR_BINARY_RESET_KEY_VALUE_STORAGE_S5, TR_BINARY_RESET_KEY_VALUE_STORAGE_S6,
                  TR_BINARY_RESET_KEY_VALUE_STORAGE_S7, TR_BINARY_RESET_KEY_VALUE_STORAGE_S8
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if ``ResetKeyValueStorage()`` correctly resets the data of a KVS to its initial state defined in the manifest.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``ResetKeyValueStorage()`` is called with wrong InstanceSpecifier
      - Scenario 2: ``ResetKeyValueStorage()`` is called while KVS is in use
      - Scenario 3: ``ResetKeyValueStorage()`` is called on an empty KVS (Restore initial state)
      - Scenario 4: ``ResetKeyValueStorage()`` is called on a modified KVS (new key-value-pairs added)
      - Scenario 5: ``ResetKeyValueStorage()`` is called on a KVS where the crc file is removed after opening the storage
      - Scenario 6: ``ResetKeyValueStorage()`` is called on a KVS where the crc file is removed after opening the storage
      - Scenario 7: ``ResetKeyValueStorage()`` is called on a KVS where the user_data directory is removed before opening the storage
      - Scenario 8: ``ResetKeyValueStorage()`` is called on a KVS where the user_data directory is removed after opening the storage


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

                   Path: ``/opt/vrte/apps/BtResetKeyValueStorage/var/kvs1``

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

                   Path: ``/opt/vrte/apps/BtResetKeyValueStorage/var/kvs2``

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


      - Scenario 5: ``ResetKeyValueStorage()`` is called on a KVS where the crc file is removed after opening the storage

        The intention of this test is to check that if a KVS's CRC file is deleted, then ``ResetKeyValueStorage()`` is
        still able to reset the storage to its initial content.

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" even if it was executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully

         #. Open KeyValueStorage2 to install it and set new values for keys

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs2)``
               - Call ``kvs->SetValue()`` with new values for keys "Key1_i8", "Key2_i16" and "Key3_i32"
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
              - "/opt/vrte/apps/BtResetKeyValueStorage/var/kvs2/user_data/crc"

           **Expected Result**

              The file was removed from the filesystem.

         #. Attempt to open KeyValueStorage2

            **Description**

               Call ``OpenKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns error ``kIntegrityCorrupted``

         #. Reset KeyValueStorage2 and check if original data is restored after corruption

            **Description**

               Call ``ResetKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns successfully

         #. Open KeyValueStorage2 to verify that it has been reset

            **Description**

               Call ``kvs = OpenKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns successfully and KeyValueStorage2 contains the following keys and their initial values
               (check with ``kvs->GetValue(<key>)``):

                 - Key1_i8 = 1
                 - Key2_i16 = 2
                 - Key3_i32 = 3


      - Scenario 6: ``ResetKeyValueStorage()`` is called on a KVS where the crc file is removed after opening the storage

        The intention of this test is to check that if a KVS's CRC file is deleted, then ``ResetKeyValueStorage()`` is
        still able to reset the storage to its initial content.

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" even if it was executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully

         #. Open KeyValueStorage2 to install it and set new values for keys

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs2)``
               - Call ``kvs->SetValue()`` with new values for keys "Key1_i8", "Key2_i16" and "Key3_i32"
               - Close storage

            **Expected Result**

               Functions return successfully

        #. Delete the crc file from the filesystem using a non-ara::per function

           **Description**

              Remove the following file using a non-ara::per function
              - "/opt/vrte/apps/BtResetKeyValueStorage/var/kvs2/user_data/crc"

           **Expected Result**

              The file was removed from the filesystem.

         #. Attempt to open KeyValueStorage2

            **Description**

               Call ``OpenKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns error ``kIntegrityCorrupted``

         #. Reset KeyValueStorage2 and check if original data is restored after corruption

            **Description**

               Call ``ResetKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns successfully

         #. Open KeyValueStorage2 to verify that it has been reset

            **Description**

               Call ``kvs = OpenKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns successfully and KeyValueStorage2 contains the following keys and their initial values
               (check with ``kvs->GetValue(<key>)``):

                 - Key1_i8 = 1
                 - Key2_i16 = 2
                 - Key3_i32 = 3

      - Scenario 7: ``ResetKeyValueStorage()`` is called on a KVS where the user_data directory is removed before opening the storage

        The intention of this test is to check that if a KVS's user_data directory is deleted, then
        ``ResetKeyValueStorage()`` is still able to reset the storage to its initial content.

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" even if it was executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully

         #. Open KeyValueStorage2 to install it and set new values for keys

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs2)``
               - Call ``kvs->SetValue()`` with new values for keys "Key1_i8", "Key2_i16" and "Key3_i32"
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
              - "/opt/vrte/apps/BtResetKeyValueStorage/var/kvs2/user_data"

           **Expected Result**

              The directory was removed from the filesystem.

         #. Attempt to open KeyValueStorage2

            **Description**

               Call ``OpenKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns error ``kIntegrityCorrupted``

         #. Reset KeyValueStorage2 and check if original data is restored after corruption

            **Description**

               Call ``ResetKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns successfully

         #. Open KeyValueStorage2 to verify that it has been reset

            **Description**

               Call ``kvs = OpenKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns successfully and KeyValueStorage2 contains the following keys and their initial values
               (check with ``kvs->GetValue(<key>)``):

                 - Key1_i8 = 1
                 - Key2_i16 = 2
                 - Key3_i32 = 3


      - Scenario 8: ``ResetKeyValueStorage()`` is called on a KVS where the user_data directory is removed after opening the storage

        The intention of this test is to check that if a KVS's user_data directory is deleted, then
        ``ResetKeyValueStorage()`` is still able to reset the storage to its initial content.

         #. Prepare test environment

            **Description**

               Execute Scenario "Test Preparation" even if it was executed in a preceding scenario.

            **Expected Result**

               Scenario was executed successfully

         #. Open KeyValueStorage2 to install it and set new values for keys

            **Description**

               - Call ``kvs = OpenKeyValueStorage(insKvs2)``
               - Call ``kvs->SetValue()`` with new values for keys "Key1_i8", "Key2_i16" and "Key3_i32"
               - Close storage

            **Expected Result**

               Functions return successfully

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the following directory using a non-ara::per function
              - "/opt/vrte/apps/BtResetKeyValueStorage/var/kvs2/user_data"

           **Expected Result**

              The directory was removed from the filesystem.

         #. Attempt to open KeyValueStorage2

            **Description**

               Call ``OpenKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns error ``kIntegrityCorrupted``

         #. Reset KeyValueStorage2 and check if original data is restored after corruption

            **Description**

               Call ``ResetKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns successfully

         #. Open KeyValueStorage2 to verify that it has been reset

            **Description**

               Call ``kvs = OpenKeyValueStorage(insKvs2)``

            **Expected Result**

               Function returns successfully and KeyValueStorage2 contains the following keys and their initial values
               (check with ``kvs->GetValue(<key>)``):

                 - Key1_i8 = 1
                 - Key2_i16 = 2
                 - Key3_i32 = 3


   **Test Execution**


      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtResetKeyValueStorage`` and execute ``run.sh``

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtResetKeyValueStorage' with filter 'BtResetKeyValueStorage.*' was successful
                 Execution of the binary 'BtResetKeyValueStorage' with filter 'BtResetKeyValueStorageIsolated.*S5_' was successful
                 Execution of the binary 'BtResetKeyValueStorage' with filter 'BtResetKeyValueStorageIsolated.*S6_' was successful
                 Execution of the binary 'BtResetKeyValueStorage' with filter 'BtResetKeyValueStorageIsolated.*S7_' was successful
                 Execution of the binary 'BtResetKeyValueStorage' with filter 'BtResetKeyValueStorageIsolated.*S8_' was successful

            - File ``BtResetKeyValueStorage_S1_to_S4.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetKeyValueStorage_S5.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetKeyValueStorage_S6.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetKeyValueStorage_S7.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetKeyValueStorage_S8.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)

            - File ``BtResetKeyValueStorage_S1_to_S4_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 4 tests.``
            - File ``BtResetKeyValueStorage_S5_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtResetKeyValueStorage_S6_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtResetKeyValueStorage_S7_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtResetKeyValueStorage_S8_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
