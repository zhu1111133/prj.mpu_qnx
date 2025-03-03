.. test_spec:: BtResourceManagement
   :id: TS_BINARY_RESOURCE_MANAGEMENT
   :status: accepted
   :tests: BP_ARA_PER, SB_LIB_RB_PER,
           SWS_PER_00320, SWS_PER_00321, SWS_PER_00472,
           SC_PER_PIPELINE, SC_PER_FILE_STORAGE, SC_PER_RESOURCE_MANAGEMENT,
           PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01079, PER_TPS_MANI_01067,
           PER_TPS_MANI_01138, PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01142, PER_TPS_MANI_01144, PER_TPS_MANI_01146, PER_TPS_MANI_01149, PER_TPS_MANI_01150, PER_TPS_MANI_01160, PER_TPS_MANI_01194,
           PER_TPS_MANI_01205, PER_TPS_MANI_01206,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_RESOURCE_MANAGEMENT_GET_SIZE_OF_STORAGE_1,
                  TR_BINARY_RESOURCE_MANAGEMENT_GET_SIZE_OF_STORAGE_2,
                  TR_BINARY_RESOURCE_MANAGEMENT_GET_SIZE_OF_STORAGE_3,
                  TR_BINARY_RESOURCE_MANAGEMENT_GET_SIZE_OF_STORAGE_4,
                  TR_BINARY_RESOURCE_MANAGEMENT_GET_SIZE_OF_STORAGE_5,
                  TR_BINARY_RESOURCE_MANAGEMENT_GET_SIZE_OF_STORAGE_6,
                  TR_BINARY_RESOURCE_MANAGEMENT_GET_SIZE_OF_STORAGE_7,
                  TR_BINARY_RESOURCE_MANAGEMENT_GET_SIZE_OF_STORAGE_8,
                  TR_BINARY_RESOURCE_MANAGEMENT_GET_SIZE_OF_STORAGE_9,
                  TR_BINARY_RESOURCE_MANAGEMENT_GET_SIZE_OF_STORAGE_10,
                  TR_BINARY_RESOURCE_MANAGEMENT_GET_SIZE_OF_STORAGE_11,
                  TR_BINARY_RESOURCE_MANAGEMENT_GET_SIZE_OF_STORAGE_12,
                  TR_BINARY_RESOURCE_MANAGEMENT_GET_SIZE_OF_STORAGE_13,
                  TR_BINARY_RESOURCE_MANAGEMENT_RECOVER_ALL_FILES_1,
                  TR_BINARY_RESOURCE_MANAGEMENT_RECOVER_KEY_VALUE_STORAGE_1,
                  TR_BINARY_RESOURCE_MANAGEMENT_RESET_ALL_FILES_1,
                  TR_BINARY_RESOURCE_MANAGEMENT_RESET_FILE_1,
                  TR_BINARY_RESOURCE_MANAGEMENT_RESET_KEY_1,
                  TR_BINARY_RESOURCE_MANAGEMENT_RESET_KEY_VALUE_STORAGE_1
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      Validate that key value storage and file storage always use MinimumSustainedSize and MaximumSustainedSize
      The following usage scenarios have been identified and will be tested:

      - Scenario 1: If MinimumSize of KeyValueStorage is defined and KeyValueStorage is empty, confirm that the storage size is MinimumSize
      - Scenario 2: If MinimumSize and MaximumSize of KeyValueStorage are defined, confirm that MinimumSize and MaximumSize are guaranteed
      - Scenario 3: If MaximumSize of KeyValueStorage is defined and MinimumSize of KeyValueStorage is not, confirm that the MinimumSize is not guaranteed and the MaximumSize is guaranteed
      - Scenario 4: If MinimumSize of KeyValueStorage is defined and MaximumSize of KeyValueStorage is not, confirm that the MinimumSize is guaranteed and the MaximumSize is not guaranteed
      - Scenario 5: When CRC is set only in one KeyValueStorage and the same data is written to two KeyValueStorages, confirm that the size of KeyValueStorage with CRC setting is larger.(Confirm that the CRC file size is managed by RsourceManagement)
      - Scenario 6: If MinimumSize of FileStorage is defined and FileStorage is empty, confirm that the storage size is MinimumSize
      - Scenario 7: If MinimumSize and MaximumSize of FileStorage are defined, confirm that MinimumSize and MaximumSize are guaranteed
      - Scenario 8: If MaximumSize of FileStorage is defined and MinimumSize of FileStorage is not, confirm that the MinimumSize is not guaranteed and the MaximumSize is guaranteed
      - Scenario 9: If MinimumSize of FileStorage is defined and MaximumSize of FileStorage is not, confirm that the MinimumSize is guaranteed and the MaximumSize is not guaranteed
      - Scenario 10: When CRC is set only in one FileStorage and the same data is written to two FileStorages, confirm that the size of FileStorage with CRC setting is larger.(Confirm that the CRC file size is managed by RsourceManagement)
      - Scenario 11: Confirm that the size managed by ResourceManagement matches the actual size when multiple threads write to one FileStorage at the same time
      - Scenario 12: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverKeyValueStorage() for files that are corrupted redundancies
      - Scenario 13: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverKeyValueStorage() for files that are corrupted master and crc
      - Scenario 14: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverKeyValueStorage() for files that are corrupted master and one redundancy
      - Scenario 15: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverKeyValueStorage() for files that are corrupted master, crc and redundancies
      - Scenario 16: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetKey() for modified keys
      - Scenario 17: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetKeyValueStorage() for empty storage
      - Scenario 18: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetKeyValueStorage() for modified storage
      - Scenario 19: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverFile() for files that are corrupted all redundancies
      - Scenario 20: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverFile() for files that are corrupted master and crc
      - Scenario 21: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverFile() for files that are corrupted master and two of three redundancies
      - Scenario 22: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverFile() for files that are corrupted master and all redundancies
      - Scenario 23: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverFile() for files that are corrupted master, crc and all redundancies in case of no initial content
      - Scenario 24: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverAllFiles() for storage where multiple files are corrupted
      - Scenario 25: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetFile() for files that have initial content and their updateStrategy is not DELETE
      - Scenario 26: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetFile() for a file that has no initial content and its updateStrategy is DELETE
      - Scenario 27: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetFile() for a file whose initial content file was deleted
      - Scenario 28: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetAllFiles() for an empty storage
      - Scenario 29: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetAllFiles() for a modified storage
      - Scenario 30: Confirm that the size managed by ResourceManagement matches the actual size when ResetPersistency
      - Scenario 31: Confirm match between the storage size managed by ResourceManagement and the actual size after Call OpenFileWriteOnly(fileName, mode) with OpenMode::kTruncate

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation: Create the manifest
        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation for manifest1

           **Description**

              Create manifest with following content

              - AppDesign

                 - KVS

                   - Name: RM_KVS1 (Scenario 1, Scenario 2, Scenario 5, Scenario 30)

                      Redundancy: M-out-of-N (M=3, N=5), CRC_J1850

                      MinimumSustainedSize: 614400

                      MaximumAllowedSize: 1800000

                      Path: ``/opt/vrte/apps/BtResourceManagement/var/rmkvs1``

                      UpdateStrategy: KEEP_EXISTING

                      Port type: Read-write

                      Storage.version = 1.0.0-0

                      ============  ================  ==============
                      Name          Value             UpdateStrategy
                      ============  ================  ==============
                           -            no entry            -
                      ============  ================  ==============

                   - Name: RM_NoMin_KVS1 (Scenario 3)

                      Redundancy: M-out-of-N (M=3, N=5), CRC_J1850

                      MinimumSustainedSize: none

                      MaximumAllowedSize: 1800000

                      Path: ``/opt/vrte/apps/BtResourceManagement/var/rm_nominkvs1``

                      UpdateStrategy: KEEP_EXISTING

                      Port type: Read-write

                      Storage.version = 1.0.0-0

                      ============  ================  ==============
                      Name          Value             UpdateStrategy
                      ============  ================  ==============
                           -            no entry            -
                      ============  ================  ==============

                   - Name: RM_NoMax_KVS1 (Scenario 4)

                      Redundancy: M-out-of-N (M=3, N=5), CRC_J1850

                      MinimumSustainedSize: 614400

                      MaximumAllowedSize: none

                      Path: ``/opt/vrte/apps/BtResourceManagement/var/rm_nomaxkvs1``

                      UpdateStrategy: KEEP_EXISTING

                      Port type: Read-write

                      Storage.version = 1.0.0-0

                      ============  ================  ==============
                      Name          Value             UpdateStrategy
                      ============  ================  ==============
                           -            no entry            -
                      ============  ================  ==============

                   - Name: RM_NO_CRC_KVS1 (Scenario 5)

                      Redundancy: M-out-of-N (M=3, N=5)

                      MinimumSustainedSize: 614400

                      MaximumAllowedSize: 1800000

                      Path: ``/opt/vrte/apps/BtResourceManagement/var/rm_nocrckvs1``

                      UpdateStrategy: KEEP_EXISTING

                      Port type: Read-write

                      Storage.version = 1.0.0-0

                      ============  ================  ==============
                      Name          Value             UpdateStrategy
                      ============  ================  ==============
                           -            no entry            -
                      ============  ================  ==============

                   - Name: RRKeyValueStorage1 (from Scenario 12 to Scenario 18)

                      Redundancy: M-out-of-N (M=2, N=3), CRC_ETHERNET

                      MinimumSustainedSize: 1024

                      MaximumAllowedSize: none

                      Path: ``/opt/vrte/apps/BtResourceManagement/var/resetrecoverkvs1``

                      UpdateStrategy: KEEP_EXISTING

                      Port type: Read-write

                      Storage.version = 1.0.0-0

                      ============  ================  ==============
                      Name          Value             UpdateStrategy
                      ============  ================  ==============
                      Key1_i8       -127              KEEP_EXISTING
                      Key2_i16      -32767            KEEP_EXISTING
                      Key3_i32      -100000           KEEP_EXISTING
                      Key4_u8           no entry      DELETE
                      Key5_u16          no entry      DELETE
                      Key6_u32          no entry      DELETE
                      Key7_float    100.23456         OVERWRITE
                      Key8_double   400.345647368568  OVERWRITE
                      Key9_bool     TRUE              OVERWRITE
                      Key10_string  "Test String"
                      ============  ================  ==============

                 - FS

                   - Name: RM_FileStorage1 (Scenario 6, Scenario 7, Scenario 10, Scenario 30, Scenario 31)

                      Redundancy: M-out-of-N (M=3, N=5), CRC_J1850

                      MinimumSustainedSize: 80000

                      MaximumAllowedSize: 220000

                      Path: ``/opt/vrte/apps/BtResourceManagement/var/rmfs1``

                      UpdateStrategy: KEEP_EXISTING

                      Port type: Read-write

                      Storage.version = 1.0.0-0

                      ========  ============================================  ================
                      Filename  Initial content                               UpdateStrategy
                      ========  ============================================  ================
                         -                       no files                            -
                      ========  ============================================  ================

                   - Name: RM_NoMin_FileStorage1 (Scenario 8)

                      Redundancy: M-out-of-N (M=3, N=5), CRC_J1850

                      MinimumSustainedSize: none

                      MaximumAllowedSize: 220000

                      Path: ``/opt/vrte/apps/BtResourceManagement/var/rm_nominfs1``

                      UpdateStrategy: KEEP_EXISTING

                      Port type: Read-write

                      Storage.version = 1.0.0-0

                      ========  ============================================  ================
                      Filename  Initial content                               UpdateStrategy
                      ========  ============================================  ================
                         -                       no files                            -
                      ========  ============================================  ================

                   - Name: RM_NoMax_FileStorage1 (Scenario 9)

                      Redundancy: M-out-of-N (M=3, N=5), CRC_J1850

                      MinimumSustainedSize: 900000

                      MaximumAllowedSize: none

                      Path: ``/opt/vrte/apps/BtResourceManagement/var/rm_nomaxfs1``

                      UpdateStrategy: KEEP_EXISTING

                      Port type: Read-write

                      Storage.version = 1.0.0-0

                      ========  ============================================  ================
                      Filename  Initial content                               UpdateStrategy
                      ========  ============================================  ================
                         -                       no files                            -
                      ========  ============================================  ================

                   - Name: RM_NO_CRC_FileStorage1 (Scenario 10)

                      Redundancy: M-out-of-N (M=3, N=5)

                      MinimumSustainedSize: 90000

                      MaximumAllowedSize: 220000

                      Path: ``/opt/vrte/apps/BtResourceManagement/var/rm_nocrcfs1``

                      UpdateStrategy: KEEP_EXISTING

                      Port type: Read-write

                      Storage.version = 1.0.0-0

                      ========  ============================================  ================
                      Filename  Initial content                               UpdateStrategy
                      ========  ============================================  ================
                         -                       no files                            -
                      ========  ============================================  ================

                   - Name: RM_WM_FileStorage1 (Scenario 11)

                      Redundancy: M-out-of-N (M=2, N=3), CRC_J1850

                      MinimumSustainedSize: 30000

                      MaximumAllowedSize: 440000

                      Path: ``/opt/vrte/apps/BtResourceManagement/var/rm_wmfs1``

                      UpdateStrategy: KEEP_EXISTING

                      Port type: Read-write

                      Storage.version = 1.0.0-0

                      ========  ============================================  ================
                      Filename  Initial content                               UpdateStrategy
                      ========  ============================================  ================
                         -                       no files                            -
                      ========  ============================================  ================

                   - Name: iRecoverFileStorage1 (from Scenario 19 to Scenario 24)

                      Redundancy: M-out-of-N (M=2, N=3), CRC_ETHERNET

                      MinimumSustainedSize: none

                      MaximumAllowedSize: none

                      Path: ``/opt/vrte/apps/BtResourceManagement/var/recoverfs1``

                      Storage.version: 1.0.0-0

                      UpdateStrategy: KEEP_EXISTING

                      Port type: Read-write

                      ========  =======================================================   ==============
                      Filename  Initial content                                           UpdateStrategy
                      ========  =======================================================   ==============
                      File1     /opt/vrte/apps/BtResourceManagement/per/initFiles/init1   OVERWRITE
                      ========  =======================================================   ==============

                      The initial content of the files "init1" shall be
                      ``Installed content for initial content File 1``

                   - Name: iResetFileStorage1 (from Scenario 25 to Scenario 27)

                      Redundancy: none

                      MinimumSustainedSize: none

                      MaximumAllowedSize: none

                      Path: ``/opt/vrte/apps/BtResourceManagement/var/resetfs1``

                      Storage.version: 1.0.0-0

                      UpdateStrategy: KEEP_EXISTING

                      Port type: Read-write

                      ========  =======================================================  ==============
                      Filename  Initial content                                          UpdateStrategy
                      ========  =======================================================  ==============
                      File1     /opt/vrte/apps/BtResourceManagement/per/initFiles/init1  OVERWRITE
                      File2     /opt/vrte/apps/BtResourceManagement/per/initFiles/init2  KEEP_EXISTING
                      File3                      no files                                DELETE
                      ========  =======================================================  ==============

                      The initial content of the files "init1", "init2" and "init3" shall be
                      ``Initial content in file<N>`` (<N> is the number of the file)

                   - Name: iResetAllFileStorage1 (from Scenario 28 to Scenario 29)

                      Redundancy: none

                      MinimumSustainedSize: none

                      MaximumAllowedSize: none

                      Path: ``/opt/vrte/apps/BtResourceManagement/var/resetallfs1``

                      Storage.version: 1.0.0-0

                      UpdateStrategy: KEEP_EXISTING

                      Port type: Read-write

                      ========  =======================================================  ==============
                      Filename  Initial content                                          UpdateStrategy
                      ========  =======================================================  ==============
                      File1     /opt/vrte/apps/BtResourceManagement/per/initFiles/init1
                      File2     /opt/vrte/apps/BtResourceManagement/per/initFiles/init2  KEEP_EXISTING
                      File3     /opt/vrte/apps/BtResourceManagement/per/initFiles/init3  OVERWRITE
                      File4                      no files                                DELETE
                      ========  =======================================================  ==============

                      The initial content of the files "init1", "init2" and "init3" shall be
                      ``Initial content in file<N>`` (<N> is the number of the file)

           **Expected Result:**

              Manifest exists

        #. Delete application data ( exclude from Scenario 1 to Scenario 11 )

           **Description**

              - ``/opt/vrte/apps/BtResourceManagement/var``
              - ``/opt/vrte/apps/BtResourceManagement/per``
              - ``/opt/vrte/dynamic/apps/BtResourceManagement``
              - ``/opt/vrte/str-aap-ara-per/var/BtResourceManagement``

           **Expected Result:**

              No data is stored for the application

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Create instance specifier ( exclude from Scenario 1 to Scenario 11 )

           **Description**

              Create the required instance specifier with the following function:

              - ``insKvs1Res = InstanceSpecifier::Create("RRKeyValueStorage1")``          (from Scenario 12 to Scenario 18)
              - ``insRecoverFs1Res = InstanceSpecifier::Create("RecoverFileStorage1")``   (from Scenario 19 to Scenario 29)
              - ``insResetFs1Res = InstanceSpecifier::Create("ResetFileStorage1")``       (from Scenario 19 to Scenario 29)
              - ``insResetAllFs1Res = InstanceSpecifier::Create("ResetAllFileStorage1")`` (from Scenario 19 to Scenario 29)

           **Expected Result**

              Function is successful

        #. Calculate directory size according to file system ( from Scenario 1 to Scenario 11 )

           **Description**

              - Create a temporary directory and get the directory size
              - Delete temporary directory

           **Expected Result**

              Function is successful


      - Scenario 1: If MinimumSize of KeyValueStorage is defined and KeyValueStorage is empty, confirm that the storage size is MinimumSize

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              - ``instSpec = InstanceSpecifier("RM_KVS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(instSpec)``

           **Expected Result**

              Function is successful

        #. Sync the changes

           **Description**

              Call ``SyncToStorage()`` on KeyValueStorage object kvs1

           **Expected Result**

              Function is successful

        #. Close KeyValueStorage

           **Description**

              Close KeyValueStorage by destructing the SharedHandle<KeyValueStorage> object

           **Expected Result**

              The KeyValueStorage is not open

        #. Get the size of KeyValueStorage and Confirm that the size of KeyValueStorage is MinimumSize

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(instSpec)``
              - Confirm that the size of KeyValueStorage is MinimumSize

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize(instSpec)`` is successful and returns the size of KeyValueStorage
              - Size of KeyValueStorage is the same value as MinimumSize


      - Scenario 2: If MinimumSize and MaximumSize of KeyValueStorage are defined, confirm that MinimumSize and MaximumSize are guaranteed

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              - ``instSpec = InstanceSpecifier("RM_KVS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(instSpec)``

           **Expected Result**

              Function is successful

        #. Sync the changes

           **Description**

              Call ``SyncToStorage()`` on KeyValueStorage object kvs1

           **Expected Result**

              Function is successful

        #. LOOP start

        #. Set new keys

           **Description**

              - Call ``SetValue()`` for key-value "Key0, 0" ~ "Key999, 999" on KeyValueStorage object kvs1
              - Call ``SyncToStorage()`` on KeyValueStorage object kvs1

           **Expected Result**

              - ``SetValue()`` is successful
              - Write keys 1000 times repeatedly with ``SetValue(keyName, static_cast<uint32_t>(index))``
                - Key[0,999] = [0,999]

        #. Get the size of KeyValueStorage

           **Description**

              Call ``GetCurrentKeyValueStorageSize(instSpec)``

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize(instSpec)`` is successful and returns the size of KeyValueStorage

        #. Confirm that MinimumSize is guaranteed (Loop count [0,1])

           **Description**

              - Check the result of ``SyncToStorage()``
              - Confirm that the size of KeyValueStorage is MinimumSize

           **Expected Result**

              - ``SyncToStorage()`` is successful
              - Size of KeyValueStorage is the same value as MinimumSize

        #. Confirm that Storage size is increase (Loop count [2,7])

           **Description**

              - Check the result of ``SyncToStorage()``
              - Confirm that the size of KeyValueStorage is larger than previous loop
              - Confirm that the size of KeyValueStorage is larger than MinimumSize
              - Confirm that the size of KeyValueStorage is smaller than MaximumSize

           **Expected Result**

              - ``SyncToStorage()`` is successful
              - Size of KeyValueStorage is larger than previous loop
              - Size of KeyValueStorage is larger than MinimumSize
              - Size of KeyValueStorage is smaller than MaximumSize

        #. Confirm that SyncToStorage fails if the storage size exceeds the MaximumSize (Loop count [8,9])

           **Description**

              - Check the result of ``SyncToStorage()``
              - Confirm that the size of KeyValueStorage is same as previous loop

           **Expected Result**

              - ``SyncToStorage()`` fails and returns ``ara::per::PerErrc::kOutOfStorageSpace``
              - Size of KeyValueStorage is same as previous loop
              - Size of KeyValueStorage is smaller than or equal to MaximumSize

        #. goto LOOP until it loops 10 times

        #. Call RemoveAllKeys

           **Description**

              Call ``RemoveAllKeys()`` on KeyValueStorage object kvs1

           **Expected Result**

              Function is successful

        #. Sync the changes

           **Description**

              Call ``SyncToStorage()`` on KeyValueStorage object kvs1

           **Expected Result**

              Function is successful

        #. Close KeyValueStorage

           **Description**

              Close KeyValueStorage by destructing the SharedHandle<KeyValueStorage> object

           **Expected Result**

              The KeyValueStorage is not open

        #. Get the size of KeyValueStorage and Confirm that the size of KeyValueStorage is MinimumSize

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(instSpec)``
              - Confirm that the size of KeyValueStorage is MinimumSize

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize(instSpec)`` is successful and returns the size of KeyValueStorage
              - Size of KeyValueStorage is the same value as MinimumSize


      - Scenario 3: If MaximumSize of KeyValueStorage is defined and MinimumSize of KeyValueStorage is not, confirm that the MinimumSize is not guaranteed and the MaximumSize is guaranteed

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              - ``instSpec = InstanceSpecifier("RM_NoMin_KVS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(instSpec)``

           **Expected Result**

              Function is successful

        #. Sync the changes

           **Description**

              Call ``SyncToStorage()`` on KeyValueStorage object kvs1

           **Expected Result**

              Function is successful

        #. Get the size of KeyValueStorage

           **Description**

              Call ``GetCurrentKeyValueStorageSize(instSpec)``

           **Expected Result**

              ``GetCurrentKeyValueStorageSize(instSpec)`` is successful and returns the size of KeyValueStorage

        #. LOOP start

        #. Set new keys

           **Description**

              - Call ``SetValue()`` for key-value "Key0, 0" ~ "Key999, 999" on KeyValueStorage object kvs1
              - Call ``SyncToStorage()`` on KeyValueStorage object kvs1

           **Expected Result**

              - ``SetValue()`` is successful
              - Write keys 1000 times repeatedly with ``SetValue(keyName, static_cast<uint32_t>(index))``
                - Key[0,999] = [0,999]

        #. Get the size of KeyValueStorage

           **Description**

              Call ``GetCurrentKeyValueStorageSize(instSpec)``

           **Expected Result**

              ``GetCurrentKeyValueStorageSize(instSpec)`` is successful and returns the size of KeyValueStorage

        #. Confirm that MinimumSize is not guaranteed (Loop count [0,1])

           **Description**

              - Check the result of ``SyncToStorage()``
              - Confirm that the size of KeyValueStorage is smaller than MinimumSize

           **Expected Result**

              - ``SyncToStorage()`` is successful
              - Size of KeyValueStorage is smaller than MinimumSize

        #. Confirm that Storage size is increase (Loop count [2,7])

           **Description**

              - Check the result of ``SyncToStorage()``
              - Confirm that the size of KeyValueStorage is larger than previous loop
              - Confirm that the size of KeyValueStorage is larger than MinimumSize
              - Confirm that the size of KeyValueStorage is smaller than MaximumSize

           **Expected Result**

              - ``SyncToStorage()`` is successful
              - Size of KeyValueStorage is larger than previous loop
              - Size of KeyValueStorage is larger than MinimumSize
              - Size of KeyValueStorage is smaller than MaximumSize

        #. Confirm that SyncToStorage fails if the storage size exceeds the MaximumSize (Loop count [8,9])

           **Description**

              - Check the result of ``SyncToStorage()``
              - Confirm that the size of KeyValueStorage is same as previous loop

           **Expected Result**

              - ``SyncToStorage()`` fails and returns ``ara::per::PerErrc::kOutOfStorageSpace``
              - Size of KeyValueStorage is same as previous loop
              - Size of KeyValueStorage is smaller than or equal to MaximumSize

        #. goto LOOP until it loops 10 times

        #. Call RemoveAllKeys

           **Description**

              Call ``RemoveAllKeys()`` on KeyValueStorage object kvs1

           **Expected Result**

              Function is successful

        #. Sync the changes

           **Description**

              Call ``SyncToStorage()`` on KeyValueStorage object kvs1

           **Expected Result**

              Function is successful

        #. Close KeyValueStorage

           **Description**

              Close KeyValueStorage by destructing the SharedHandle<KeyValueStorage> object

           **Expected Result**

              The KeyValueStorage is not open

        #. Get the size of KeyValueStorage and Confirm that the size of KeyValueStorage is smaller than MinimumSize

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(instSpec)``
              - Confirm that the size of KeyValueStorage is smaller than MinimumSize

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize(instSpec)`` is successful and returns the size of KeyValueStorage
              - Size of KeyValueStorage is smaller than MinimumSize


      - Scenario 4: If MinimumSize of KeyValueStorage is defined and MaximumSize of KeyValueStorage is not, confirm that the MinimumSize is guaranteed and the MaximumSize is not guaranteed

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              - ``instSpec = InstanceSpecifier("RM_NoMax_KVS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(instSpec)``

           **Expected Result**

              Function is successful

        #. Sync the changes

           **Description**

              Call ``SyncToStorage()`` on KeyValueStorage object kvs1

           **Expected Result**

              Function is successful

        #. Get the size of KeyValueStorage

           **Description**

              Call ``GetCurrentKeyValueStorageSize(instSpec)``

           **Expected Result**

              ``GetCurrentKeyValueStorageSize(instSpec)`` is successful and returns the size of KeyValueStorage

        #. LOOP start

        #. Set new keys

           **Description**

              - Call ``SetValue()`` for key-value "Key0, 0" ~ "Key999, 999" on KeyValueStorage object kvs1
              - Call ``SyncToStorage()`` on KeyValueStorage object kvs1

           **Expected Result**

              - ``SetValue()`` is successful
              - Write keys 1000 times repeatedly with ``SetValue(keyName, static_cast<uint32_t>(index))``
                - Key[0,999] = [0,999]

        #. Get the size of KeyValueStorage

           **Description**

              Call ``GetCurrentKeyValueStorageSize(instSpec)``

           **Expected Result**

              ``GetCurrentKeyValueStorageSize(instSpec)`` is successful and returns the size of KeyValueStorage

        #. Confirm that MinimumSize is guaranteed (Loop count [0,1])

           **Description**

              - Check the result of ``SyncToStorage()``
              - Confirm that the size of KeyValueStorage is MinimumSize

           **Expected Result**

              - ``SyncToStorage()`` is successful
              - Size of KeyValueStorage is the same value as MinimumSize

        #. Confirm that Storage size is increase (Loop count [2,7])

           **Description**

              - Check the result of ``SyncToStorage()``
              - Confirm that the size of KeyValueStorage is larger than previous loop
              - Confirm that the size of KeyValueStorage is larger than MinimumSize
              - Confirm that the size of KeyValueStorage is smaller than MaximumSize

           **Expected Result**

              - ``SyncToStorage()`` is successful
              - Size of KeyValueStorage is larger than previous loop
              - Size of KeyValueStorage is larger than MinimumSize
              - Size of KeyValueStorage is smaller than MaximumSize

        #. Confirm that MaximumSize is not guaranteed (Loop count [8,9])

           **Description**

              - Check the result of ``SyncToStorage()``
              - Confirm that the size of KeyValueStorage is larger than previous loop
              - Confirm that the size of KeyValueStorage is larger than MaximumSize

           **Expected Result**

              - ``SyncToStorage()`` is successful
              - Size of KeyValueStorage is larger than previous loop
              - Size of KeyValueStorage is larger than MaximumSize

        #. goto LOOP until it loops 10 times

        #. Call RemoveAllKeys

           **Description**

              Call ``RemoveAllKeys()`` on KeyValueStorage object kvs1

           **Expected Result**

              Function is successful

        #. Sync the changes

           **Description**

              Call ``SyncToStorage()`` on KeyValueStorage object kvs1

           **Expected Result**

              Function is successful

        #. Close KeyValueStorage

           **Description**

              Close KeyValueStorage by destructing the SharedHandle<KeyValueStorage> object

           **Expected Result**

              The KeyValueStorage is not open

        #. Get the size of KeyValueStorage and Confirm that the size of KeyValueStorage is MinimumSize

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(instSpec)``
              - Confirm that the size of KeyValueStorage is MinimumSize

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize(instSpec)`` is successful and returns the size of KeyValueStorage
              - Size of KeyValueStorage is the same value as MinimumSize


      - Scenario 5: When CRC is set only in one KeyValueStorage and the same data is written to two KeyValueStorages, confirm that the size of KeyValueStorage with CRC setting is larger.(Confirm that the CRC file size is managed by RsourceManagement)

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifiers

           **Description**

              Create the required instance specifiers with the following function:

              - ``instSpec1 = InstanceSpecifier("RM_KVS_R_Port1")``
              - ``instSpec2 = InstanceSpecifier("RM_NO_CRC_KVS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Open KeyValueStorages

           **Description**

              - Call ``OpenKeyValueStorage(instSpec1)``
              - Call ``OpenKeyValueStorage(instSpec2)``

           **Expected Result**

              Function is successful

        #. Sync the changes

           **Description**

              - Call ``SyncToStorage()`` on KeyValueStorage object kvs1
              - Call ``SyncToStorage()`` on KeyValueStorage object kvs2

           **Expected Result**

              Function is successful

        #. LOOP start

        #. Set new keys

           **Description**

              - Call ``SetValue()`` for key-value "Key0, 0" ~ "Key999, 999" on KeyValueStorage object kvs1
              - Call ``SetValue()`` for key-value "Key0, 0" ~ "Key999, 999" on KeyValueStorage object kvs2
              - Call ``SyncToStorage()`` on KeyValueStorage object kvs1
              - Call ``SyncToStorage()`` on KeyValueStorage object kvs2

           **Expected Result**

              - ``SetValue()`` is successful
              - Write keys 1000 times repeatedly with ``SetValue(keyName, static_cast<uint32_t>(index))``
                - Key[0,999] = [0,999]
              - ``SyncToStorage()`` is successful

        #. goto LOOP until it loops 5 times

        #. Close KeyValueStorages

           **Description**

              Close KeyValueStorage by destructing the SharedHandle<KeyValueStorage> object

           **Expected Result**

              The KeyValueStorage is not open

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(instSpec1)`` (the storage size of RM_KVS1 managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rmkvs1")`` (the storage size of RM_KVS1 from file system)
              - Call ``GetCurrentKeyValueStorageSize(instSpec2)`` (the storage size of RM_NO_CRC_KVS1 managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rm_nocrckvs1")`` (the storage size of RM_NO_CRC_KVS1 from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

        #. Get the size of RM_KVS1 & RM_NO_CRC_KVS1 and Confirm that the size of RM_KVS1(with CRC) is larger than the size of RM_NO_CRC_KVS1(without CRC)

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(instSpec1)``
              - Call ``GetCurrentKeyValueStorageSize(instSpec2)``
              - Confirm that the size of RM_KVS1 is larger than the size of RM_NO_CRC_KVS1

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - The size of RM_KVS1 is larger than the size of RM_NO_CRC_KVS1


      - Scenario 6: If MinimumSize of FileStorage is defined and FileStorage is empty, confirm that the storage size is MinimumSize

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              - ``instSpec = InstanceSpecifier("RM_FS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(instSpec)``

           **Expected Result**

              Function is successful

        #. Close FileStorage

           **Description**

              Close FileStorage by destructing the SharedHandle<FileStorage> object

           **Expected Result**

              The FileStorage is not open

        #. Get the size of FileStorage and Confirm that the size of FileStorage is MinimumSize

           **Description**

              - Call ``GetCurrentFileStorageSize(instSpec)``
              - Confirm that the size of FileStorage is MinimumSize

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize(instSpec)`` is successful and returns the size of FileStorage
              - Size of FileStorage is the same value as MinimumSize


      - Scenario 7: If MinimumSize and MaximumSize of FileStorage are defined, confirm that MinimumSize and MaximumSize are guaranteed

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              - ``instSpec = InstanceSpecifier("RM_FS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(instSpec)``

           **Expected Result**

              Function is successful

        #. Get the size of FileStorage

           **Description**

              Call ``GetCurrentFileStorageSize(instSpec)``

           **Expected Result**

              ``GetCurrentFileStorageSize(instSpec)`` is successful and returns the size of FileStorage

        #. Open file write only

           **Description**

              Call ``OpenFileWriteOnly(File1)`` on FileStorage object fs1

           **Expected Result**

              Function is successful

        #. LOOP start

        #. Write content

           **Description**

              - Call ``WriteText`` with some bytes on ReadWriteAccessor object file_w
              - Call ``SyncToFile`` on ReadWriteAccessor object file_w

           **Expected Result**

              ``SyncToFile()`` is successful

        #. Get the size of FileStorage

           **Description**

              Call ``GetCurrentFileStorageSize(instSpec)``

           **Expected Result**

              GetCurrentFileStorageSize is successful and returns the size of FileStorage

        #. Confirm that MinimumSize is guaranteed (Loop count [0,1])

           **Description**

              - Check the result of ``WriteText()``
              - Confirm that the size of FileStorage is MinimumSize

           **Expected Result**

              - ``WriteText()`` is successful
              - Size of FileStorage is the same value as MinimumSize

        #. Confirm that Storage size is increase (Loop count [2,7])

           **Description**

              - Check the result of ``WriteText()``
              - Confirm that the size of FileStorage is larger than previous loop
              - Confirm that the size of FileStorage is larger than MinimumSize
              - Confirm that the size of FileStorage is smaller than MaximumSize

           **Expected Result**

              - ``WriteText()`` is successful
              - Size of FileStorage is larger than previous loop
              - Size of FileStorage is larger than MinimumSize
              - Size of FileStorage is smaller than MaximumSize

        #. Confirm that WriteText fails if the storage size exceeds the MaximumSize (Loop count [8,9])

           **Description**

              - Check the return value of ``WriteText()``
              - Confirm that the size of FileStorage is same as previous loop

           **Expected Result**

              - ``WriteText()`` fails and returns ``ara::per::PerErrc::kOutOfStorageSpace``
              - Size of FileStorage is same as previous loop
              - Size of FileStorage is smaller than or equal to MaximumSize

        #. goto LOOP until it loops 10 times

        #. Close FileStorage

           **Description**

              Close FileStorage by destructing the SharedHandle<FileStorage> object

           **Expected Result**

              The FileStorage is not open

        #. Reset all files in FileStorage

           **Description**

              Call ``ResetAllFiles``

           **Expected Result**

              Function is successful

        #. Get the size of FileStorage and Confirm that the size of FileStorage is MinimumSize

           **Description**

              - Call ``GetCurrentFileStorageSize(instSpec)``
              - Confirm that the size of FileStorage is MinimumSize

           **Expected Result**

              - GetCurrentFileStorageSize is successful and returns the size of FileStorage
              - Size of FileStorage is the same value as MinimumSize


      - Scenario 8: If MaximumSize of FileStorage is defined and MinimumSize of FileStorage is not, confirm that the MinimumSize is not guaranteed and the MaximumSize is guaranteed

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              - ``instSpec = InstanceSpecifier("RM_NoMin_FS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(instSpec)``

           **Expected Result**

              Function is successful

        #. Get the size of FileStorage

           **Description**

              Call ``GetCurrentFileStorageSize(instSpec)``

           **Expected Result**

              ``GetCurrentFileStorageSize(instSpec)`` is successful and returns the size of FileStorage

        #. Open file write only

           **Description**

              Call ``OpenFileWriteOnly(File1)`` on FileStorage object fs1

           **Expected Result**

              Function is successful

        #. LOOP start

        #. Write content

           **Description**

              - Call ``WriteText`` with some bytes on ReadWriteAccessor object file_w
              - Call ``SyncToFile`` on ReadWriteAccessor object file_w

           **Expected Result**

              ``SyncToFile()`` is successful

        #. Get the size of FileStorage

           **Description**

              Call ``GetCurrentFileStorageSize(instSpec)``

           **Expected Result**

              GetCurrentFileStorageSize is successful and returns the size of FileStorage

        #. Confirm that MinimumSize is not guaranteed (Loop count [0,1])

           **Description**

              - Check the result of ``WriteText()``
              - Confirm that the size of FileStorage is smaller than MinimumSize

           **Expected Result**

              - ``WriteText()`` is successful
              - Size of FileStorage is smaller than MinimumSize

        #. Confirm that Storage size is increase (Loop count [2,7])

           **Description**

              - Check the result of ``WriteText()``
              - Confirm that the size of FileStorage is larger than previous loop
              - Confirm that the size of FileStorage is larger than MinimumSize
              - Confirm that the size of FileStorage is smaller than MaximumSize

           **Expected Result**

              - ``WriteText()`` is successful
              - Size of FileStorage is larger than previous loop
              - Size of FileStorage is larger than MinimumSize
              - Size of FileStorage is smaller than MaximumSize

        #. Confirm that WriteText fails if the storage size exceeds the MaximumSize (Loop count [8,9])

           **Description**

              - Check the return value of ``WriteText()``
              - Confirm that the size of FileStorage is same as previous loop

           **Expected Result**

              - ``WriteText()`` fails and returns ``ara::per::PerErrc::kOutOfStorageSpace``
              - Size of FileStorage is same as previous loop
              - Size of FileStorage is smaller than or equal to MaximumSize

        #. goto LOOP until it loops 10 times

        #. Close FileStorage

           **Description**

              Close FileStorage by destructing the SharedHandle<FileStorage> object

           **Expected Result**

              The FileStorage is not open

        #. Reset all files in FileStorage

           **Description**

              Call ``ResetAllFiles``

           **Expected Result**

              Function is successful

        #. Get the size of FileStorage and Confirm that the size of FileStorage is smaller than MinimumSize

           **Description**

              - Call ``GetCurrentFileStorageSize(instSpec)``
              - Confirm that the size of FileStorage is smaller than MinimumSize

           **Expected Result**

              - ``GetCurrentFileStorageSize(instSpec)`` is successful and returns the size of FileStorage
              - Size of FileStorage is smaller than MinimumSize


      - Scenario 9: If MinimumSize of FileStorage is defined and MaximumSize of FileStorage is not, confirm that the MinimumSize is guaranteed and the MaximumSize is not guaranteed

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              - ``instSpec = InstanceSpecifier("RM_NoMax_FS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(instSpec)``

           **Expected Result**

              Function is successful

        #. Get the size of FileStorage

           **Description**

              Call ``GetCurrentFileStorageSize(instSpec)``

           **Expected Result**

              ``GetCurrentFileStorageSize(instSpec)`` is successful and returns the size of FileStorage

        #. Open file write only

           **Description**

              Call ``OpenFileWriteOnly(File1)`` on FileStorage object fs1

           **Expected Result**

              Function is successful

        #. LOOP start

        #. Write content

           **Description**

              - Call ``WriteText`` with some bytes on ReadWriteAccessor object file_w
              - Call ``SyncToFile`` on ReadWriteAccessor object file_w

           **Expected Result**

              ``SyncToFile()`` is successful

        #. Get the size of FileStorage

           **Description**

              Call ``GetCurrentFileStorageSize(instSpec)``

           **Expected Result**

              GetCurrentFileStorageSize is successful and returns the size of FileStorage

        #. Confirm that MinimumSize is guaranteed (Loop count [0,1])

           **Description**

              - Check the result of ``WriteText()``
              - Confirm that the size of FileStorage is MinimumSize

           **Expected Result**

              - ``WriteText()`` is successful
              - Size of FileStorage is the same value as MinimumSize

        #. Confirm that Storage size is increase (Loop count [2,7])

           **Description**

              - Check the result of ``WriteText()``
              - Confirm that the size of FileStorage is larger than previous loop
              - Confirm that the size of FileStorage is larger than MinimumSize
              - Confirm that the size of FileStorage is smaller than MaximumSize

           **Expected Result**

              - ``WriteText()`` is successful
              - Size of FileStorage is larger than previous loop
              - Size of FileStorage is larger than MinimumSize
              - Size of FileStorage is smaller than MaximumSize

        #. Confirm that MaximumSize is not guaranteed (Loop count [8,9])

           **Description**

              - Check the result of ``WriteText()``
              - Confirm that the size of FileStorage is larger than previous loop
              - Confirm that the size of FileStorage is larger than MaximumSize

           **Expected Result**

              - ``WriteText()`` is successful
              - Size of FileStorage is larger than previous loop
              - Size of FileStorage is larger than MaximumSize

        #. goto LOOP until it loops 10 times

        #. Close FileStorage

           **Description**

              Close FileStorage by destructing the SharedHandle<FileStorage> object

           **Expected Result**

              The FileStorage is not open

        #. Reset all files in FileStorage

           **Description**

              Call ``ResetAllFiles``

           **Expected Result**

              Function is successful

        #. Get the size of FileStorage and Confirm that the size of FileStorage is MinimumSize

           **Description**

              - Call ``GetCurrentFileStorageSize(instSpec)``
              - Confirm that the size of FileStorage is MinimumSize

           **Expected Result**

              - GetCurrentFileStorageSize is successful and returns the size of FileStorage
              - Size of FileStorage is the same value as MinimumSize


      - Scenario 10: When CRC is set only in one FileStorage and the same data is written to two FileStorages, confirm that the size of FileStorage with CRC setting is larger.(Confirm that the CRC file size is managed by RsourceManagement)

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifiers

           **Description**

              Create the required instance specifiers with the following function:

              - ``instSpec1 = InstanceSpecifier("RM_FS_R_Port1")``
              - ``instSpec2 = InstanceSpecifier("RM_NO_CRC_FS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Open FileStorages

           **Description**

              - Call ``OpenFileStorage(instSpec1)``
              - Call ``OpenFileStorage(instSpec2)``

           **Expected Result**

              Function is successful

        #. Open file write only

           **Description**

              - Call ``OpenFileWriteOnly(File1)`` on FileStorage object fs1
              - Call ``OpenFileWriteOnly(File1)`` on FileStorage object fs2

           **Expected Result**

              Function is successful

        #. LOOP start

        #. Write content in RM_FileStorage1

           **Description**

              - Call ``WriteText`` with some bytes on ReadWriteAccessor object file_w
              - Call ``SyncToFile`` on ReadWriteAccessor object file_w

           **Expected Result**

              Function is successful

        #. Write content in RM_NO_CRC_FileStorage1

           **Description**

              - Call ``WriteText`` with some bytes on ReadWriteAccessor object file2_w
              - Call ``SyncToFile`` on ReadWriteAccessor object file2_w

           **Expected Result**

              Function is successful

        #. goto LOOP until it loops 5 times

        #. Close FileStorages

           **Description**

              Close FileStorage by destructing the SharedHandle<FileStorage> object

           **Expected Result**

              The FileStorage is not open

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(instSpec1)`` (the storage size of RM_FileStorage1 managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rmfs1")`` (the storage size of RM_FileStorage1 from file system)
              - Call ``GetCurrentFileStorageSize(instSpec2)`` (the storage size of RM_NO_CRC_FileStorage1 managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rm_nocrcfs1")`` (the storage size of RM_NO_CRC_FileStorage1 from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

        #. Get the size of RM_FileStorage1 & RM_NO_CRC_FileStorage1 and Confirm that the size of RM_FileStorage1(with CRC) is larger than the size of RM_NO_CRC_FileStorage1(without CRC)

           **Description**

              - Call ``GetCurrentFileStorageSize(instSpec1)``
              - Call ``GetCurrentFileStorageSize(instSpec2)``
              - Confirm that the size of RM_FileStorage1 is larger than the size of RM_NO_CRC_FileStorage1

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - The size of RM_FileStorage1 is larger than the size of RM_NO_CRC_FileStorage1


      - Scenario 11: Confirm that the size managed by ResourceManagement matches the actual size when multiple threads write to one FileStorage at the same time

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. testThread1 start

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              - ``instSpec = InstanceSpecifier("RM_WM_FS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(instSpec)``

           **Expected Result**

              Function is successful

        #. Open file write only

           **Description**

              Call ``OpenFileWriteOnly(File1)`` on FileStorage object fs

           **Expected Result**

              Function is successful

        #. LOOP start

        #. Write content

           **Description**

              Call ``WriteText`` with 4096 bytes on ReadWriteAccessor object file_w

           **Expected Result**

              Function is successful

        #. goto LOOP until it loops 10 times

        #. Close FileStorage

           **Description**

              Close FileStorage by destructing the SharedHandle<FileStorage> object

           **Expected Result**

              The FileStorage is not open

        #. testThread1 end

        #. testThread2 start

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              - ``instSpec = InstanceSpecifier("RM_WM_FS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(instSpec)``

           **Expected Result**

              Function is successful

        #. Open file write only

           **Description**

              Call ``OpenFileWriteOnly(File2)`` on FileStorage object fs

           **Expected Result**

              Function is successful

        #. LOOP start

        #. Write content

           **Description**

              Call ``WriteText`` with 2048 bytes on ReadWriteAccessor object file_w

           **Expected Result**

              Function is successful

        #. goto LOOP until it loops 10 times

        #. Close FileStorage

           **Description**

              Close FileStorage by destructing the SharedHandle<FileStorage> object

           **Expected Result**

              The FileStorage is not open

        #. testThread2 end

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(InstanceSpecifier("RM_WM_FS_R_Port1"))`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rm_wmfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 12: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverKeyValueStorage() for files that are corrupted redundancies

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

              Call ``SetValue()`` for key-value "Key1_i8, 0", "Key2_i16, 0xFF", "Key3_i32, 0" on KeyValueStorage object kvs

           **Expected Result**

              - Function is successful
              - Set the following value for keys:

                - Key1_i8 = 0
                - Key2_i16 = 255
                - Key3_i32 = 0

        #. Sync the changes

           **Description**

              - Call ``SyncToStorage()`` on KeyValueStorage object kvs
              - Close KeyValueStorage by destructing the SharedHandle<KeyValueStorage> object

           **Expected Result**

              Function is successful

        #. Corrupt all the redundant files

           **Description**

              Corrupt the content of the all redundant files

           **Expected Result**

              Redundant files 1,2 & 3 are corrupted

        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful

        #. Recover the KeyValueStorage

           **Description**

              Call ``RecoverKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(insKvs1)`` (the storage size of KeyValueStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetrecoverkvs1")`` (the storage size of KeyValueStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 13: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverKeyValueStorage() for files that are corrupted master and crc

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

              Call ``SetValue()`` for key-value "Key1_i8, 1", "Key2_i16, 0x0F", "Key3_i32, 1" on KeyValueStorage object kvs

           **Expected Result**

              - Functions are successful
              - Set the following value for keys:

                - Key1_i8 = 1
                - Key2_i16 = 15
                - Key3_i32 = 1

        #. Sync the changes

           **Description**

              - Call ``SyncToStorage()`` on KeyValueStorage object kvs
              - Close KeyValueStorage by destructing the SharedHandle<KeyValueStorage> object

           **Expected Result**

              Function is successful

        #. Corrupt master and crc files

           **Description**

              Corrupt the content of the master and crc files.

           **Expected Result**

              Master and crc files are corrupted

        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful

        #. Recover the KeyValueStorage

           **Description**

              Call ``RecoverKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(insKvs1)`` (the storage size of KeyValueStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetrecoverkvs1")`` (the storage size of KeyValueStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 14: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverKeyValueStorage() for files that are corrupted master and one redundancy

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

              Call ``SetValue()`` for key-value "Key1_i8, 0", "Key2_i16, 0xFF", "Key3_i32, 0" on KeyValueStorage object kvs

           **Expected Result**

              - Functions are successful
              - Set the following value for keys:

                - Key1_i8 = 0
                - Key2_i16 = 255
                - Key3_i32 = 0

        #. Sync the changes

           **Description**

              - Call ``SyncToStorage()`` on KeyValueStorage object kvs
              - Close KeyValueStorage by destructing the SharedHandle<KeyValueStorage> object

           **Expected Result**

              Function is successful

        #. Corrupt master and one of redundant files

           **Description**

              Corrupt master and one redundant files

           **Expected Result**

              Master and one redundant files are corrupted

        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful

        #. Recover the KeyValueStorage

           **Description**

              Call ``RecoverKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(insKvs1)`` (the storage size of KeyValueStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetrecoverkvs1")`` (the storage size of KeyValueStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 15: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverKeyValueStorage() for files that are corrupted master, crc and redundancies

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

              - Call ``SetValue()`` for key-value "Key11_test_string, ``ara::core::String teststr(500, 'a')``" ~ "Key45_test_string, ``ara::core::String teststr(500, 'a')``" on KeyValueStorage object kvs
              - Call ``SyncToStorage()`` on KeyValueStorage object kvs
              - Call ``GetAllKeys()`` on KeyValueStorage object kvs
              - Close KeyValueStorage by destructing the SharedHandle<KeyValueStorage> object

           **Expected Result**

              - ``SetValue()`` is successful
              - Write keys 35 times repeatedly with ``SetValue(keyName, teststr)``
                - Key[11,45]_test_string = ``ara::core::String teststr(500, 'a')``
              - ``SyncToStorage()`` is successful
              - ``GetAllKeys()`` is successful


        #. Corrupt master, crc and all the redundant files

           **Description**

              Corrupt master, crc and all redundancy files

           **Expected Result**

              Master, crc and all redundancy files are corrupted


        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              ``OpenKeyValueStorage()`` fails and returns ``ara::per::PerErrc::kValidationFailed``

        #. Recover the KeyValueStorage

           **Description**

              Call ``RecoverKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(insKvs1)`` (the storage size of KeyValueStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetrecoverkvs1")`` (the storage size of KeyValueStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 16: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetKey() for modified keys

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(insKvs1)`` (the storage size of KeyValueStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetrecoverkvs1")`` (the storage size of KeyValueStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful

        #. Alter values

           **Description**

              Call ``SetValue()`` for key-value "Key1_i8, 0", "Key2_i16, 0xFF", "Key3_i32, 0" on KeyValueStorage object kvs

           **Expected Result**

              - Functions are successful
              - Set the following value for keys:

                - Key1_i8 = 0
                - Key2_i16 = 255
                - Key3_i32 = 0

        #. Remove keys

           **Description**

              Delete the following keys with (``RemoveKey()``)  on KeyValueStorage object kvs:

              - ``Key7_float``
              - ``Key8_double``

           **Expected Result**

              Functions are successful

        #. Sync the changes

           **Description**

              - Call ``SyncToStorage()`` on KeyValueStorage object kvs
              - Close KeyValueStorage by destructing the SharedHandle<KeyValueStorage> object

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(insKvs1)`` (the storage size of KeyValueStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetrecoverkvs1")`` (the storage size of KeyValueStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful

        #. Call ResetKey

           **Description**

              Call ResetKey for ``Key1_i8``, ``Key2_i16``, ``Key3_i32``, ``Key7_float``, ``Key8_double``, ``Key9_bool``, ``Key10_string`` on KeyValueStorage object kvs

           **Expected Result**

              - All ResetKey are successful

        #. Sync the changes

           **Description**

              - Call ``SyncToStorage()`` on KeyValueStorage object kvs
              - Close KeyValueStorage by destructing the SharedHandle<KeyValueStorage> object

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(insKvs1)`` (the storage size of KeyValueStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetrecoverkvs1")`` (the storage size of KeyValueStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


       - Scenario 17: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetKeyValueStorage() for empty storage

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

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(insKvs1)`` (the storage size of KeyValueStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetrecoverkvs1")`` (the storage size of KeyValueStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


       - Scenario 18: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetKeyValueStorage() for modified storage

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

        #. Alter values

           **Description**

              Call ``SetValue()`` for key-value "Key1_i8, 0", "Key2_i16, 0xFF", "Key3_i32, 0" on KeyValueStorage object kvs

           **Expected Result**

              - Functions are successful
              - Set the following value for keys:

                - Key1_i8 = 0
                - Key2_i16 = 255
                - Key3_i32 = 0

        #. Remove keys

           **Description**

              Delete the following keys with (``RemoveKey()``) on KeyValueStorage object kvs:

              - ``Key7_float``
              - ``Key8_double``

           **Expected Result**

              Functions are successful

        #. Sync the changes

           **Description**

              - Call ``SyncToStorage()`` on KeyValueStorage object kvs
              - Close KeyValueStorage by destructing the SharedHandle<KeyValueStorage> object

           **Expected Result**

              Function is successful


        #. Call ResetKeyValueStorage

           **Description**

              Call ``ResetKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(insKvs1)`` (the storage size of KeyValueStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetrecoverkvs1")`` (the storage size of KeyValueStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 19: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverFile() for files that are corrupted all redundancies

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage

           **Description**

              Call ``OpenKeyValueStorage(insRecoverFs1)``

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

              - "File1": ``/opt/vrte/apps/BtResourceManagement/var/recoverfs1/File1/master``

           **Expected Result**

              The file has following content:

              - "File1": ``Actual Data written in file``

        #. Corrupt all the redundant files

           **Description**

              Corrupt all the redundant files of "File1". master and crc files are valid

           **Expected Result**

              All the redundant files of "File1" are corrupted

        #. Open and Read FileStorage

           **Description**

              - Call ``OpenFileReadOnly("File1")`` on FileStorage object fs
              - Call ``ReadText()`` on ReadAccessor object file_r
              - Close the file by destructing the UniqueHandle<ReadAccessor> object

           **Expected Result**

              - ReadAccessor handle is returned successfully
              - ``ReadText`` is succeed as implicit recovery will succeed, but this will not persist the change
              - File is closed

        #. Recover the file

           **Description**

              Call ``RecoverFile("File1")`` on FileStorage object fs

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insRecoverFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/recoverfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 20: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverFile() for files that are corrupted master and crc

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insRecoverFs1)``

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

              - "File1": ``/opt/vrte/apps/BtResourceManagement/var/recoverfs1/File1/master``

           **Expected Result**

              The file has following content:

              - "File1": ``Actual Data written in file``

        #. Corrupt master and crc files

           **Description**

              Corrupt the master and crc files of "File1". All the redundant files are valid

           **Expected Result**

              The master and crc files of "File1" are corrupted

        #. Open and Read FileStorage

           **Description**

              - Call ``OpenFileReadOnly("File1")`` on FileStorage object fs
              - Call ``ReadText()`` on ReadAccessor object file_r
              - Close the file by destructing the UniqueHandle<ReadAccessor> object

           **Expected Result**

              - ReadAccessor handle is returned successfully
              - ``ReadText`` is succeed as implicit recovery will succeed, but this will not persist the change
              - File is closed

        #. Recover the file

           **Description**

              Call ``RecoverFile("File1")`` on FileStorage object fs

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insRecoverFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/recoverfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 21: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverFile() for files that are corrupted master and two of three redundancies

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insRecoverFs1)``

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

              - "File1": ``/opt/vrte/apps/BtResourceManagement/var/recoverfs1/File1/master``

           **Expected Result**

              The file has following content:

              - "File1": ``Actual Data written in file``

        #. Corrupt master and all the redundant files but one

           **Description**

              Corrupt the master and all the redundant files but one of "File1". Crc and one of the redundant files are valid

           **Expected Result**

              The master and all the redundant files but one of "File1" are corrupted

        #. Open and Read FileStorage

           **Description**

              - Call ``OpenFileReadOnly("File1")`` on FileStorage object fs
              - Call ``ReadText()`` on ReadAccessor object file_r
              - Close the file by destructing the UniqueHandle<ReadAccessor> object

           **Expected Result**

              - ReadAccessor handle is returned successfully
              - ``ReadText`` succeeds
              - File is closed

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insRecoverFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/recoverfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 22: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverFile() for files that are corrupted master and all redundancies

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insRecoverFs1)``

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

              - "File1": ``/opt/vrte/apps/BtResourceManagement/var/recoverfs1/File1/master``

           **Expected Result**

              The file has following content:

              - "File1": ``Actual Data written in file``

        #. Corrupt master and all the redundant files

           **Description**

              Corrupt the master and all the redundant files of "File1". The crc file is valid

           **Expected Result**

              The master and all the redundant files of "File1" are corrupted

        #. Open and Read FileStorage

           **Description**

              - Call ``OpenFileReadOnly("File1")`` on FileStorage object fs
              - Close the file by destructing the UniqueHandle<ReadAccessor> object

           **Expected Result**

              - ``OpenFileReadOnly("File1")`` fails and returns ``ara::per::PerErrc::kValidationFailed``
              - File is closed

        #. Recover the file

           **Description**

              Call ``RecoverFile("File1")`` on FileStorage object fs

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insRecoverFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/recoverfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 23: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverFile() for files that are corrupted master, crc and all redundancies in case of no initial content

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insRecoverFs1)``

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

              - "randomFile": ``/opt/vrte/apps/BtResourceManagement/var/recoverfs1/randomFile/master``

           **Expected Result**

              The file has following content:

              - "randomFile": ``Actual Data written in file``

        #. Corrupt master and all the redundant files

           **Description**

              Corrupt the master and all the redundant files of "randomFile". The crc file is valid

           **Expected Result**

              The master and all the redundant files of "randomFile" are corrupted

        #. Open and Read FileStorage

           **Description**

              - Call ``OpenFileReadOnly("randomFile")`` on FileStorage object fs
              - Close the file by destructing the UniqueHandle<ReadAccessor> object

           **Expected Result**

              - ``OpenFileReadOnly("randomFile")`` fails and returns ``ara::per::PerErrc::kValidationFailed``
              - File is closed

        #. Recover the file

           **Description**

              Call ``RecoverFile("randomFile")`` on FileStorage object fs

           **Expected Result**

              Function returns an error

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insRecoverFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/recoverfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 24: Confirm match between the storage size managed by ResourceManagement and the actual size after RecoverAllFiles() for storage where multiple files are corrupted

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insRecoverFs1)``

           **Expected Result**

              Function is successful

        #. Write data to "File1"

           **Description**

              - Write the following content using ``TestUtils::writeToFileUsingPersistency()``:
              - Close FileStorage by destructing the SharedHandle<FileStorage> object

                - "File1": ``Actual Data written in file``

           **Expected Result**

              - Function is successful
              - The FileStorage is not open

        #. Write data to "randomFile"

           **Description**

              - Write the following content using ``TestUtils::writeToFileUsingPersistency()``:
              - Close FileStorage by destructing the SharedHandle<FileStorage> object

                - "randomFile": ``Temp File Data``

           **Expected Result**

              - Function is successful
              - The FileStorage is not open

        #. Corrupt master, crc and all the redundant files but one

           **Description**

              - Corrupt the master, crc and all the redundant files but one of "File1". Crc and one of the redundant files are valid
              - Corrupt the master, crc and all the redundant files but one of "randomFile". Crc and one of the redundant files are valid

           **Expected Result**

              - The master, crc and all the redundant files but one of "File1" are corrupted
              - The master, crc and all the redundant files but one of "randomFile" are corrupted

        #. Open and Read File1

           **Description**

              - Call ``OpenFileStorage(insRecoverFs1)``
              - Call ``OpenFileReadOnly("File1")`` on FileStorage object fs
              - Close the file by destructing the UniqueHandle<ReadAccessor> object
              - Close FileStorage by destructing the SharedHandle<FileStorage> object

           **Expected Result**

              - ``OpenFileStorage()`` fails and returns ``ara::per::PerErrc::kValidationFailed``
              - File is closed
              - The FileStorage is not open

        #. Open and Read randomFile

           **Description**

              - Call ``OpenFileStorage(insRecoverFs1)``
              - Call ``OpenFileReadOnly("randomFile")`` on FileStorage object fs
              - Close the file by destructing the UniqueHandle<ReadAccessor> object
              - Close FileStorage by destructing the SharedHandle<FileStorage> object

           **Expected Result**

              - ``OpenFileStorage()`` fails and returns ``ara::per::PerErrc::kValidationFailed``
              - File is closed
              - The FileStorage is not open

        #. Recover the all files

           **Description**

              Call ``RecoverAllFiles("insRecoverFs1")``

           **Expected Result**

              Function returns PerErrc::kExtPartialRecovery, because "randomFile" was not able to be recovered

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insRecoverFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/recoverfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 25: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetFile() for files that have initial content and their updateStrategy is not DELETE

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insResetFs1)``

           **Expected Result**

              Function is successful


        #. Write data to "File1" and "File2"

           **Description**

              Update the content of the files using ara::per stream operators:

              - "File1": ``Random Data for File1!``
              - "File2": ``Random Data for File2!``

           **Expected Result**

              Functions are successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insResetFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

        #. Check that the data was stored

           **Description**

              Read the following file with non-ara::per functionality and check the content:

              - "File1": ``/opt/vrte/apps/BtResourceManagement/var/resetfs1/File1/master``
              - "File2": ``/opt/vrte/apps/BtResourceManagement/var/resetfs1/File2/master``

           **Expected Result**

              The file has following content:

              - "File1": ``Random Data for File1!``
              - "File2": ``Random Data for File2!``

        #. Call ResetFile

           **Description**

              - Call ``ResetFile("File1"))`` on FileStorage object fs
              - Call ``ResetFile("File2"))`` on FileStorage object fs

           **Expected Result**

              Functions are successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insResetFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 26: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetFile() for a file that has no initial content and its updateStrategy is DELETE

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insResetFs1)``

           **Expected Result**

              Function is successful

        #. Write Data to "File3"

           **Description**

              Update the content of the files using ara::per stream operators:

              - "File3": ``Random Data for File3!``

           **Expected Result**

              Function is successful

        #. Check that the data was stored

           **Description**

              Read the following file with non-ara::per functionality and check the content:

              - "File3": ``/opt/vrte/apps/BtResourceManagement/var/resetfs1/File3/master``

           **Expected Result**

              The file has following content:

              - "File3": ``Random Data for File3!``

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insResetFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

        #. Call ResetFile

           **Description**

              Call ``ResetFile("File3")`` on FileStorage object fs

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insResetFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 27: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetFile() for a file whose initial content file was deleted

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insResetFs1)``

           **Expected Result**

              Function is successful

        #. Write data to "File2"

           **Description**

              Update the content of the files using ara::per stream operators:

              - "File2": ``Random Data for File2!``

           **Expected Result**

              Function is successful

        #. Check that the data was stored

           **Description**

              Read the following file with non-ara::per functionality and check the content:

              - "File2": ``/opt/vrte/apps/BtResourceManagement/var/resetfs1/File2/master``

           **Expected Result**

              The file has following content:

              - "File2": ``Random Data for File2!``

        #. Delete initFile "init2"

           **Description**

              Delete ``/opt/vrte/apps/BtResourceManagement/per/initFiles/init2``

           **Expected Result**

              "init2" is deleted

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insResetFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

        #. Call ResetFile

           **Description**

              Call ``ResetFile("File2")`` on FileStorage object fs

           **Expected Result**

              Function returns error ``kFileNotFound``

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insResetFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 28: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetAllFiles() for an empty storage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Check that the FileStorage does not yet exist

           **Description**

              Folder ``/opt/vrte/apps/BtResourceManagement/var/resetallfs1`` shall not exist

           **Expected Result**

              Folder does not exist

        #. Call ResetAllFiles on an empty FileStorage

           **Description**

              Call ``ResetAllFiles(insResetAllFs1)``

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insResetAllFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetallfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 29: Confirm match between the storage size managed by ResourceManagement and the actual size after ResetAllFiles() for a modified storage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insResetAllFs1)``

           **Expected Result**

              Function is successful

        #. Check that the files are created in FileStorage with content from initial content files

           **Description**

              Read the following file with non-ara::per functionality and check the content:

              - "File1": ``/opt/vrte/apps/BtResourceManagement/var/resetallfs1/File1/master``
              - "File2": ``/opt/vrte/apps/BtResourceManagement/var/resetallfs1/File2/master``
              - "File3": ``/opt/vrte/apps/BtResourceManagement/var/resetallfs1/File3/master``

           **Expected Result**

              The file has following content:

              - "File1": ``Initial content in file1``
              - "File2": ``Initial content in file2``
              - "File3": ``Initial content in file3``

        #. Modify files and content

           **Description**

              - Update the content of the files using ara::per stream operators:

                - "File1": ``This is the modified content for File1``
                - "File2": ``This is the modified content for File2``

              - Create the files with content using ara::per stream operators:

                - "File10": ``This is a new file``
                - "File11": ``This is another new file``

           **Expected Result**

              All operations are successful and the files exist with the expected content

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insResetAllFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetallfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

        #. Delete file

           **Description**

              Delete the file using ``fs->DeleteFile()`` on FileStorage object fs:

              - "File3"

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insResetAllFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetallfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

        #. Close FileStorage

           **Description**

              Close FileStorage by destructing the SharedHandle<FileStorage> object

           **Expected Result**

              The FileStorage is not open

        #. Call ResetAllFiles

           **Description**

              Call ``ResetAllFiles(insResetAllFs1)``

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(insResetAllFs1)`` (the storage size of FileStorage managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/resetallfs1")`` (the storage size of FileStorage from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 30: Confirm that the size managed by ResourceManagement matches the actual size when ResetPersistency

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              - ``insKvsRes = InstanceSpecifier::Create("RM_KVS_R_Port1")``
              - ``insFsRes = InstanceSpecifier::Create("RM_FS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system before ResetPersistency

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(insKvs)`` (the storage size of RM_KVS1 managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rmkvs1")`` (the storage size of RM_KVS1 from file system)
              - Call ``GetCurrentFileStorageSize(insFs)`` (the storage size of RM_FileStorage1 managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rmfs1")`` (the storage size of RM_FileStorage1 from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

        #. ResetPersistency

           **Description**

              Call ``ResetPersistency()``

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system after ResetPersistency

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(insKvs)`` (the storage size of RM_KVS1 managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rmkvs1")`` (the storage size of RM_KVS1 from file system)
              - Call ``GetCurrentFileStorageSize(insFs)`` (the storage size of RM_FileStorage1 managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rmfs1")`` (the storage size of RM_FileStorage1 from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs)``

           **Expected Result**

              Function is successful

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs)``

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system  after ResetPersistency and OpenStorage

           **Description**

              - Call ``GetCurrentKeyValueStorageSize(insKvs)`` (the storage size of RM_KVS1 managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rmkvs1")`` (the storage size of RM_KVS1 from file system)
              - Call ``GetCurrentFileStorageSize(insFs)`` (the storage size of RM_FileStorage1 managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rmfs1")`` (the storage size of RM_FileStorage1 from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentKeyValueStorageSize()`` is successful and returns the size of KeyValueStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system


      - Scenario 31: Confirm match between the storage size managed by ResourceManagement and the actual size after Call OpenFileWriteOnly(fileName, mode) with OpenMode::kTruncate

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifiers

           **Description**

              Create the required instance specifiers with the following function:

              - ``instSpec1 = InstanceSpecifier("RM_FS_R_Port1")``

           **Expected Result**

              Function is successful

        #. Open FileStorages

           **Description**

              - Call ``OpenFileStorage(instSpec1)``

           **Expected Result**

              Function is successful

        #. Open file write only

           **Description**

              - Call ``OpenFileWriteOnly(File1)`` on FileStorage object fs1

           **Expected Result**

              Function is successful

        #. LOOP start

        #. Write content in RM_FileStorage1

           **Description**

              - Call ``WriteText`` with some bytes on ReadWriteAccessor object file_w
              - Call ``SyncToFile`` on ReadWriteAccessor object file_w

           **Expected Result**

              Function is successful

        #. goto LOOP until it loops 5 times

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(instSpec1)`` (the storage size of RM_FileStorage1 managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rmfs1")`` (the storage size of RM_FileStorage1 from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

        #. Open file write only with openmode kTruncate

           **Description**

              - Call ``OpenFileWriteOnly(File1, OpenMode::kTruncate)`` on FileStorage object fs1

           **Expected Result**

              Function is successful

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(instSpec1)`` (the storage size of RM_FileStorage1 managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rmfs1")`` (the storage size of RM_FileStorage1 from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

        #. Close FileStorages

           **Description**

              Close FileStorage by destructing the SharedHandle<FileStorage> object

           **Expected Result**

              The FileStorage is not open

        #. Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Description**

              - Call ``GetCurrentFileStorageSize(instSpec1)`` (the storage size of RM_FileStorage1 managed by Resource Management)
              - Call ``utils::FileSystemHelper::getOccupiedSize("/opt/vrte/apps/BtResourceManagement/var/rmfs1")`` (the storage size of RM_FileStorage1 from file system)
              - Confirm that the storage size managed by Resource Management is equal to the storage size from file system

           **Expected Result**

              - ``GetCurrentFileStorageSize()`` is successful and returns the size of FileStorage
              - utils::FileSystemHelper::getOccupiedSize is successful and returns the size from file system
              - The storage size managed by Resource Management is equal to the storage size from file system

   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtResourceManagement` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary 'BtResourceManagement' with filter 'BtGetSizeOfStorages.S1_' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtGetSizeOfStorages.S2_' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtGetSizeOfStorages.S3_' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtGetSizeOfStorages.S4_' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtGetSizeOfStorages.S5_' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtGetSizeOfStorages.S6_' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtGetSizeOfStorages.S7_' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtGetSizeOfStorages.S8_' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtGetSizeOfStorages.S9_' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtGetSizeOfStorages.S10_' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtGetSizeOfStorages.S11_' was skipped``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtGetSizeOfStorages.S12_' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtGetSizeOfStorages.S13_' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtRecoverKeyValueStorage' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtResetKey' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtResetKeyValueStorage' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtRecoverAllFiles' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtResetFile' was successful``
                      ``Execution of the binary 'BtResourceManagement' with filter 'BtResetAllFiles' was successful``
            - File ``BtResourceManagement_GetSizeOfStorage_1.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_GetSizeOfStorage_2.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_GetSizeOfStorage_3.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_GetSizeOfStorage_4.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_GetSizeOfStorage_5.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_GetSizeOfStorage_6.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_GetSizeOfStorage_7.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_GetSizeOfStorage_8.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_GetSizeOfStorage_9.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_GetSizeOfStorage_10.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_GetSizeOfStorage_11.xml`` was created and contains no error reports (``testsuites [..] errors="0" result="skipped"``)
                   ``BtResourceManagement_GetSizeOfStorage_12.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_GetSizeOfStorage_13.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_RecoverAllFiles.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_RecoverKeyValueStorage.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_ResetAllFiles.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_ResetFile.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_ResetKey.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
                   ``BtResourceManagement_ResetKeyValueStorage.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResourceManagement_GetSizeOfStorage_1_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
                   ``BtResourceManagement_GetSizeOfStorage_2_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
                   ``BtResourceManagement_GetSizeOfStorage_3_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
                   ``BtResourceManagement_GetSizeOfStorage_4_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
                   ``BtResourceManagement_GetSizeOfStorage_5_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
                   ``BtResourceManagement_GetSizeOfStorage_6_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
                   ``BtResourceManagement_GetSizeOfStorage_7_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
                   ``BtResourceManagement_GetSizeOfStorage_8_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
                   ``BtResourceManagement_GetSizeOfStorage_9_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
                   ``BtResourceManagement_GetSizeOfStorage_10_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
                   ``BtResourceManagement_GetSizeOfStorage_11_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 0 test. [  SKIPPED ] 1 test``
                   ``BtResourceManagement_GetSizeOfStorage_12_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
                   ``BtResourceManagement_GetSizeOfStorage_13_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
                   ``BtResourceManagement_RecoverAllFiles_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 6 test.``
                   ``BtResourceManagement_RecoverKeyValueStorage.log`` was created and contains, amongst other lines, ``[  PASSED  ] 4 test.``
                   ``BtResourceManagement_ResetAllFiles_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 2 test.``
                   ``BtResourceManagement_ResetFile_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 3 test.``
                   ``BtResourceManagement_ResetKey_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
                   ``BtResourceManagement_ResetKeyValueStorage.log`` was created and contains, amongst other lines, ``[  PASSED  ] 2 test.``
