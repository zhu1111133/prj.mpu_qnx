.. test_spec:: BtRecoverAllFiles
   :id: TS_BINARY_RECOVER_ALL_FILES
   :status: accepted
   :tests: SWS_PER_00335, SWS_PER_00454, SC_PER_PIPELINE, SC_PER_FILE_STORAGE, SB_LIB_RB_PER,
           TPS_MANI_01000, TPS_MANI_01020, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_RECOVER_ALL_FILES_1_TO_5, TR_BINARY_RECOVER_ALL_FILES_6, TR_BINARY_RECOVER_ALL_FILES_7,
                  TR_BINARY_RECOVER_ALL_FILES_8, TR_BINARY_RECOVER_ALL_FILES_9, TR_BINARY_RECOVER_ALL_FILES_10,
                  TR_BINARY_RECOVER_ALL_FILES_11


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

                    SoftwareCluster.version = 1.0.0-0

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

                    SoftwareCluster.version = 1.0.0-0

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

                    SoftwareCluster.version = 1.0.0-0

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

                    SoftwareCluster.version = 1.0.0-0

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

        #. Corrupt all MOutOfN backups on File1

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File1_Red_MooN_CRC/<n>``
              with ``<n> in [1..3]``.

           **Expected Result**

              No MOutOfN backups have content equal to ``"some text"``.

        #. Overwrite all MOutOfN backups on File2

           **Description**

              Set contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File2_Red_MooN_CRC/<n>``
              with ``<n> == [1..3]`` to ``"alt text"``.

           **Expected Result**

              All MOutOfN backups have content equal to ``"alt text"``.

        #. Corrupt master file and all but one MOutOfN backups on File3

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File3_Red_MooN_CRC/<n>``
              with ``<n> in [1..2]`` and ``<n> == master``.

           **Expected Result**

              No MOutOfN backups (except one) or master file have content equal to ``"some text"``.

        #. Corrupt master and CRC files on File4

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File4_Red_MooN_CRC/<n>``
              with ``<n> == crc`` and ``<n> == master``.

           **Expected Result**

              Neither master nor CRC file have old content.

        #. Corrupt master and CRC files and all MOutOfN backups on File5

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/File5_Red_MooN_CRC/<n>``
              with ``<n> == crc`` and ``<n> == master`` and ``<n> in [1..3]``.

           **Expected Result**

              Neither master nor CRC file nor any MOutOfN backups have old content.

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

              Master file and all MOutOfN backups have content equal to ``"init content"``, with correct corresponding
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
        | File2_Red_MooN        | overwrite | overwrite 1   | convert  |
        +-----------------------+-----------+---------------+----------+
        | File3_Red_MooN        | -         | corrupt N     | revert   |
        +-----------------------+-----------+---------------+----------+
        | File4_Red_MooN_NoInit | -         | corrupt N     | delete   |
        +-----------------------+-----------+---------------+----------+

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

        #. Corrupt master file and one MOutOfN backup on File1

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN/File1_Red_MooN/<n>``
              with ``<n> == 1`` and ``<n> == master``.

           **Expected Result**

              Neither master file nor first MOutOfN backup file have contents equal to ``"some text"``.

        #. Overwrite master file and one MOutOfN backup on File2

           **Description**

              Set contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN/File2_Red_MooN/<n>``
              with ``<n> == 1`` and ``<n> == master`` to ``"alt text"``.

           **Expected Result**

              Both master file and first MOutOfN backup file have contents equal to ``"alt text"``.

        #. Corrupt all MOutOfN backups on File3

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN/File3_Red_MooN/<n>``
              with ``<n> == [1..3]``.

           **Expected Result**

              No MOutOfN backups have content equal to ``"some text"``.

        #. Corrupt all MOutOfN backups on File4

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN/File4_Red_MooN_NoInit/<n>``
              with ``<n> == [1..3]``.

           **Expected Result**

              No MOutOfN backups have content equal to ``"some text"``.

        #. Recover all files in closed storage

           **Description**

              Call ``RecoverAllFiles(InstanceSpecifier("FS_Red_MooN"))``.

           **Expected Result**

              Function succeeds.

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

              Master file and all MOutOfN backups have content equal to ``"some text"``.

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

              Master file and all MOutOfN backups have content equal to ``"alt text"``.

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

              Master file and all MOutOfN backups have content equal to ``"initial content"``.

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

        #. Check file is empty (File4, truncated)

           **Description**

              Call ``GetCurrentFileSize("File4_Red_MooN_NoInit")`` on opened file storage (FS_Red_MooN).

           **Expected Result**

              Function succeeds with result value ``0``.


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
        | File4_Red_CRC_NoInit | corrupt   | -             | delete   |
        +----------------------+-----------+---------------+----------+
        | File5_Red_CRC_NoInit | -         | corrupt       | delete   |
        +----------------------+-----------+---------------+----------+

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

              Function succeeds.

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

        #. Check file is empty (File4, truncated)

           **Description**

              Call ``GetCurrentFileSize("File4_Red_CRC_NoInit")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function succeeds with result value ``0``.

        #. Check file is empty (File5, truncated)

           **Description**

              Call ``GetCurrentFileSize("File5_Red_CRC_NoInit")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function succeeds with result value ``0``.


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


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtRecoverAllFiles`` and execute ``run.sh``.

         **Expected Result**

            - Output: ``Execution of the binary './BtRecoverAllFiles' with filter '*' was successful``
            - File ``BtRecoverAllFiles.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverAllFiles_stdout.log`` was created and contains the lines ``[  PASSED  ] 6 tests.``
