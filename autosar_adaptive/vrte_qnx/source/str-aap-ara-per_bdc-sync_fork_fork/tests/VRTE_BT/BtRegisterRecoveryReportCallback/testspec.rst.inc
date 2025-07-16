.. test_spec:: BtRegisterRecoveryReportCallback
   :id: TS_BINARY_REGISTER_RECOVERY_REPORT_CALLBACK
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00433, SWS_PER_00480, SWS_PER_00481, SWS_PER_00482, SWS_PER_00488, SWS_PER_00489, SWS_PER_00472,
           SB_LIB_RB_PER, PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01079,
           PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01149, PER_TPS_MANI_01142, PER_TPS_MANI_01205, PER_TPS_MANI_01206, PER_TPS_MANI_01321,
           PER_TPS_MANI_01322, PER_TPS_MANI_01138, PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01160
   :satisfied_by: TR_BINARY_REGISTER_RECOVERY_REPORT_CALLBACK_FS,
                  TR_BINARY_REGISTER_RECOVERY_REPORT_CALLBACK_KVS
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if ``RegisterRecoveryReportCallback()`` correctly calls registered recovery report callback.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``recoveryReportCallback()`` is not called if all redundant files in File Storage are corrupted
      - Scenario 2: ``recoveryReportCallback()`` is called if master and crc files in File Storage are corrupted
      - Scenario 3: ``recoveryReportCallback()`` is called if master and all the redundant files but one in File Storage are corrupted
      - Scenario 4: ``recoveryReportCallback()`` is called if master and all of redundant files in File Storage are corrupted
      - Scenario 5: ``recoveryReportCallback()`` is called if master and all of redundant files in File Storage are corrupted with no initial content
      - Scenario 6: ``recoveryReportCallback()`` is called with each file if two files in File Storage are corrupted and opened at the same time
      - Scenario 7: ``recoveryReportCallback()`` is not called if reading an empty file
      - Scenario 8: ``recoveryReportCallback()`` is not called if all redundant files in Key-Value Storage are corrupted
      - Scenario 9: ``recoveryReportCallback()`` is called if master and crc files in Key-Value Storage are corrupted
      - Scenario 10: ``recoveryReportCallback()`` is called if master and one of redundant files in Key-Value Storage are corrupted
      - Scenario 11: ``recoveryReportCallback()`` is called if master, crc and all redundant files in Key-Value Storage are corrupted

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

              - Manifest 1:

                - FS

                  - Name: FileStorage1

                    Redundancy: M-out-of-N (M=2, N=3)

                    CRC: CRC_ETHERNET

                    Path: ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1``

                    Storage.version: 1.0.0-0

                    UpdateStrategy: KEEP_EXISTING

                    Port type: Read-write

                    ========  ===================================================================  ==============
                    Filename  Initial content                                                      UpdateStrategy
                    ========  ===================================================================  ==============
                    File1     /opt/vrte/apps/BtRegisterRecoveryReportCallback/per/initFiles/init1  OVERWRITE
                    ========  ===================================================================  ==============

                    The initial content of the file "init1" shall be ``Installed content for initial content File 1``

              - Manifest 2:

                - KVS

                  - Name: KeyValueStorage1

                    Redundancy: M-out-of-N (M=2, N=3)

                    CRC: CRC_ETHERNET

                    Path: ``/opt/vrte/share/demo/str-aap-ara-per/recover_keyvalue/kvs1``

                    Storage.version = 1.0.0-0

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
                    Key9_bool     TRUE              OVERWRITE
                    Key10_string  "Prenom Nom"
                    ============  ================  ==============

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the following folders

              - ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var``
              - ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/per``
              - ``/opt/vrte/dynamic/apps/BtRegisterRecoveryReportCallback``
              - ``/opt/vrte/str-aap-ara-per/var/BtRegisterRecoveryReportCallback``

           **Expected Result**

              No data is stored for the application


        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful


        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              - ``insFs1Res = InstanceSpecifier::Create("FileStorage1")``
              - ``insKvs1Res = InstanceSpecifier::Create("KeyValueStorage1")``

           **Expected Result**

              Function is successful


      - Scenario 1: ``recoveryReportCallback()`` is not called if all redundant files are corrupted

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Register recovery callback

           **Description**

              Call ``ara::per::RegisterRecoveryReportCallback(recoverCallback)``

           **Expected Result**

              Function is successful


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Write data to "File1"

           **Description**

              Write the following content using ``TestUtils::writeToFileUsingPersistency()``:

              - "File1": ``Actual Data written in file``

           **Expected Result**

              Function is successful


        #. Check the content before corruption

           **Description**

              Read the following file with non-ara::per functionality and check the content:

              - "File1": ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/File1/master``

           **Expected Result**

              The file has following content:

              - "File1": ``Actual Data written in file``


        #. Corrupt files

           **Description**

              Corrupt all the redundant files of "File1". Master and crc files are valid

           **Expected Result**

              All the redundant files of "File1" are corrupted


        #. Check if the recovery callback has been called after reading corrupt files

           **Description**

              - Call ``OpenFileReadOnly("File1")``
              - Call ``ReadText()``
              - Check if the recovery callback has been called
              - Close the file

           **Expected Result**

              - ReadAccessor handle is returned successfully
              - ``ReadText`` is succeed as implicit recovery will succeed, but this will not persist the change
              - Recovery callback has not been called
              - File is closed


        #. Recover the file

           **Description**

              Call ``RecoverFile("File1")``

           **Expected Result**

              Function is successful


      - Scenario 2: ``recoveryReportCallback()`` is called if master and crc files are corrupted

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Register recovery callback

           **Description**

              Call ``ara::per::RegisterRecoveryReportCallback(recoverCallback)``

           **Expected Result**

              Function is successful


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Write data to "File1"

           **Description**

              Write the following content using ``TestUtils::writeToFileUsingPersistency()``:

              - "File1": ``Actual Data written in file``

           **Expected Result**

              Function is successful


        #. Check the content before corruption

           **Description**

              Read the following file with non-ara::per functionality and check the content:

              - "File1": ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/File1/master``

           **Expected Result**

              The file has following content:

              - "File1": ``Actual Data written in file``


        #. Corrupt files

           **Description**

              Corrupt the master and crc files of "File1". All the redundant files are valid

           **Expected Result**

              The master and crc files of "File1" are corrupted


        #. Check if the recovery callback has been called after reading corrupt files

           **Description**

              - Call ``OpenFileReadOnly("File1")``
              - Call ``ReadText()``
              - Verify the recovery callback has been called and its kind is as expected
              - Close the file

           **Expected Result**

              - ReadAccessor handle is returned successfully
              - ``ReadText`` succeed as implicit recovery will succeed, but this will not persist the change
              - Recovery callback has been called and reported following:

                - ``recoveryReportKind``: ``ara::per::RecoveryReportKind::kFileRecovered``
                - ``reportedElements``  : ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/File1``
                - ``reportedInstances`` : (empty)

              - File is closed


        #. Recover the file

           **Description**

              Call ``RecoverFile("File1")``

           **Expected Result**

              Function is successful


      - Scenario 3: ``recoveryReportCallback()`` is called if master and all the redundant files but one are corrupted

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Register recovery callback

           **Description**

              Call ``ara::per::RegisterRecoveryReportCallback(recoverCallback)``

           **Expected Result**

              Function is successful


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Write data to "File1"

           **Description**

              Write the following content using ``TestUtils::writeToFileUsingPersistency()``:

              - "File1": ``Actual Data written in file``

           **Expected Result**

              Function is successful


        #. Check the content before corruption

           **Description**

              Read the following file with non-ara::per functionality and check the content:

              - "File1": ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/File1/master``

           **Expected Result**

              The file has following content:

              - "File1": ``Actual Data written in file``


        #. Corrupt files

           **Description**

              Corrupt the master and all the redundant files but one of "File1". Crc and one of the redundant files are valid

           **Expected Result**

              The master and all the redundant files but one of "File1" are corrupted


        #. Check if the recovery callback has been called after reading corrupt files

           **Description**

              - Call ``OpenFileReadOnly("File1")``
              - Call ``ReadText()``
              - Verify the recovery callback has been called and its kind is as expected
              - Close the file

           **Expected Result**

              - ReadAccessor handle is returned successfully
              - ``ReadText`` succeeds
              - Recovery callback has been called and reported following:

                - ``recoveryReportKind``: ``ara::per::RecoveryReportKind::kFileRecovered``
                - ``reportedElements``  : ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/File1``
                - ``reportedInstances`` : (empty)

              - File is closed


        #. Recover the file

           **Description**

              Call ``RecoverFile("File1")``

           **Expected Result**

              Function is successful


      - Scenario 4: ``recoveryReportCallback()`` is called if master and all of redundant files are corrupted

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Register recovery callback

           **Description**

              Call ``ara::per::RegisterRecoveryReportCallback(recoverCallback)``

           **Expected Result**

              Function is successful


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Write data to "File1"

           **Description**

              Write the following content using ``TestUtils::writeToFileUsingPersistency()``:

              - "File1": ``Actual Data written in file``

           **Expected Result**

              Function is successful


        #. Check the content before corruption

           **Description**

              Read the following file with non-ara::per functionality and check the content:

              - "File1": ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/File1/master``

           **Expected Result**

              The file has following content:

              - "File1": ``Actual Data written in file``


        #. Corrupt files

           **Description**

              Corrupt the master and all the redundant files of "File1". The crc file is valid

           **Expected Result**

              The master and all the redundant files of "File1" are corrupted


        #. Check if the recovery callback has been called after reading corrupt files

           **Description**

              - Call ``OpenFileReadOnly("File1")``
              - Verify the recovery callback has been called and its kind is as expected
              - Close the file

           **Expected Result**

              - ``OpenFileReadOnly("File1")`` fails and returns ``ara::per::PerErrc::kValidationFailed``
              - Recovery callback has been called and reported following:

                - ``recoveryReportKind``: ``ara::per::RecoveryReportKind::kFileRecoveryFailed``
                - ``reportedElements``  : ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/File1``
                - ``reportedInstances`` : (empty)

              - File is closed


        #. Recover the file

           **Description**

              Call ``RecoverFile("File1")``

           **Expected Result**

              Function returns failure.


      - Scenario 5: ``recoveryReportCallback()`` is called if master and all of redundant files are corrupted with no initial content

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Register recovery callback

           **Description**

              Call ``ara::per::RegisterRecoveryReportCallback(recoverCallback)``

           **Expected Result**

              Function is successful


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Write data to "randomFile"

           **Description**

              Write the following content using ``TestUtils::writeToFileUsingPersistency()``:

              - "randomFile": ``Actual Data written in file``

           **Expected Result**

              Function is successful


        #. Check the content before corruption

           **Description**

              Read the following file with non-ara::per functionality and check the content:

              - "randomFile": ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/randomFile/master``

           **Expected Result**

              The file has following content:

              - "randomFile": ``Actual Data written in file``


        #. Corrupt files

           **Description**

              Corrupt the master and all the redundant files of "randomFile". The crc file is valid

           **Expected Result**

              The master and all the redundant files of "randomFile" are corrupted


        #. Check if the recovery callback has been called after reading corrupt files

           **Description**

              - Call ``OpenFileReadOnly("randomFile")``
              - Verify the recovery callback has been called and its kind is as expected
              - Close the file

           **Expected Result**

              - ``OpenFileReadOnly("randomFile")`` fails and returns ``ara::per::PerErrc::kValidationFailed``
              - Recovery callback has been called and reported following:

                - ``recoveryReportKind``: ``ara::per::RecoveryReportKind::kFileRecoveryFailed``
                - ``reportedElements``  : ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/user_data/fs1/randomFile``
                - ``reportedInstances`` : (empty)

              - File is closed


        #. Recover the files

           **Description**

              Call ``RecoverFile("File1")``
              Call ``RecoverFile("randomFile")``

           **Expected Result**

              Function is successful for "File1" and returns error for "randomFile"


      - Scenario 6: ``recoveryReportCallback()`` is called with each file if two files in File Storage are corrupted and opened at the same time

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Register recovery callback

           **Description**

              Call ``ara::per::RegisterRecoveryReportCallback(recoverCallback)``

           **Expected Result**

              Function is successful


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Write data to "File1" and "randomFile"

           **Description**

              Write the following content using ``TestUtils::writeToFileUsingPersistency()``:

              - "File1"     : ``Actual Data written in file``
              - "randomFile": ``Actual Data written in file``

           **Expected Result**

              Function is successful


        #. Check the content before corruption

           **Description**

              Read the following files with non-ara::per functionality and check the content:

              - "File1"     : ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/File1/master``
              - "randomFile": ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/randomFile/master``

           **Expected Result**

              The files have following content:

              - "File1"     : ``Actual Data written in file``
              - "randomFile": ``Actual Data written in file``


        #. Corrupt files

           **Description**

              Corrupt the master and all the redundant files of "File1" and "randomFile". The crc files are valid

           **Expected Result**

              The master and all the redundant files of "File1" and "randomFile" are corrupted


        #. Check if the recovery callback has been called after reading corrupt files

           **Description**

              - Call ``OpenFileReadOnly("File1")``
              - Verify the recovery callback has been called and its kind is as expected
              - Call ``OpenFileReadOnly("randomFile")``
              - Verify the recovery callback has been called and its kind is as expected
              - Close the files

           **Expected Result**

              - ``OpenFileReadOnly("File1")`` and ``OpenFileReadOnly("randomFile")`` fail and return ``ara::per::PerErrc::kValidationFailed``
              - Recovery callback has been called and reported following:

                - ``recoveryReportKind`` after reading "File1"     : ``ara::per::RecoveryReportKind::kFileRecoveryFailed``
                - ``reportedElements`` after reading "File1"       : ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/File1``
                - ``reportedInstances`` after reading "File1"      : (empty)
                - ``recoveryReportKind`` after reading "randomFile": ``ara::per::RecoveryReportKind::kFileRecoveryFailed``
                - ``reportedElements`` after reading "randomFile"  : ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/randomFile``
                - ``reportedInstances`` after reading "randomFile" : (empty)

              - Files are closed


        #. Recover the files

           **Description**

              Call ``RecoverFile("File1")`` and ``RecoverFile("randomFile")``

           **Expected Result**

              Functions are successful


      - Scenario 7: ``recoveryReportCallback()`` is not called if reading an empty file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Register recovery callback

           **Description**

              Call ``ara::per::RegisterRecoveryReportCallback(recoverCallback)``

           **Expected Result**

              Function is successful


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Write empty data to "File1"

           **Description**

              Write the following content using ``TestUtils::writeToFileUsingPersistency()``:

              - "File1": (empty)

           **Expected Result**

              Function is successful


        #. Check the content before reading

           **Description**

              Read the following file with non-ara::per functionality and check the content:

              - "File1": ``/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/File1/master``

           **Expected Result**

              The file has following content:

              - "File1": (empty)


        #. Check if the recovery callback has been called after reading empty file

           **Description**

              - Call ``OpenFileReadOnly("File1")``
              - Call ``ReadText()``
              - Check if the recovery callback has been called
              - Close the file

           **Expected Result**

              - ReadAccessor handle is returned successfully
              - ``ReadText`` fails and returns ``ara::per::PerErrc::kIsEof``
              - Recovery callback has not been called
              - File is closed


        #. Recover the file

           **Description**

              Call ``RecoverFile("File1")``

           **Expected Result**

              Function is successful


      - Scenario 8: ``recoveryReportCallback()`` is not called if all redundant files in Key-Value Storage are corrupted

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Register recovery callback

           **Description**

              Call ``ara::per::RegisterRecoveryReportCallback(recoverCallback)``

           **Expected Result**

              Function is successful


        #. Check if the recovery callback has been called

           **Description**

              - Call ``OpenKeyValueStorage(insKvs1)``
              - Check if the recovery callback has been called
              - Close the storage

           **Expected Result**

              - ``OpenKeyValueStorage()`` is successful
              - Recovery callback has not been called
              - Storage is closed


        #. Corrupt files

           **Description**

              Corrupt all the redundant files. Master and crc files are valid

           **Expected Result:**

              All the redundant files are corrupted


        #. Check if the recovery callback has been called

           **Description**

              - Call ``OpenKeyValueStorage(insKvs1)``
              - Check if the recovery callback has been called
              - Close the storage

           **Expected Result**

              - ``OpenKeyValueStorage()`` is successful
              - Recovery callback has not been called
              - Storage is closed


        #. Recover the storage

           **Description**

              Call ``RecoverKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful


        #. Check if the recovery callback has been called

           **Description**

              - Call ``OpenKeyValueStorage(insKvs1)``
              - Check if the recovery callback has been called
              - Close the storage

           **Expected Result:**

              - ``OpenKeyValueStorage()`` is successful
              - Recovery callback has not been called
              - Storage is closed


      - Scenario 9: ``recoveryReportCallback()`` recovers the storage which has corrupted CRC and Master file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Register recovery callback

           **Description**

              Call ``ara::per::RegisterRecoveryReportCallback(recoverCallback)``

           **Expected Result**

              Function is successful


        #. Check if the recovery callback has been called

           **Description**

              - Call ``OpenKeyValueStorage(insKvs1)``
              - Check if the recovery callback has been called
              - Close the storage

           **Expected Result**

              - ``OpenKeyValueStorage()`` is successful
              - Recovery callback has not been called
              - Storage is closed


        #. Corrupt files

           **Description**

              Corrupt the master and crc files. All the redundant files are valid

           **Expected Result:**

              The master and crc files are corrupted


        #. Check if the recovery callback has been called

           **Description**

              - Call ``OpenKeyValueStorage(insKvs1)``
              - Verify the recovery callback has been called and its kind is as expected and close the storage

           **Expected Result**

              - ``OpenKeyValueStorage()`` is successful
              - Recovery callback has been called and reported following:

                - ``recoveryReportKind``: ``ara::per::RecoveryReportKind::kKeyValueStorageRecovered``
                - ``reportedElements``  : (empty)
                - ``reportedInstances`` : (empty)

              - Storage is closed


        #. Recover the storage

           **Description**

              Call ``RecoverKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful


        #. Check if the recovery callback has been called

           **Description**

              - Call ``OpenKeyValueStorage(insKvs1)``
              - Check if the recovery callback has been called
              - Close the storage

           **Expected Result:**

              - ``OpenKeyValueStorage()`` is successful
              - Recovery callback has not been called
              - Storage is closed


      - Scenario 10: ``recoveryReportCallback()`` recovers the storage which has corrupted Master and one Redundancy file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Register recovery callback

           **Description**

              Call ``ara::per::RegisterRecoveryReportCallback(recoverCallback)``

           **Expected Result**

              Function is successful


        #. Check if the recovery callback has been called

           **Description**

              - Call ``OpenKeyValueStorage(insKvs1)``
              - Check if the recovery callback has been called
              - Close the storage

           **Expected Result**

              - ``OpenKeyValueStorage()`` is successful
              - Recovery callback has not been called
              - Storage is closed


        #. Corrupt files

           **Description**

              Corrupt the master and one of redundant files. Crc and two of the redundant files are valid

           **Expected Result:**

              The master and one of redundant files are corrupted


        #. Check if the recovery callback has been called

           **Description**

              - Call ``OpenKeyValueStorage(insKvs1)``
              - Verify the recovery callback has been called and its kind is as expected and close the storage

           **Expected Result**

              - ``OpenKeyValueStorage()`` is successful
              - Recovery callback has been called and reported following:

                - ``recoveryReportKind``: ``ara::per::RecoveryReportKind::kKeyValueStorageRecovered``
                - ``reportedElements``  : (empty)
                - ``reportedInstances`` : (empty)

              - Storage is closed


        #. Recover the storage

           **Description**

              Call ``RecoverKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful


        #. Check if the recovery callback has been called

           **Description**

              - Call ``OpenKeyValueStorage(insKvs1)``
              - Check if the recovery callback has been called
              - Close the storage

           **Expected Result:**

              - ``OpenKeyValueStorage()`` is successful
              - Recovery callback has not been called
              - Storage is closed


      - Scenario 11: ``recoveryReportCallback()`` recovers the storage which has corrupted Redundancy, CRC and Master files

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully


        #. Register recovery callback

           **Description**

              Register recovery callback with ``RegisterRecoveryReportCallback(recoverCallback)``

           **Expected Result**

              The callback function is registered


        #. Check if the recovery callback has been called and set new keys for preparing to corrupt files

           **Description**

              - Call ``OpenKeyValueStorage(insKvs1)``
              - Check if the recovery callback has been called
              - Close the storage
              - Call ``SetValue()`` for keys "Key11_test_string" ~ "Key45_test_string"
              - Call ``SyncToStorage()``

           **Expected Result**

              - ``OpenKeyValueStorage()`` is successful
              - Recovery callback has not been called
              - ``SetValue()`` is successful

                - Write keys 35 times repeatedly with ``SetValue(keyName, teststr)``

                  - ``ara::core::String teststr(500, 'a')``

                - Sync the changes with ``SyncToStorage()``

              - Storage is closed


        #. Corrupt files

           **Description**

              Corrupt the master, crc files and all the redundant files. All files are not valid.

           **Expected Result:**

              The master, crc and all redundancy files are corrupted


        #. Check if the recovery callback has been called

           **Description**

              - Call ``OpenKeyValueStorage(insKvs1)``
              - Verify the recovery callback has been called and its kind is as expected

           **Expected Result**

              - ``OpenKeyValueStorage(insKvs1)`` fails and returns ``ara::per::PerErrc::kValidationFailed``
              - Recovery callback has been called and reported following:

                - ``recoveryReportKind``: ``ara::per::RecoveryReportKind::kKeyValueStorageRecoveryFailed``
                - ``reportedElements``  : (empty)
                - ``reportedInstances`` : (empty)


        #. Recover the storage and check if recovery callback has been called

           **Description**

              - Call ``RecoverKeyValueStorage(insKvs1)``
              - Verify the recovery callback has been called and its kind is as expected

           **Expected Result**

              - ``RecoverKeyValueStorage(insKvs1)`` is successful
              - Recovery callback has been called and reported following:

                - ``recoveryReportKind``: ``ara::per::RecoveryReportKind::kKeyValueStorageRecoveryFailed``
                - ``reportedElements``  : (empty)
                - ``reportedInstances`` : (empty)


        #. Check if the recovery callback has been called

           **Description**

              - Call ``OpenKeyValueStorage(insKvs1)``
              - Check if the recovery callback has been called
              - Close the storage

           **Expected Result:**

              - ``OpenKeyValueStorage()`` is successful
              - Recovery callback has not been called
              - Storage is closed


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtRegisterRecoveryReportCallback`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary 'BtRegisterRecoveryReportCallback' with filter 'FS' was successful``
            - Output: ``Execution of the binary 'BtRegisterRecoveryReportCallback' with filter 'KVS' was successful``
            - File ``BtRegisterRecoveryReportCallback_FS.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRegisterRecoveryReportCallback_KVS.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRegisterRecoveryReportCallback_FS_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 7 tests.``
            - File ``BtRegisterRecoveryReportCallback_KVS_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 4 tests.``
