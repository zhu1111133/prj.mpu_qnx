.. test_spec:: BtRecoverAllFiles
   :id: TS_BINARY_RECOVER_ALL_FILES
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00335, SWS_PER_00454, SWS_PER_00472, SC_PER_PIPELINE, SC_PER_FILE_STORAGE, SB_LIB_RB_PER,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01149,
           PER_TPS_MANI_01142, PER_TPS_MANI_01205, PER_TPS_MANI_01206, PER_TPS_MANI_01321, PER_TPS_MANI_01322,
           PER_TPS_MANI_01139, PER_TPS_MANI_01140
   :satisfied_by: TR_BINARY_RECOVER_ALL_FILES_1_TO_6, TR_BINARY_RECOVER_ALL_FILES_7, TR_BINARY_RECOVER_ALL_FILES_8,
                  TR_BINARY_RECOVER_ALL_FILES_9, TR_BINARY_RECOVER_ALL_FILES_10, TR_BINARY_RECOVER_ALL_FILES_11,
                  TR_BINARY_RECOVER_ALL_FILES_12, TR_BINARY_RECOVER_ALL_FILES_13, TR_BINARY_RECOVER_ALL_FILES_14,
                  TR_BINARY_RECOVER_ALL_FILES_15, TR_BINARY_RECOVER_ALL_FILES_16, TR_BINARY_RECOVER_ALL_FILES_17,
                  TR_BINARY_RECOVER_ALL_FILES_18, TR_BINARY_RECOVER_ALL_FILES_19, TR_BINARY_RECOVER_ALL_FILES_20,
                  TR_BINARY_RECOVER_ALL_FILES_21, TR_BINARY_RECOVER_ALL_FILES_22, TR_BINARY_RECOVER_ALL_FILES_23,
                  TR_BINARY_RECOVER_ALL_FILES_24
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      This test checks if ``RecoverAllFiles(...)`` correctly recovers the data of all files in a storage when
      redundancy checks file.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``RecoverAllFiles(...)`` called on already opened file storage -> kResourceBusy.
      - Scenario 2: ``RecoverAllFiles(...)`` called on a non-existent file storage -> kStorageNotFound.
      - Scenario 3: ``RecoverAllFiles(...)`` called on file storage with a variety of new and existing modified files with MOutOfN and CRC redundancyHandling.
      - Scenario 4: ``RecoverAllFiles(...)`` called on file storage with a variety of new and existing modified files with only MOutOfN redundancyHandling.
      - Scenario 5: ``RecoverAllFiles(...)`` called on file storage with a variety of new and existing modified files with only CRC redundancyHandling.
      - Scenario 6: ``RecoverAllFiles(...)`` called on file storage with a variety of new and existing modified files with no redundancyHandling.
      - Scenario 7: ``RecoverAllFiles(...)`` is called on a CRC only FileStorage where each file's CRC file is deleted before the storage is opened
      - Scenario 8: ``RecoverAllFiles(...)`` is called on a CRC only FileStorage where each file's CRC file is deleted after the storage was opened
      - Scenario 9: ``RecoverAllFiles(...)`` is called on a CRC only FileStorage, deleting the file directory for one file and the CRC file for another before opening the storage
      - Scenario 10: ``RecoverAllFiles(...)`` is called on a CRC only FileStorage, deleting the file directory for one file and the CRC file for another after opening the storage
      - Scenario 11: ``RecoverAllFiles(...)`` is called on a CRC only FileStorage where the user_data directory is removed before opening the storage
      - Scenario 12: ``RecoverAllFiles(...)`` is called on a CRC only FileStorage where the user_data directory is removed after opening the storage
      - Scenario 13: ``RecoverAllFiles(...)`` is called on a CRC and MooN FileStorage where each file's CRC file is deleted before the storage is opened
      - Scenario 14: ``RecoverAllFiles(...)`` is called on a CRC and MooN FileStorage where each file's CRC file is deleted after the storage was opened
      - Scenario 15: ``RecoverAllFiles(...)`` is called on a CRC and MooN FileStorage, deleting the file directory for one file and the CRC file for another before opening the storage
      - Scenario 16: ``RecoverAllFiles(...)`` is called on a CRC and MooN FileStorage, deleting the file directory for one file and the CRC file for another after opening the storage
      - Scenario 17: ``RecoverAllFiles(...)`` is called on a CRC and MooN FileStorage where the user_data directory is removed before opening the storage
      - Scenario 18: ``RecoverAllFiles(...)`` is called on a CRC and MooN FileStorage where the user_data directory is removed after opening the storage
      - Scenario 19: ``RecoverAllFiles(...)`` called on a CRC only storage where all files are corrupted, expecting recovery callback
      - Scenario 20: ``RecoverAllFiles(...)`` called on a CRC only storage where only some of the files are successfully recovered after corruption
      - Scenario 21: ``RecoverAllFiles(...)`` called on a CRC only storage where none of the files are successfully recovered after corruption
      - Scenario 22: ``RecoverAllFiles(...)`` called on a CRC and MooN storage where all files are successfully recovered after corruption
      - Scenario 23: ``RecoverAllFiles(...)`` called on a CRC and MooN storage where only some of the files are successfully recovered after corruption
      - Scenario 24: ``RecoverAllFiles(...)`` called on a CRC and MooN storage where none of the files are successfully recovered after corruption

      Used methods to determine the test content:

      - Requirement based testing
      - Interface testing
      - Scenario testing

      Keywords with special meanings:

      - reverted: a file being reverted to its initial content
      - converted: a file being converted from its previous correct state into a new corrupted state
      - recovered: a file being recovered into its correct state


   **Test Details**

      - Test Preparation: Create the manifest

        This "scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with following content:

              - AppDesign

                - FS

                  - Name: FS_Red_MooN_CRC

                    Path: ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC``

                    UpdateStrategy: KEEP_EXISTING

                    Port type: Read-write

                    Storage.version = 1.0.0-0

                    Redundancy: REDUNDANT

                    RedundancyHandling: M_OUT_OF_N & CHECKSUM_CRC

                    M/N: 2/3

                    CRC: ETHERNET(32)

                    ==================  ===================================================  ==============  ===============
                    Filename                              Initial content                    UpdateStrategy  Initial Content
                    ==================  ===================================================  ==============  ===============
                    File1_Red_MooN_CRC  /opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init  OVERWRITE       init content
                    File2_Red_MooN_CRC  /opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init  OVERWRITE       init content
                    File3_Red_MooN_CRC  /opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init  OVERWRITE       init content
                    File4_Red_MooN_CRC  /opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init  OVERWRITE       init content
                    File5_Red_MooN_CRC  /opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init  OVERWRITE       init content
                    File6_Red_MooN_CRC  /opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init  OVERWRITE       init content
                    ==================  ===================================================  ==============  ===============

                  - Name: FS_Red_MooN

                    Path: ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN``

                    UpdateStrategy: KEEP_EXISTING

                    Port type: Read-write

                    Storage.version = 1.0.0-0

                    Redundancy: REDUNDANT

                    RedundancyHandling: M_OUT_OF_N

                    M/N: 2/3

                    =====================  ===================================================  ==============  ===============
                    Filename                                 Initial content                    UpdateStrategy  Initial Content
                    =====================  ===================================================  ==============  ===============
                    File1_Red_MooN         /opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init  OVERWRITE       init content
                    File2_Red_MooN         /opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init  OVERWRITE       init content
                    File3_Red_MooN         /opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init  OVERWRITE       init content
                    File4_Red_MooN_NoInit  -                                                    DELETE          -
                    =====================  ===================================================  ==============  ===============

                  - Name: FS_Red_CRC

                    Path: ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC``

                    UpdateStrategy: KEEP_EXISTING

                    Port type: Read-write

                    Storage.version = 1.0.0-0

                    Redundancy: REDUNDANT

                    RedundancyHandling: CHECKSUM_CRC

                    CRC: ETHERNET(32)

                    ====================  ===================================================  ==============  ===============
                    Filename                                Initial content                    UpdateStrategy  Initial Content
                    ====================  ===================================================  ==============  ===============
                    File1_Red_CRC         /opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init  OVERWRITE       init content
                    File2_Red_CRC         /opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init  OVERWRITE       init content
                    File4_Red_CRC_NoInit  -                                                    DELETE          -
                    File5_Red_CRC_NoInit  -                                                    DELETE          -
                    ====================  ===================================================  ==============  ===============

                  - Name: FS_Red_None

                    Path: ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_None``

                    UpdateStrategy: KEEP_EXISTING

                    Port type: Read-write

                    Storage.version = 1.0.0-0

                    Redundancy: -

                    RedundancyHandling: -

                    ==============  ===================================================  ==============  ===============
                    Filename                          Initial content                    UpdateStrategy  Initial Content
                    ==============  ===================================================  ==============  ===============
                    File1_Red_None  /opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init  OVERWRITE       init content
                    ==============  ===================================================  ==============  ===============


           **Expected Result:**

              Manifest exists.

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing the following folders and their contents:
              - ``/opt/vrte/apps/BtRecoverAllFiles/var``,
              - ``/opt/vrte/apps/BtRecoverAllFiles/per``,
              - ``/opt/vrte/dynamic/apps/BtRecoverAllFiles``,
              - ``/opt/vrte/str-aap-ara-per/var/BtRecoverAllFiles``

           **Expected Result**

              No data is stored for the application.

        #. Setup init file

           **Description**

              Create file ``/opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init``.
              Write ``init content`` to created file.

           **Expected Result**

              Readable file exists with path ``/opt/vrte/apps/BtRecoverAllFiles/per/initFiles/Init`` and content ``init content``.

        #. Initialize persistency

           **Description**

              Call ``ara::core::Initialize()``.

           **Expected Result**

              Operation is successful.


      - Scenario 1: ``RecoverAllFiles(...)`` called on already opened file storage -> kResourceBusy.

        The intention of this test is to check that ``RecoverAllFiles(...)`` will fail with ``kResourceBusy`` when called
        on a file storage that is already open.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file storage (FS_Red_MooN_CRC)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Recover all files in opened storage

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Error ``kResourceBusy`` is returned.


      - Scenario 2: ``RecoverAllFiles(...)`` called on a non-existent file storage -> kStorageNotFound.

        The intention of this test is to check that ``RecoverAllFiles(...)`` will fail with ``kStorageNotFound`` when called
        with a shortName path for a PortPrototype that does not identify an existing file storage.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Attempt to recover all files in non-existent storage

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Does_Not_Exist"))``.

           **Expected Result**

              Error ``kStorageNotFound`` is returned.


      - Scenario 3: ``RecoverAllFiles(...)`` called on file storage with a variety of new and existing modified files with MOutOfN and CRC redundancyHandling.

        The intention of this test is to corrupt and overwrite files with MOutOfN and CRC redundancy handling, to see if
        ``RecoverAllFiles(...)`` works correctly, in the ways described below:

        +------------------------+-----------+-----------+---------------+------------+
        | File Name              | Master    | CRC       | MOutOfN       | Outcome    |
        +========================+===========+===========+===============+============+
        | File1_Red_MooN_CRC     | -         | -         | corrupt N     | recover    |
        +------------------------+-----------+-----------+---------------+------------+
        | File2_Red_MooN_CRC     | -         | -         | overwrite N   | recover    |
        +------------------------+-----------+-----------+---------------+------------+
        | File3_Red_MooN_CRC     | corrupt   | -         | corrupt N-1   | recover    |
        +------------------------+-----------+-----------+---------------+------------+
        | File4_Red_MooN_CRC     | corrupt   | corrupt   | -             | recover    |
        +------------------------+-----------+-----------+---------------+------------+
        | File5_Red_MooN_CRC     | corrupt   | corrupt   | corrupt N     | revert     |
        +------------------------+-----------+-----------+---------------+------------+
        | File6_Red_MooN_CRC     | -         | -         | -             | unmodified |
        +------------------------+-----------+-----------+---------------+------------+
        | File7_Red_MooN_CRC_New | -         | -         | -             | unmodified |
        +------------------------+-----------+-----------+---------------+------------+

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file storage (FS_Red_MooN_CRC)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Open files as read-write (File[1-6]_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadWrite("File<n>_Red_MooN_CRC", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on
              opened file storage (FS_Red_MooN_CRC) with ``<n> in [1..6]``.

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned for all 6 calls.

        #. Create file and open file as read-write (File7_Red_MooN_CRC_New)

           **Description**

              Call ``OpenFileReadWrite("File7_Red_MooN_CRC_New", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on
              opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened files

           **Description**

              Call ``WriteText("some text")`` on all 7 opened file accessors.
              Call ``SyncToFile()`` on all 7 opened file accessors.

           **Expected Result**

              Both functions succeed on all 7 file accessors.

        #. Check opened files' content according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on all 7 opened file accessors.
              Call ``ReadText()`` on all 7 opened file accessors.

           **Expected Result**

              Both functions succeed and result compares equal to ``"some text"``, on all 7 file accessors.

        #. Close files opened above

           **Description**

              Destroy all 7 file accessor objects.

           **Expected Result**

              All 7 files are closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Close storage opened above

           **Description**

              Destroy file storage object.

           **Expected Result**

              File storage is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Corrupt all MOutOfN redundant copies on File1

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File1_Red_MooN_CRC/<n>``
              with ``<n> in [1..3]``.

           **Expected Result**

              No MOutOfN redundant copies have content equal to ``"some text"``.

        #. Overwrite all MOutOfN redundant copies on File2

           **Description**

              Set contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File2_Red_MooN_CRC/<n>``
              with ``<n> == [1..3]`` to ``"alt text"``.

           **Expected Result**

              All MOutOfN redundant copies have content equal to ``"alt text"``.

        #. Corrupt master file and all but one MOutOfN redundant copies on File3

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File3_Red_MooN_CRC/<n>``
              with ``<n> in [1..2]`` and ``<n> == master``.

           **Expected Result**

              No MOutOfN redundant copies (except one) or master file have content equal to ``"some text"``.

        #. Corrupt master and CRC files on File4

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File4_Red_MooN_CRC/<n>``
              with ``<n> == crc`` and ``<n> == master``.

           **Expected Result**

              Neither master nor CRC file have old content.

        #. Corrupt master and CRC files and all MOutOfN redundant copies on File5

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File5_Red_MooN_CRC/<n>``
              with ``<n> == crc`` and ``<n> == master`` and ``<n> in [1..3]``.

           **Expected Result**

              Neither master nor CRC file nor any MOutOfN redundant copies have old content.

        #. Recover all files in closed storage

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function succeeds.

        #. Open file storage (FS_Red_MooN_CRC)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Check all implementation files have original value (File[1-4, 6-7], recovered/modified)

           **Description**

              Check contents of files at paths:

              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File1_Red_MooN_CRC/<n>``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File2_Red_MooN_CRC/<n>``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File3_Red_MooN_CRC/<n>``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File4_Red_MooN_CRC/<n>``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File6_Red_MooN_CRC/<n>``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File7_Red_MooN_CRC_New/<n>``

              with ``<n> in [1..3, master]`` compare equal to ``"some text"``, and with ``<n> == crc`` having a correct
              corresponding value.

        #. Open files as read-only (File[1-4, 6-7]_Red_MooN_CRC(_New))

           **Description**

              With ``<f>`` as the following files:

              - ``File1_Red_MooN_CRC``
              - ``File2_Red_MooN_CRC``
              - ``File3_Red_MooN_CRC``
              - ``File4_Red_MooN_CRC``
              - ``File6_Red_MooN_CRC``
              - ``File7_Red_MooN_CRC_New``

              Call ``OpenFileReadOnly("<f>")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned for all 6 calls.

        #. Check opened files' content according to ara::per

           **Description**

              Call ``ReadText()`` on all 6 opened file accessors.

           **Expected Result**

              Function succeeds and result compares equal to ``"some text"``, on all 6 file accessors.

        #. Close files opened above

           **Description**

              Destroy all 6 file accessor objects.

           **Expected Result**

              All 6 files are closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Check all implementation files have initial content (File5, reverted)

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File5_Red_MooN_CRC/<n>``
              with ``<n> in [1..3]`` and ``<n> == master`` compare equal to ``"init content"``, and with ``<n> == crc``
              having a correct corresponding value.

           **Expected Result**

              Master file and all MOutOfN redundant copies have content equal to ``"init content"``, with correct corresponding
              CRC file.

        #. Open file as read-only (File5_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadOnly("File5_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds, and result compares equal to ``"some text"``.


      - Scenario 4: ``RecoverAllFiles(...)`` called on file storage with a variety of new and existing modified files with only MOutOfN redundancyHandling.

        The intention of this test is to corrupt and overwrite files with only MOutOfN redundancy handling, to see if
        ``RecoverAllFiles(...)`` works correctly, in the ways described below:

        +-----------------------+-----------+---------------+----------+
        | File Name             | Master    | MOutOfN       | Outcome  |
        +=======================+===========+===============+==========+
        | File1_Red_MooN        | corrupt   | corrupt 1     | recover  |
        +-----------------------+-----------+---------------+----------+
        | File2_Red_MooN        | -         | overwrite 1   | recover  |
        +-----------------------+-----------+---------------+----------+
        | File3_Red_MooN        | -         | corrupt N     | revert   |
        +-----------------------+-----------+---------------+----------+
        | File4_Red_MooN_NoInit | -         | corrupt N     | keep     |
        +-----------------------+-----------+---------------+----------+

        ``RecoverAllFiles(...)`` is expected to return ``PerErrc::kExtPartialRecovery``, because "File4_Red_MooN_NoInit"
        is not able to be recovered at all.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file storage (FS_Red_MooN)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_MooN"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Open files as read-write (File[1-3]_Red_MooN(_NoInit))

           **Description**

              With ``<f>`` as the following files:

              - ``File1_Red_MooN``
              - ``File2_Red_MooN``
              - ``File3_Red_MooN``
              - ``File4_Red_MooN_NoInit``

              Call ``OpenFileReadWrite("<f>", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file
              storage (FS_Red_MooN).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned for all 4 calls.

        #. Write data to opened files

           **Description**

              Call ``WriteText("some text")`` on all 4 opened file accessors.
              Call ``SyncToFile()`` on all 4 opened file accessors.

           **Expected Result**

              Both functions succeed on all 4 file accessors.

        #. Check opened files' content according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on all 4 opened file accessors.
              Call ``ReadText()`` on all 4 opened file accessors.

           **Expected Result**

              Both functions succeed and result compares equal to ``"some text"``, on all 4 file accessors.

        #. Close files opened above

           **Description**

              Destroy all 4 file accessor objects.

           **Expected Result**

              All 4 files are closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Close storage opened above

           **Description**

              Destroy file storage object.

           **Expected Result**

              File storage is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Corrupt master file and one MOutOfN redundant copy on File1

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN/File1_Red_MooN/<n>``
              with ``<n> == 1`` and ``<n> == master``.

           **Expected Result**

              Neither master file nor first MOutOfN redundant copy file have contents equal to ``"some text"``.

        #. Overwrite two MOutOfN redundant copies on File2

           **Description**

              Set contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN/File2_Red_MooN/<n>``
              with ``<n> == 2`` and ``<n> == 3`` to ``"some text"``.

           **Expected Result**

              Both MOutOfN redundant copies file have contents equal to ``"some text"``.

        #. Corrupt all MOutOfN redundant copies on File3

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN/File3_Red_MooN/<n>``
              with ``<n> == [1..3]``.

           **Expected Result**

              No MOutOfN redundant copies have content equal to ``"some text"``.

        #. Corrupt all MOutOfN redundant copies on File4

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN/File4_Red_MooN_NoInit/<n>``
              with ``<n> == [1..3]``.

           **Expected Result**

              No MOutOfN redundant copies have content equal to ``"some text"``.

        #. Recover all files in closed storage

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_MooN"))``.

           **Expected Result**

              Function returns successfully

        #. Open file storage (FS_Red_MooN)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_MooN"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Check all implementation files have original value (File1, recovered)

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN/File1_Red_MooN/<n>``
              with ``<n> in [1..3]`` and ``<n> == master`` compare equal to ``"some text"``.

           **Expected Result**

              Master file and all MOutOfN redundant copies have content equal to ``"some text"``.

        #. Open file as read-only (File1_Red_MooN)

           **Description**

              Call ``OpenFileReadOnly("File1_Red_MooN")`` on opened file storage (FS_Red_MooN).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Check all implementation files have new value (File2, converted)

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN/File2_Red_MooN/<n>``
              with ``<n> in [1..3]`` and ``<n> == master`` compare equal to ``"alt text"``.

           **Expected Result**

              Master file and all MOutOfN redundant copies have content equal to ``"alt text"``.

        #. Open file as read-only (File2_Red_MooN)

           **Description**

              Call ``OpenFileReadOnly("File2_Red_MooN")`` on opened file storage (FS_Red_MooN).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds, and result compares equal to ``"alt text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Check all implementation files have initial content (File3, reverted)

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN/File3_Red_MooN/<n>``
              with ``<n> in [1..3]`` and ``<n> == master`` compare equal to ``"initial content"``.

           **Expected Result**

              Master file and all MOutOfN redundant copies have content equal to ``"initial content"``.

        #. Open file as read-only (File3_Red_MooN)

           **Description**

              Call ``OpenFileReadOnly("File3_Red_MooN")`` on opened file storage (FS_Red_MooN).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds, and result compares equal to ``"initial content"``.

        #. Check that the file no longer exists (File4, deleted)

           **Description**

              Call ``FileExists("File4_Red_MooN_NoInit")`` on opened file storage (FS_Red_MooN).

           **Expected Result**

              Function returns ``false``.


      - Scenario 5: ``RecoverAllFiles(...)`` called on file storage with a variety of new and existing modified files with only CRC redundancyHandling.

        The intention of this test is to corrupt and overwrite files with only CRC redundancy handling, to see if
        ``RecoverAllFiles(...)`` works correctly, in the ways described below:

        +----------------------+-----------+---------------+----------+
        | File Name            | Master    | CRC           | Outcome  |
        +======================+===========+===============+==========+
        | File1_Red_CRC        | corrupt   | -             | revert   |
        +----------------------+-----------+---------------+----------+
        | File2_Red_CRC        | -         | corrupt       | revert   |
        +----------------------+-----------+---------------+----------+
        | File3_Red_CRC_New    | -         | corrupt       | delete   |
        +----------------------+-----------+---------------+----------+
        | File4_Red_CRC_NoInit | corrupt   | -             | keep     |
        +----------------------+-----------+---------------+----------+
        | File5_Red_CRC_NoInit | -         | corrupt       | keep     |
        +----------------------+-----------+---------------+----------+

        ``RecoverAllFiles(...)`` is expected to return ``PerErrc::kExtPartialRecovery``, because "File4_Red_CRC_NoInit"
        and "File5_Red_CRC_NoInit" are not able to be recovered at all.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file storage (FS_Red_CRC)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Open files as read-write (File[1-2, 4-5]_Red_CRC(_NoInit))

           **Description**

              With ``<f>`` as the following files:

              - ``File1_Red_CRC``
              - ``File2_Red_CRC``
              - ``File4_Red_CRC_NoInit``
              - ``File5_Red_CRC_NoInit``

              Call ``OpenFileReadWrite("<f>", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file
              storage (FS_Red_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned for all 4 calls.

        #. Create file and open file as read-write (File3_Red_CRC_New)

           **Description**

              Call ``OpenFileReadWrite("File3_Red_CRC_New", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on
              opened file storage (FS_Red_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened files

           **Description**

              Call ``WriteText("some text")`` on all 5 opened file accessors.
              Call ``SyncToFile()`` on all 5 opened file accessors.

           **Expected Result**

              Both functions succeed on all 5 file accessors.

        #. Check opened files' content according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on all 5 opened file accessors.
              Call ``ReadText()`` on all 5 opened file accessors.

           **Expected Result**

              Both functions succeed and result compares equal to ``"some text"``, on all 5 file accessors.

        #. Close files opened above

           **Description**

              Destroy all 5 file accessor objects.

           **Expected Result**

              All 5 files are closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Close storage opened above

           **Description**

              Destroy file storage object.

           **Expected Result**

              File storage is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Corrupt master file on File1

           **Description**

              Corrupt contents of file at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File1_Red_CRC/<n>``
              with ``<n> == master``.

           **Expected Result**

              Master file does not have content equal to ``"some text"``.

        #. Corrupt CRC file on File2

           **Description**

              Corrupt contents of file at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File2_Red_CRC/<n>``
              with ``<n> == crc``.

           **Expected Result**

              CRC file does not have original content.

        #. Corrupt CRC file on File3

           **Description**

              Corrupt contents of file at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File3_Red_CRC_New/<n>``
              with ``<n> == crc``.

           **Expected Result**

              CRC file does not have original content.

        #. Corrupt master file on File4

           **Description**

              Corrupt contents of file at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File4_Red_CRC_NoInit/<n>``
              with ``<n> == master``.

           **Expected Result**

              Master file does not have content equal to ``"some text"``.

        #. Corrupt CRC file on File5

           **Description**

              Corrupt contents of file at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File5_Red_CRC_NoInit/<n>``
              with ``<n> == crc``.

           **Expected Result**

              CRC file does not have original content.

        #. Recover all files in closed storage

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function returns ``PerErrc::kExtPartialRecovery``

        #. Open file storage (FS_Red_CRC)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Check all implementation files have initial content (File1, reverted)

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File1_Red_CRC/<n>``
              with ``<n> == master`` compare equal to ``"init content"`` and ``<n> == crc`` having correct corresponding
              value.

           **Expected Result**

              Master file has content equal to ``"init content"`` and CRC file has correct corresponding value.

        #. Open file as read-only (File1_Red_CRC)

           **Description**

              Call ``OpenFileReadOnly("File1_Red_CRC")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds, and result compares equal to ``"init content"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Check all implementation files have initial content (File2, reverted)

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File2_Red_CRC/<n>``
              with ``<n> == master`` compare equal to ``"init content"`` and ``<n> == crc`` having correct corresponding
              value.

           **Expected Result**

              Master file has content equal to ``"init content"`` and CRC file has correct corresponding value.

        #. Open file as read-only (File2_Red_CRC)

           **Description**

              Call ``OpenFileReadOnly("File2_Red_CRC")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds, and result compares equal to ``"init content"``.

        #. Check file no longer exists (File3, deleted)

           **Description**

              Call ``FileExists("File3_Red_CRC_New")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function succeeds and result is ``false``.

        #. Check that file no longer exists (File4, deleted)

           **Description**

              Call ``FileExists("File4_Red_CRC_NoInit")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function returns ``false``.

        #. Check that file no longer exists (File5, deleted)

           **Description**

              Call ``FileExists("File5_Red_CRC_NoInit")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function returns ``false``.


      - Scenario 6: ``RecoverAllFiles(...)`` called on file storage with a variety of new and existing modified files with no redundancyHandling.

        The intention of this test is to corrupt and overwrite files with no redundancy handling, to see if
        ``RecoverAllFiles(...)`` works correctly, in the ways described below:

        +--------------------+-----------+------------+
        | File Name          | Master    | Outcome    |
        +====================+===========+============+
        | File1_Red_None     | -         | unmodified |
        +--------------------+-----------+------------+
        | File2_Red_None_New | -         | unmodified |
        +--------------------+-----------+------------+

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file storage (FS_Red_None)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_None"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Open file as read-write (File1_Red_None)

           **Description**

              Call ``OpenFileReadWrite("File1_Red_None", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on
              opened file storage (FS_Red_None).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Create file and open file as read-write (File2_Red_None_New)

           **Description**

              Call ``OpenFileReadWrite("File2_Red_None_New", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on
              opened file storage (FS_Red_None).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened files

           **Description**

              Call ``WriteText("some text")`` on both opened file accessors.
              Call ``SyncToFile()`` on both opened file accessors.

           **Expected Result**

              Both functions succeed on both file accessors.

        #. Check opened files' content according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on both opened file accessors.
              Call ``ReadText()`` on both opened file accessors.

           **Expected Result**

              Both functions succeed and result compares equal to ``"some text"``, on both file accessors.

        #. Close files opened above

           **Description**

              Destroy both file accessor objects.

           **Expected Result**

              Both files are closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Close storage opened above

           **Description**

              Destroy file storage object.

           **Expected Result**

              File storage is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Recover all files in closed storage

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_None"))``.

           **Expected Result**

              Function succeeds.

        #. Open file storage (FS_Red_None)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_None"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Check all implementation files have original value (File1, unmodified)

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_None/File1_Red_None/<n>``
              with ``<n> == master`` compare equal to ``"some text"``.

           **Expected Result**

              Master file has content equal to ``"some text"``.

        #. Open file as read-only (File1_Red_None)

           **Description**

              Call ``OpenFileReadOnly("File1_Red_None")`` on opened file storage (FS_Red_None).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Check all implementation files have original value (File2, unmodified)

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_None/File2_Red_None_New/<n>``
              with ``<n> == master`` compare equal to ``"some text"``.

           **Expected Result**

              Master file has content equal to ``"some text"``.

        #. Open file as read-only (File2_Red_None_New)

           **Description**

              Call ``OpenFileReadOnly("File2_Red_None_New")`` on opened file storage (FS_Red_None).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds, and result compares equal to ``"some text"``.


      - Scenario 7: ``RecoverAllFiles(...)`` is called on a CRC only FileStorage where each file's CRC file is deleted before the storage is opened

        The intention of this test is to verify that if the CRC files are deleted a storage without MooN redundancy,
        ``RecoverAllFiles()`` returns ``PerErrc::kExtPartialRecovery`` because files without initial content were not
        successfully recovered.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_CRC to install it

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1_Red_CRC": "init content"
              - "File2_Red_CRC": "init content"

        #. Write some data to files "File4_Red_CRC_NoInit" and "File5_Red_CRC_NoInit"

           **Description**

              Do the following for both files:

              - Call ``OpenFileReadWrite(<file>, OpenMode::kTruncate | OpenMode::kAtTheBeginning)``
              - Call ``WriteText("some text")`` on the opened file accessor.
              - Call ``SyncToFile()`` on the opened file accessor.

           **Expected Result**

              Functions succeed for both files and the files have the following content:
              - "File4_Red_CRC_NoInit": "some text"
              - "File5_Red_CRC_NoInit": "some text"

        #. Close the application and start it again

           **Description**

              Exit the application and start the application again

           **Expected Result**

              Application is running again

        #. Delete the CRC files from the filesystem using a non-ara::per function

           **Description**

              Remove the following files using a non-ara::per function
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File1_Red_CRC/crc"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File2_Red_CRC/crc"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File4_Red_CRC_NoInit/crc"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File5_Red_CRC_NoInit/crc"

           **Expected Result**

              The files were removed from the filesystem.

        #. Call RecoverAllFiles

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function returns successfully


      - Scenario 8: ``RecoverAllFiles(...)`` is called on a CRC only FileStorage where each file's CRC file is deleted after the storage was opened

        The intention of this test is to verify that if the CRC files are deleted a storage without MooN redundancy,
        ``RecoverAllFiles()`` returns ``PerErrc::kExtPartialRecovery`` because files without initial content were not
        successfully recovered.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_CRC to install it

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_CRC"))``.
              Immediately close the storage

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1_Red_CRC": "init content"
              - "File2_Red_CRC": "init content"

        #. Write some data to files "File4_Red_CRC_NoInit" and "File5_Red_CRC_NoInit"

           **Description**

              Do the following for both files:

              - Call ``OpenFileReadWrite(<file>, OpenMode::kTruncate | OpenMode::kAtTheBeginning)``
              - Call ``WriteText("some text")`` on the opened file accessor.
              - Call ``SyncToFile()`` on the opened file accessor.

           **Expected Result**

              Functions succeed for both files and the files have the following content:
              - "File4_Red_CRC_NoInit": "some text"
              - "File5_Red_CRC_NoInit": "some text"

        #. Delete the CRC files from the filesystem using a non-ara::per function

           **Description**

              Remove the following files using a non-ara::per function
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File1_Red_CRC/crc"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File2_Red_CRC/crc"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File4_Red_CRC_NoInit/crc"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File5_Red_CRC_NoInit/crc"

           **Expected Result**

              The files were removed from the filesystem.

        #. Call RecoverAllFiles

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function returns successfully


      - Scenario 9: ``RecoverAllFiles(...)`` is called on a CRC only FileStorage, deleting the file directory for one file and the CRC file for another before opening the storage

        The intention of this test is to verify that if all file directories are deleted, ``RecoverAllFiles()`` returns
        successfully, because it can reset the files with initial content to their initial content and delete the files
        with updateStrategy == DELETE.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_CRC to install it

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1_Red_CRC": "init content"
              - "File2_Red_CRC": "init content"

        #. Write some data to files "File4_Red_CRC_NoInit" and "File5_Red_CRC_NoInit"

           **Description**

              Do the following for both files:

              - Call ``OpenFileReadWrite(<file>, OpenMode::kTruncate | OpenMode::kAtTheBeginning)``
              - Call ``WriteText("some text")`` on the opened file accessor.
              - Call ``SyncToFile()`` on the opened file accessor.

           **Expected Result**

              Functions succeed for both files and the files have the following content:
              - "File4_Red_CRC_NoInit": "some text"
              - "File5_Red_CRC_NoInit": "some text"

        #. Close the application and start it again

           **Description**

              Exit the application and start the application again

           **Expected Result**

              Application is running again

        #. Delete the file directory for all files in the storage using a non-ara::per function

           **Description**

              Remove the following directories using a non-ara::per function
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File1_Red_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File2_Red_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File4_Red_CRC_NoInit"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File5_Red_CRC_NoInit"

           **Expected Result**

              The directories were removed from the filesystem.

        #. Call RecoverAllFiles

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function returns successfully


      - Scenario 10: ``RecoverAllFiles(...)`` is called on a CRC only FileStorage, deleting the file directory for one file and the CRC file for another after opening the storage

        The intention of this test is to verify that if all file directories are deleted, ``RecoverAllFiles()`` returns
        successfully, because it can reset the files with initial content to their initial content and delete the files
        with updateStrategy == DELETE.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_CRC to install it

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_CRC"))``.
              Immediately close the storage

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1_Red_CRC": "init content"
              - "File2_Red_CRC": "init content"

        #. Write some data to files "File4_Red_CRC_NoInit" and "File5_Red_CRC_NoInit"

           **Description**

              Do the following for both files:

              - Call ``OpenFileReadWrite(<file>, OpenMode::kTruncate | OpenMode::kAtTheBeginning)``
              - Call ``WriteText("some text")`` on the opened file accessor.
              - Call ``SyncToFile()`` on the opened file accessor.

           **Expected Result**

              Functions succeed for both files and the files have the following content:
              - "File4_Red_CRC_NoInit": "some text"
              - "File5_Red_CRC_NoInit": "some text"

        #. Delete the file directory for all files in the storage using a non-ara::per function

           **Description**

              Remove the following directories using a non-ara::per function
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File1_Red_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File2_Red_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File4_Red_CRC_NoInit"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/File5_Red_CRC_NoInit"

           **Expected Result**

              The directories were removed from the filesystem.

        #. Call RecoverAllFiles

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function returns successfully.
      

      - Scenario 11: ``RecoverAllFiles(...)`` is called on a CRC only FileStorage where the user_data directory is removed before opening the storage

        The intention of this test is to verify that if the user_data directory is deleted a storage without MooN
        redundancy, ``RecoverAllFiles()`` returns ``PerErrc::kExtRecoveryFailed`` because it cannot recover files that
        are lost.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_CRC to install it

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1_Red_CRC": "init content"
              - "File2_Red_CRC": "init content"

        #. Close the application and start it again

           **Description**

              Exit the application and start the application again

           **Expected Result**

              Application is running again

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the following directory using a non-ara::per function
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/"

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call RecoverAllFiles

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function returns ``PerErrc::kExtRecoveryFailed``
      
      
      - Scenario 12: ``RecoverAllFiles(...)`` is called on a CRC only FileStorage where the user_data directory is removed after opening the storage

        The intention of this test is to verify that if the user_data directory is deleted a storage without MooN
        redundancy, ``RecoverAllFiles()`` returns ``PerErrc::kExtRecoveryFailed`` because it cannot recover files that
        are lost.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_CRC to install it

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_CRC"))``.
              Immediately close the storage

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1_Red_CRC": "init content"
              - "File2_Red_CRC": "init content"

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the following directory using a non-ara::per function
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/"

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call RecoverAllFiles

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function returns ``PerErrc::kExtRecoveryFailed``


      - Scenario 13: ``RecoverAllFiles(...)`` is called on a CRC and MooN FileStorage where each file's CRC file is deleted before the storage is opened

        The intention of this test is to verify that if the CRC files are deleted a storage with CRC and MooN redundancy,
        ``RecoverAllFiles()`` returns successfully, because it can recover the files from the redundant copies.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_MooN_CRC to install it and then write new content to them

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function is successful and the files have the following content:
              - "File1_Red_MooN_CRC": "some text"
              - "File2_Red_MooN_CRC": "some text"
              - "File3_Red_MooN_CRC": "some text"
              - "File4_Red_MooN_CRC": "some text"
              - "File5_Red_MooN_CRC": "some text"
              - "File6_Red_MooN_CRC": "some text"

        #. Close the application and start it again

           **Description**

              Exit the application and start the application again

           **Expected Result**

              Application is running again

        #. Delete the CRC files from the filesystem using a non-ara::per function

           **Description**

              Remove the following files using a non-ara::per function
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File1_Red_MooN_CRC/crc"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File2_Red_MooN_CRC/crc"

           **Expected Result**

              The files were removed from the filesystem.

        #. Call RecoverAllFiles

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function succeeds and the files have the content "some text"


      - Scenario 14: ``RecoverAllFiles(...)`` is called on a CRC and MooN FileStorage where each file's CRC file is deleted after the storage was opened

        The intention of this test is to verify that if the CRC files are deleted a storage with CRC and MooN redundancy,
        ``RecoverAllFiles()`` returns successfully, because it can recover the files from the redundant copies.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_MooN_CRC to install it and then write new content to them

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function is successful and the files have the following content:
              - "File1_Red_MooN_CRC": "some text"
              - "File2_Red_MooN_CRC": "some text"
              - "File3_Red_MooN_CRC": "some text"
              - "File4_Red_MooN_CRC": "some text"
              - "File5_Red_MooN_CRC": "some text"
              - "File6_Red_MooN_CRC": "some text"

        #. Delete the CRC files from the filesystem using a non-ara::per function

           **Description**

              Remove the following files using a non-ara::per function
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File1_Red_MooN_CRC/crc"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File2_Red_MooN_CRC/crc"

           **Expected Result**

              The files were removed from the filesystem.

        #. Call RecoverAllFiles

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function succeeds and the files have the content "some text"


      - Scenario 15: ``RecoverAllFiles(...)`` is called on a CRC and MooN FileStorage, deleting the file directory for one file and the CRC file for another before opening the storage

        The intention of this test is to verify that if all file directories are deleted, ``RecoverAllFiles()`` returns
        successfully, because it has reset all the files to their initial content.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_MooN_CRC to install it

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function is successful and the files have the following content:
              - "File1_Red_MooN_CRC": "some text"
              - "File2_Red_MooN_CRC": "some text"
              - "File3_Red_MooN_CRC": "some text"
              - "File4_Red_MooN_CRC": "some text"
              - "File5_Red_MooN_CRC": "some text"
              - "File6_Red_MooN_CRC": "some text"

        #. Close the application and start it again

           **Description**

              Exit the application and start the application again

           **Expected Result**

              Application is running again

        #. Delete the file directory for all files in the storage using a non-ara::per function

           **Description**

              Remove the following directories using a non-ara::per function
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File1_Red_MooN_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File2_Red_MooN_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File3_Red_MooN_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File4_Red_MooN_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File5_Red_MooN_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File6_Red_MooN_CRC"

           **Expected Result**

              The directories were removed from the filesystem.

        #. Call RecoverAllFiles

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function succeeds and the files have the content "init content"


      - Scenario 16: ``RecoverAllFiles(...)`` is called on a CRC and MooN FileStorage, deleting the file directory for one file and the CRC file for another after opening the storage

        The intention of this test is to verify that if all file directories are deleted, ``RecoverAllFiles()`` returns
        successfully, because it has reset all the files to their initial content.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_CRC to install it

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_CRC"))``.
              Immediately close the storage

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1_Red_CRC": "init content"
              - "File2_Red_CRC": "init content"

        #. Delete the file directory for all files in the storage using a non-ara::per function

           **Description**

              Remove the following directories using a non-ara::per function
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File1_Red_MooN_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File2_Red_MooN_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File3_Red_MooN_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File4_Red_MooN_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File5_Red_MooN_CRC"
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/File6_Red_MooN_CRC"

           **Expected Result**

              The directories were removed from the filesystem.

        #. Call RecoverAllFiles

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function succeeds and the files have the content "init content"


      - Scenario 17: ``RecoverAllFiles(...)`` is called on a CRC and MooN FileStorage where the user_data directory is removed before opening the storage

        The intention of this test is to verify that if the user_data directory is deleted for a storage with CRC and
        MooN redundancy, ``RecoverAllFiles()`` returns ``PerErrc::kExtRecoveryFailed`` because it cannot recover files
        that are lost.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_MooN_CRC to install it and then write new content to them

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1_Red_MooN_CRC": "some text"
              - "File2_Red_MooN_CRC": "some text"

        #. Close the application and start it again

           **Description**

              Exit the application and start the application again

           **Expected Result**

              Application is running again

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the following directory using a non-ara::per function
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data"

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call RecoverAllFiles

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function returns ``PerErrc::kExtRecoveryFailed``


      - Scenario 18: ``RecoverAllFiles(...)`` is called on a CRC and MooN FileStorage where the user_data directory is removed after opening the storage

        The intention of this test is to verify that if the user_data directory is deleted for a storage with CRC and
        MooN redundancy, ``RecoverAllFiles()`` returns ``PerErrc::kExtRecoveryFailed`` because it cannot recover files
        that are lost.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_MooN_CRC to install it and then write new content to them

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1_Red_MooN_CRC": "some text"
              - "File2_Red_MooN_CRC": "some text"

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the following directory using a non-ara::per function
              - "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data"

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call RecoverAllFiles

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function returns ``PerErrc::kExtRecoveryFailed``


      - Scenario 19: ``RecoverAllFiles(...)`` called on a CRC only storage where all files are corrupted, expecting recovery callback

        The intention of this test is to verify that ``RecoverAllFiles()`` correctly calls the callback registered by
        ``RegisterRecoveryReportCallback()`` when called on a storage where some files are recoverable, but some are
        not. It is expected that all of the recovered files are listed in a callback with
        ``RecoveryReportKind::kFileRecovered`` and all files which had a failed recovery are listed in a callback with
        ``RecoveryReportKind::kFileRecoveryFailed``.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file storage (FS_Red_CRC)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Write some data to files "File3_Red_CRC_New", "File4_Red_CRC_NoInit" and "File5_Red_CRC_NoInit"

           **Description**

              Do the following for both files:

              - Call ``OpenFileReadWrite(<file>, OpenMode::kTruncate | OpenMode::kAtTheBeginning)``
              - Call ``WriteText("some text")`` on the opened file accessor.
              - Call ``SyncToFile()`` on the opened file accessor.

           **Expected Result**

              Functions succeed for both files and the files have the following content:
              - "File3_Red_CRC_New": "some text"
              - "File4_Red_CRC_NoInit": "some text"
              - "File5_Red_CRC_NoInit": "some text"

        #. Corrupt master file for all files in the storage

           **Description**

              Corrupt contents of the following file paths:

              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File1_Red_CRC/master``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File2_Red_CRC/master``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File3_Red_CRC_New/master``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File4_Red_CRC_NoInit/master``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File5_Red_CRC_NoInit/master``

           **Expected Result**

              Master files do not have content equal to ``"some text"``.

        #. Close storage opened above

           **Description**

              Destroy file storage object.

           **Expected Result**

              File storage is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Recover all files in opened storage

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function returns ``PerErrc::kExtPartialRecovery``

        #. Verify that the recovery report callback has listed the recovery status of all of the files 

           **Description**

              Check that the callback registered in the "Test Preparation" stage contained the following element and ``RecoveryReportKind`` combinations:

              - ``File1_Red_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File2_Red_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File3_Red_CRC_New`` & ``RecoveryReportKind::kFileRecoveryFailed``
              - ``File4_Red_CRC_NoInit`` & ``RecoveryReportKind::kFileRecovered``
              - ``File5_Red_CRC_NoInit`` & ``RecoveryReportKind::kFileRecovered``

           **Expected Result**

              The recovery report callbacks happened as expected.

           **Note**

              The data collection for this step may have happened earlier in the test case due to the nature of callback functions


      - Scenario 20: ``RecoverAllFiles(...)`` called on a CRC only storage where only some of the files are successfully recovered after corruption

        The intention of this test is to verify that ``RecoverAllFiles()`` correctly calls the callback registered by
        ``RegisterRecoveryReportCallback()`` when called on a storage where some files are recoverable, but some are
        not. It is expected that all of the recovered files are listed in a callback with
        ``RecoveryReportKind::kFileRecovered`` and all files which had a failed recovery are listed in a callback with
        ``RecoveryReportKind::kFileRecoveryFailed``.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file storage (FS_Red_CRC)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Write some data to files "File3_Red_CRC_New", "File4_Red_CRC_NoInit" and "File5_Red_CRC_NoInit"

           **Description**

              Do the following for both files:

              - Call ``OpenFileReadWrite(<file>, OpenMode::kTruncate | OpenMode::kAtTheBeginning)``
              - Call ``WriteText("some text")`` on the opened file accessor.
              - Call ``SyncToFile()`` on the opened file accessor.

           **Expected Result**

              Functions succeed for both files and the files have the following content:
              - "File3_Red_CRC_New": "some text"
              - "File4_Red_CRC_NoInit": "some text"
              - "File5_Red_CRC_NoInit": "some text"

        #. Delete the file directories for File2_Red_CRC and File5_Red_CRC_NoInit in the storage

           **Description**

              Delete the following file paths:

              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File2_Red_CRC``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File3_Red_CRC_New``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File5_Red_CRC_NoInit``

           **Expected Result**

              The directories were successfully removed from the filesystem.

        #. Close storage opened above

           **Description**

              Destroy file storage object.

           **Expected Result**

              File storage is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Recover all files in opened storage

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function returns ``PerErrc::kExtPartialRecovery``

        #. Verify that the recovery report callback has listed the recovery status of all of the files 

           **Description**

              Check that the callback registered in the "Test Preparation" stage contained the following element and ``RecoveryReportKind`` combinations:

              - ``File1_Red_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File2_Red_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File3_Red_CRC_New`` & ``RecoveryReportKind::kFileRecoveryFailed``
              - ``File4_Red_CRC_NoInit`` & ``RecoveryReportKind::kFileRecovered``
              - ``File5_Red_CRC_NoInit`` & ``RecoveryReportKind::kFileRecovered``

           **Expected Result**

              The recovery report callbacks happened as expected.

           **Note**

              The data collection for this step may have happened earlier in the test case due to the nature of callback functions


      - Scenario 21: ``RecoverAllFiles(...)`` called on a CRC only storage where none of the files are successfully recovered after corruption

        The intention of this test is to verify that ``RecoverAllFiles()`` correctly calls the callback registered by
        ``RegisterRecoveryReportCallback()`` when called on a storage with files that are not recoverable. It is
        expected that all files which had a failed recovery are listed in a callback with
        ``RecoveryReportKind::kFileRecoveryFailed``.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file storage (FS_Red_CRC)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Write some data to files "File3_Red_CRC_New", "File4_Red_CRC_NoInit" and "File5_Red_CRC_NoInit"

           **Description**

              Do the following for both files:

              - Call ``OpenFileReadWrite(<file>, OpenMode::kTruncate | OpenMode::kAtTheBeginning)``
              - Call ``WriteText("some text")`` on the opened file accessor.
              - Call ``SyncToFile()`` on the opened file accessor.

           **Expected Result**

              Functions succeed for both files and the files have the following content:
              - "File3_Red_CRC_New": "some text"
              - "File4_Red_CRC_NoInit": "some text"
              - "File5_Red_CRC_NoInit": "some text"

        #. Delete the file directories for all files in the storage

           **Description**

              Delete the following file paths:

              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File1_Red_CRC``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File2_Red_CRC``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File3_Red_CRC_New``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File4_Red_CRC_NoInit``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/File5_Red_CRC_NoInit``

           **Expected Result**

              The directories were successfully removed from the filesystem.

        #. Close storage opened above

           **Description**

              Destroy file storage object.

           **Expected Result**

              File storage is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Recover all files in opened storage

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_CRC"))``.

           **Expected Result**

              Function returns ``PerErrc::kExtPartialRecovery``

        #. Verify that the recovery report callback has listed the recovery status of all of the files 

           **Description**

              Check that the callback registered in the "Test Preparation" stage contained the following element and ``RecoveryReportKind`` combinations:

              - ``File1_Red_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File2_Red_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File3_Red_CRC_New`` & ``RecoveryReportKind::kFileRecoveryFailed``
              - ``File4_Red_CRC_NoInit`` & ``RecoveryReportKind::kFileRecovered``
              - ``File5_Red_CRC_NoInit`` & ``RecoveryReportKind::kFileRecovered``

           **Expected Result**

              The recovery report callbacks happened as expected.

           **Note**

              The data collection for this step may have happened earlier in the test case due to the nature of callback functions


      - Scenario 22: ``RecoverAllFiles(...)`` called on a CRC and MooN storage where all files are successfully recovered after corruption

        The intention of this test is to verify that ``RecoverAllFiles()`` correctly calls the callback registered by
        ``RegisterRecoveryReportCallback()`` when called on a storage with files that are all recoverable. It is
        expected that all files which had a failed recovery are listed in a callback with
        ``RecoveryReportKind::kFileRecoveryFailed``.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file storage (FS_Red_MooN_CRC)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Corrupt master file for all files in the storage

           **Description**

              Corrupt contents of the following file paths:

              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File1_Red_MooN_CRC/master``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File2_Red_MooN_CRC/master``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File3_Red_MooN_CRC/master``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File4_Red_MooN_CRC/master``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File5_Red_MooN_CRC/master``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File6_Red_MooN_CRC/master``

           **Expected Result**

              Master files do not have content equal to ``"some text"``.

        #. Close storage opened above

           **Description**

              Destroy file storage object.

           **Expected Result**

              File storage is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Recover all files in opened storage

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function succeeds.

        #. Verify that the recovery report callback has listed the recovery status of all of the files 

           **Description**

              Check that the callback registered in the "Test Preparation" stage contained the following element and ``RecoveryReportKind`` combinations:

              - ``File1_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File2_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File3_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File4_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File5_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File6_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecovered``

           **Expected Result**

              The recovery report callbacks happened as expected.

           **Note**

              The data collection for this step may have happened earlier in the test case due to the nature of callback functions


      - Scenario 23: ``RecoverAllFiles(...)`` called on a CRC and MooN storage where only some of the files are successfully recovered after corruption

        The intention of this test is to verify that ``RecoverAllFiles()`` correctly calls the callback registered by
        ``RegisterRecoveryReportCallback()`` when called on a storage with files that are all recoverable (by resetting
        to initial content). It is expected that all files which had a failed recovery are listed in a callback with
        ``RecoveryReportKind::kFileRecoveryFailed``.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file storage (FS_Red_MooN_CRC)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Delete the file directories for File1, File2 and File3 in the storage

           **Description**

              Delete the following file paths:

              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File1_Red_MooN_CRC``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File2_Red_MooN_CRC``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File3_Red_MooN_CRC``

           **Expected Result**

              The directories were successfully removed from the filesystem.

        #. Close storage opened above

           **Description**

              Destroy file storage object.

           **Expected Result**

              File storage is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Recover all files in opened storage

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function succeeds.

        #. Verify that the recovery report callback has listed the recovery status of all of the files 

           **Description**

              Check that the callback registered in the "Test Preparation" stage contained the following element and ``RecoveryReportKind`` combinations:

              - ``File1_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File2_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File3_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File4_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File5_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecovered``
              - ``File6_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecovered``

           **Expected Result**

              The recovery report callbacks happened as expected.

           **Note**

              The data collection for this step may have happened earlier in the test case due to the nature of callback functions


      - Scenario 24: ``RecoverAllFiles(...)`` called on a CRC and MooN storage where none of the files are successfully recovered after corruption

        The intention of this test is to verify that ``RecoverAllFiles()`` correctly calls the callback registered by
        ``RegisterRecoveryReportCallback()`` when called on a storage with files that are all recoverable (by resetting
        to initial content). It is expected that all files which had a failed recovery are listed in a callback with
        ``RecoveryReportKind::kFileRecoveryFailed``.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file storage (FS_Red_MooN_CRC)

           **Description**

              Call ``OpenFileStorage(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Valid ``FileStorage`` handle is returned.

        #. Delete the file directories for all files in the storage

           **Description**

              Delete the following file paths:

              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File1_Red_MooN_CRC``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File2_Red_MooN_CRC``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File3_Red_MooN_CRC``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File4_Red_MooN_CRC``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File5_Red_MooN_CRC``
              - ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File6_Red_MooN_CRC``

           **Expected Result**

              The directories were successfully removed from the filesystem.

        #. Close storage opened above

           **Description**

              Destroy file storage object.

           **Expected Result**

              File storage is closed.

           **Note**

              This step may happen invisibly in the code at the end of a scope.

        #. Recover all files in opened storage

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_MooN_CRC"))``.

           **Expected Result**

              Function succeeds.

        #. Verify that the recovery report callback has listed the recovery status of all of the files 

           **Description**

              Check that the callback registered in the "Test Preparation" stage contained the following element and ``RecoveryReportKind`` combinations:

              - ``File1_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecoveryFailed``
              - ``File2_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecoveryFailed``
              - ``File3_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecoveryFailed``
              - ``File4_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecoveryFailed``
              - ``File5_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecoveryFailed``
              - ``File6_Red_MooN_CRC`` & ``RecoveryReportKind::kFileRecoveryFailed``

           **Expected Result**

              The recovery report callbacks happened as expected.

           **Note**

              The data collection for this step may have happened earlier in the test case due to the nature of callback functions


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtRecoverAllFiles`` and execute ``run.sh``.

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFiles.*' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S7_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S8_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S9_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S10_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S11_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S12_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S13_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S14_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S15_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S16_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S17_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S18_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S19_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S20_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S21_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S22_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S23_' was successful
                 Execution of the binary 'BtRecoverAllFiles' with filter 'BtRecoverAllFilesIsolated.*S24_' was successful

            - File ``BtRecoverAllFiles_S1_to_S6.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S7.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S8.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S9.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S10.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S11.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S12.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S13.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S14.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S15.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S16.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S17.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S18.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S19.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S20.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S21.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S22.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S23.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_S24.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)

            - File ``BtRecoverAllFiles_S1_to_S6_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 6 tests.``
            - File ``BtRecoverAllFiles_S7_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S8_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S9_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S10_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S11_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S12_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S13_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S14_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S15_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S16_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S17_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S18_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S19_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S20_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S21_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S22_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S23_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverAllFiles_S24_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``