.. test_spec:: BtRecoverFile
   :id: TS_BINARY_RECOVER_FILE
   :status: accepted
   :tests: SWS_PER_00337, SWS_PER_00455, SC_PER_PIPELINE, SC_PER_FILE_STORAGE, SB_LIB_RB_PER,
           TPS_MANI_01000, TPS_MANI_01020, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_RECOVER_FILE_S1_TO_S18, TR_BINARY_RECOVER_FILE_S19, TR_BINARY_RECOVER_FILE_S20,
                  TR_BINARY_RECOVER_FILE_S21


   **Test Design**

      This test checks if ``RecoverFile(...)`` correctly recovers the data of a file when redundancy checks file.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``RecoverFile(...)`` called on an already opened file -> kResourceBusy.
      - Scenario 2: ``RecoverFile(...)`` called on a non-existent file -> kFileNotFound.
      - Scenario 3: ``RecoverFile(...)`` called on inaccessible file (EACCESS) -> kPhysicalStorageFailure.
      - Scenario 4: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with all MOutOfN backups corrupted, recovers data.
      - Scenario 5: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with all MOutOfN backups overwritten, recovers data.
      - Scenario 6: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with master file and all but 1 MOutOfN backups corrupted, recovers data.
      - Scenario 7: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with master and CRC file corrupted, recovers data.
      - Scenario 8: ``RecoverFile(...)`` called on file with only MOutOfN redundancyHandling, with master and 1 MOutOfN backups corrupted, recovers data.
      - Scenario 9: ``RecoverFile(...)`` called on file with only MOutOfN redundancyHandling, with master and 1 MOutOfN backups overwritten, converts data.
      - Scenario 10: ``RecoverFile(...)`` called on file with only MOutOfN redundancyHandling and initial content, with all backups corrupted, reverted to initial content.
      - Scenario 11: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and initial content, with master file corrupted, reverted to initial content.
      - Scenario 12: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and initial content, with CRC file corrupted, reverted to initial content.
      - Scenario 13: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and no initial content, with master file corrupted, deleted.
      - Scenario 14: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and no initial content, with CRC file corrupted, deleted.
      - Scenario 15: ``RecoverFile(...)`` called on file with initial content but no redundancyHandling, not modified.
      - Scenario 16: ``RecoverFile(...)`` called on file with no initial content or redundancyHandling, not modified.
      - Scenario 17: ``RecoverFile(...)`` called on new file with only CRC redundancyHandling, with CRC file corrupted, deleted.
      - Scenario 18: ``RecoverFile(...)`` called on non-corrupted file with MOutOfN and CRC redundancyHandling, not modified.
      - Scenario 19: ``RecoverFile(...)`` called on new non-corrupted file with MOutOfN and CRC redundancyHandling, not modified.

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

                    Path: ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC``

                    UpdateStrategy: KEEP_EXISTING

                    SoftwareCluster.version = 1.0.0-0

                    Redundancy: REDUNDANT

                    RedundancyHandling: M_OUT_OF_N & CHECKSUM_CRC

                    M/N: 2/3

                    CRC: ETHERNET(32)

                    ========================  ===============================================  ==============  ===============
                    Filename                                  Initial content                  UpdateStrategy  Initial Content
                    ========================  ===============================================  ==============  ===============
                    File_Red_MooN_CRC         /opt/vrte/apps/BtRecoverFile/per/initFiles/Init  OVERWRITE       init content
                    File_Red_MooN_CRC_NoInit  -                                                DELETE          -
                    ========================  ===============================================  ==============  ===============

                  - Name: FS_Red_MooN

                    Path: ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN``

                    UpdateStrategy: KEEP_EXISTING

                    SoftwareCluster.version = 1.0.0-0

                    Redundancy: REDUNDANT

                    RedundancyHandling: M_OUT_OF_N

                    M/N: 2/3

                    ====================  ===============================================  ==============  ===============
                    Filename                              Initial content                  UpdateStrategy  Initial Content
                    ====================  ===============================================  ==============  ===============
                    File_Red_MooN         /opt/vrte/apps/BtRecoverFile/per/initFiles/Init  OVERWRITE       init content
                    File_Red_MooN_NoInit  -                                                DELETE          -
                    ====================  ===============================================  ==============  ===============

                  - Name: FS_Red_CRC

                    Path: ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_CRC``

                    UpdateStrategy: KEEP_EXISTING

                    SoftwareCluster.version = 1.0.0-0

                    Redundancy: REDUNDANT

                    RedundancyHandling: CHECKSUM_CRC

                    CRC: ETHERNET(32)

                    ===================  ===============================================  ==============  ===============
                    Filename                             Initial content                  UpdateStrategy  Initial Content
                    ===================  ===============================================  ==============  ===============
                    File_Red_CRC         /opt/vrte/apps/BtRecoverFile/per/initFiles/Init  OVERWRITE       init content
                    File_Red_CRC_NoInit  -                                                DELETE          -
                    ===================  ===============================================  ==============  ===============

                  - Name: FS_Red_None

                    Path: ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_None``

                    UpdateStrategy: KEEP_EXISTING

                    SoftwareCluster.version = 1.0.0-0

                    Redundancy: -

                    RedundancyHandling: -

                    ====================  ===============================================  ==============  ===============
                    Filename                              Initial content                  UpdateStrategy  Initial Content
                    ====================  ===============================================  ==============  ===============
                    File_Red_None         /opt/vrte/apps/BtRecoverFile/per/initFiles/Init  OVERWRITE       init content
                    File_Red_None_NoInit  -                                                DELETE          -
                    ====================  ===============================================  ==============  ===============

           **Expected Result:**

              Manifest exists.

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing the following folders and their contents:
              - ``/opt/vrte/apps/BtRecoverFile/var``,
              - ``/opt/vrte/apps/BtRecoverFile/per``,
              - ``/opt/vrte/dynamic/apps/BtRecoverFile``

           **Expected Result**

              No data is stored for the application.

        #. Setup init file

           **Description**

              Create file ``/opt/vrte/apps/BtRecoverFile/per/initFiles/Init``.
              Write ``init content`` to created file.

           **Expected Result**

              Readable file exists with path ``/opt/vrte/apps/BtRecoverFile/per/initFiles/Init`` and content ``init content``.

        #. Initialize persistency

           **Description**

              Call ``ara::core::Initialize()``.

           **Expected Result**

              Operation is successful.

        #. Open all FileStorages (install manifest)

           **Description**

              Call ``ara::per::OpenFileStorage(ara::core::InstanceSpecifier("<fsName>"))`` with ``<fsName>`` having the following values:
              - ``FS_Red_MooN_CRC``
              - ``FS_Red_MooN``
              - ``FS_Red_CRC``
              - ``FS_Red_None``

           **Expected Result**

              All four function calls are successful and return valid FileStorage handles


      - Scenario 1: ``RecoverFile(...)`` called on an already opened file -> kResourceBusy.

        The intention of this test is to check that ``RecoverFile(...)`` will fail with ``kResourceBusy`` when called
        on a file that is already open, both ReadOnly and ReadWrite.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file as read-only (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadOnly("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Recover file while open for reading

           **Description**

              Call ``RecoverFile("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Error ``kResourceBusy`` is returned.

        #. Close read-only file

           **Description**

              Destroy ``ReadAccessor`` handle to close file.

           **Expected Result**

              File is closed.

        #. Open file as read-write (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadWrite("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Recover file while open for reading and writing

           **Description**

              Call ``RecoverFile("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Error ``kResourceBusy`` is returned.


      - Scenario 2: ``RecoverFile(...)`` called on a non-existent file -> kFileNotFound.

        The intention of this test is to check that ``RecoverFile(...)`` will fail with ``kFileNotFound`` when called
        on a successfully opened file storage that does not contain the named file.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Check that file does not exist (File_Does_Not_Exist)

           **Description**

              Call ``FileExists("File_Does_Not_Exist")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Function succeeds and result is ``false``.

        #. Attempt to recover non-existent file

           **Description**

              Call ``RecoverFile("File_Does_Not_Exist")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Error ``kFileNotFound`` is returned.


      - Scenario 3: ``RecoverFile(...)`` called on inaccessible file (EACCESS) -> kPhysicalStorageFailure.

        The intention of this test is to check that ``RecoverFile(...)`` will fail with ``kPhysicalStorageFailure``
        when called on a file that cannot be accessed by the underlying implementation.

        .. note::
           This test cannot currently be run because emulating physical storage would be tested by changing file
           privileges, and tests are run as root. Check WI #29307 to see if this has been resolved.


      - Scenario 4: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with all MOutOfN backups corrupted, recovers data.

        The intention of this test is to check that if there are not at least M copies of the file with matching content,
        but master and CRC files match, then ``RecoverFile(...)`` will recover all files to state of master file.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file as read-write (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadWrite("File_Red_MooN_CRC", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Corrupt all MOutOfN backups on closed file

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/File_Red_MooN_CRC/<n>``
              with ``<n> in [1..3]``.

           **Expected Result**

              No MOutOfN backups have content equal to ``"some text"``.

        #. Recover file with corrupted implementation files

           **Description**

              Call ``RecoverFile("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Function succeeds.

        #. Check all corrupted implementation files were recovered

           **Description**

              Check contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/File_Red_MooN_CRC/<n>``
              with ``<n> in [1..3]`` compares equal to ``"some text"``.

           **Expected Result**

              All files have content equal to ``"some text"``.

        #. Open file as read-only (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadOnly("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"some text"``.


      - Scenario 5: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with all MOutOfN backups overwritten, recovers data.

        The intention of this test is to check that if M out of N backup copies match, master and CRC files match, but
        master contents does not match matching MOutOfN contents, then ``RecoverFile(...)`` will recover all files to
        state of master file, effectively having CRC override MOutOfN.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file as read-write (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadWrite("File_Red_MooN_CRC", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Overwrite all MOutOfN backups on closed file

           **Description**

              Set contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/File_Red_MooN_CRC/<n>``
              with ``<n> == [1..3]`` to ``"alt text"``.

           **Expected Result**

              All MOutOfN backups have content equal to ``"alt text"``.

        #. Recover file with overwritten implementation files

           **Description**

              Call ``RecoverFile("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Function succeeds.

        #. Check all corrupted implementation files were recovered

           **Description**

              Check contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/File_Red_MooN_CRC/<n>``
              with ``<n> in [1..3]`` compare equal to ``"some text"``.

           **Expected Result**

              All MOutOfN backups have content equal to ``"some text"``.

        #. Open file as read-only (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadOnly("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"some text"``.


      - Scenario 6: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with master file and all but 1 MOutOfN backups corrupted, recovers data.

        The intention of this test is to check that if MOutOfN is not satisfied (M copies do not match), and CRC file
        does not match master but matches at least 1 MOutOfN backup copies, then ``RecoverFile(...)`` will recover all
        files to state of backup copy matching CRC.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file as read-write (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadWrite("File_Red_MooN_CRC", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Corrupt master file and all but one MOutOfN backups

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/File_Red_MooN_CRC/<n>``
              with ``<n> in [1..2]`` and ``<n> == master``.

           **Expected Result**

              No MOutOfN backups (except one) or master file have content equal to ``"some text"``.

        #. Recover file with corrupted implementation files

           **Description**

              Call ``RecoverFile("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Function succeeds.

        #. Check all corrupted implementation files were recovered

           **Description**

              Check contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/File_Red_MooN_CRC/<n>``
              with ``<n> in [1..2]`` and ``<n> == master`` compares equal to ``"some text"``.

           **Expected Result**

              All files have content equal to ``"some text"``.

        #. Open file as read-only (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadOnly("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"some text"``.


      - Scenario 7: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with master and CRC file corrupted, recovers data.

        The intention of this test is to check that if master and CRC files are corrupted, then ``RecoverFile(...)``
        will recover all files to state of MOutOfN files.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file as read-write (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadWrite("File_Red_MooN_CRC", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Corrupt master and CRC files

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/File_Red_MooN_CRC/<n>``
              with ``<n> == crc`` and ``<n> == master``.

           **Expected Result**

              Neither master nor CRC file have old content.

        #. Recover file with corrupted implementation files

           **Description**

              Call ``RecoverFile("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Function succeeds.

        #. Check all corrupted implementation files were recovered

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/File_Red_MooN_CRC/<n>``
              with ``<n> == master`` compares equal to ``"some text"``.

           **Expected Result**

              Master file has content equal to ``"some text"``, with corrected corresponding CRC file.

        #. Open file as read-only (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadOnly("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"some text"``.


      - Scenario 8: ``RecoverFile(...)`` called on file with only MOutOfN redundancyHandling, with master and 1 MOutOfN backups corrupted, recovers data.

        The intention of this test is to check that if MOutOfN is satisfied (M copies match), then ``RecoverFile(...)``
        will recover all files to the state of matching MOutOfN files.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file as read-write (File_Red_MooN)

           **Description**

              Call ``OpenFileReadWrite("File_Red_MooN", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage(FS_Red_MooN).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Corrupt master file and one MOutOfN backup

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN/File_Red_MooN/<n>``
              with ``<n> == 1`` and ``<n> == master``.

           **Expected Result**

              Neither master file nor first MOutOfN backup file have contents equal to ``"some text"``.

        #. Recover file with corrupted implementation files

           **Description**

              Call ``RecoverFile("File_Red_MooN")`` on opened file storage (FS_Red_MooN).

           **Expected Result**

              Function succeeds.

        #. Check all corrupted implementation files were recovered

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN/File_Red_MooN/<n>``
              with ``<n> == 1`` and ``<n> == master`` compares equal to ``"some text"``.

           **Expected Result**

              Master file and first MOutOfN backup have content equal to ``"some text"``.

        #. Open file as read-only (File_Red_MooN)

           **Description**

              Call ``OpenFileReadOnly("File_Red_MooN")`` on opened file storage (FS_Red_MooN).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"some text"``.


      - Scenario 9: ``RecoverFile(...)`` called on file with only MOutOfN redundancyHandling, with master and 1 MOutOfN backups overwritten, converts data.

        The intention of this test is to check that if half the files (master and mn1) have contents A, and half the
        files (mn2 and mn3) have contents B, that ``RecoverFile(...)`` will look at master and mn1 and recover all files
        to state of backup copies with contents A, rather than either failing recovery (and then ``ReadText()`` would
        fail with ``kValidationFailed``), or all files having contents B.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file as read-write (File_Red_MooN)

           **Description**

              Call ``OpenFileReadWrite("File_Red_MooN", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage(FS_Red_MooN).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Overwrite master file and one MOutOfN backup

           **Description**

              Set contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN/File_Red_MooN/<n>``
              with ``<n> == 1`` and ``<n> == master`` to ``"alt text"``.

           **Expected Result**

              Both master file and first MOutOfN backup file have contents equal to ``"alt text"``.

        #. Recover file with overwritten implementation files

           **Description**

              Call ``RecoverFile("File_Red_MooN")`` on opened file storage (FS_Red_MooN).

           **Expected Result**

              Function succeeds.

        #. Check all implementation files were converted

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN/File_Red_MooN/<n>``
              with ``<n> in [1..3]`` and ``<n> == master`` compares equal to ``"alt text"``.

           **Expected Result**

              Master file and all three MOutOfN backups have content equal to ``"alt text"``.

        #. Open file as read-only (File_Red_MooN)

           **Description**

              Call ``OpenFileReadOnly("File_Red_MooN")`` on opened file storage (FS_Red_MooN).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"alt text"``.


      - Scenario 10: ``RecoverFile(...)`` called on file with only MOutOfN redundancyHandling and initial content, with all backups corrupted, reverted to initial content.

        The intention of this test is to check that if all MOutOfN backup copies are corrupted, then ``RecoverFile(...)``
        will recognise that the file is unrecoverable and will call ``ResetFile(...)``, which in this case will result
        in the file being reset to its initial content.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file as read-write (File_Red_MooN)

           **Description**

              Call ``OpenFileReadWrite("File_Red_MooN", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_MooN).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Corrupt all MOutOfN backups

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN/File_Red_MooN/<n>``
              with ``<n> == [1..3]``.

           **Expected Result**

              No MOutOfN backups have content equal to ``"some text"``.

        #. Recover file with corrupted implementation files

           **Description**

              Call ``RecoverFile("File_Red_MooN")`` on opened file storage (FS_Red_MooN).

           **Expected Result**

              Function succeeds.

        #. Check all implementation files were reverted to initial content

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN/File_Red_MooN/<n>``
              with ``<n> in [1..3]`` and ``<n> == master`` compare equal to ``"init content"``.

           **Expected Result**

              Master file and all MOutOfN backups have content equal to ``"init content"``.

        #. Open file as read-only (File_Red_MooN)

           **Description**

              Call ``OpenFileReadOnly("File_Red_MooN")`` on opened file storage (FS_Red_MooN).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"init content"``.


      - Scenario 11: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and initial content, with master file corrupted, reverted to initial content.

        The intention of this test is to check that if master file does not match CRC because master file was corrupted,
        then ``RecoverFile(...)`` will recognise that the file is unrecoverable and will call ``ResetFile(...)``, which
        in this case will result in the file being reset to its initial content.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file as read-write (File_Red_CRC)

           **Description**

              Call ``OpenFileReadWrite("File_Red_CRC", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Corrupt master file

           **Description**

              Corrupt contents of file at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_CRC/File_Red_CRC/<n>``
              with ``<n> == master``.

           **Expected Result**

              Master file does not have content equal to ``"some text"``.

        #. Recover file with corrupted implementation file

           **Description**

              Call ``RecoverFile("File_Red_CRC")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function succeeds.

        #. Check all implementation files were reverted to initial content

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_CRC/File_Red_CRC/<n>``
              with ``<n> == master`` compares equal to ``"init content"``.

           **Expected Result**

              Master file has content equal to ``"init content"``, with corrected corresponding CRC file.

        #. Open file as read-only (File_Red_CRC)

           **Description**

              Call ``OpenFileReadOnly("File_Red_CRC")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"init content"``.


      - Scenario 12: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and initial content, with CRC file corrupted, reverted to initial content.

        The intention of this test is to check that if master file does not match CRC because CRC file was corrupted,
        then ``RecoverFile(...)`` will recognise that the file is unrecoverable and will call ``ResetFile(...)``, which
        in this case will result in the file being reset to its initial content.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file as read-write (File_Red_CRC)

           **Description**

              Call ``OpenFileReadWrite("File_Red_CRC", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Corrupt CRC file

           **Description**

              Corrupt contents of file at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_CRC/File_Red_CRC/<n>``
              with ``<n> == crc``.

           **Expected Result**

              CRC file does not have original content.

        #. Recover file with corrupted implementation file

           **Description**

              Call ``RecoverFile("File_Red_CRC")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function succeeds.

        #. Check all implementation files were reverted to initial content

           **Description**

              Check contents of file at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_CRC/File_Red_CRC/<n>``
              with ``<n> == master`` compares equal to ``"init content"``.

           **Expected Result**

              Master file has content equal to ``"init content"``, with corrected corresponding CRC file.

        #. Open file as read-only (File_Red_CRC)

           **Description**

              Call ``OpenFileReadOnly("File_Red_CRC")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"init content"``.


      - Scenario 13: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and no initial content, with master file corrupted, deleted.

        The intention of this test is to check that if master file does not match CRC because master file was corrupted,
        then ``RecoverFile(...)`` will recognise that the file is unrecoverable and will call ``ResetFile(...)``, which
        in this case will result in the file being deleted (updateStrategy is DELETE).

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Create file and open file as read-write (File_Red_CRC_NoInit)

           **Description**

              Call ``OpenFileReadWrite("File_Red_CRC_NoInit", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Corrupt master file

           **Description**

              Corrupt contents of file at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_CRC/File_Red_CRC_NoInit/<n>``
              with ``<n> == master``.

           **Expected Result**

              Master file does not have content equal to ``"some text"``.

        #. Recover file with corrupted implementation file

           **Description**

              Call ``RecoverFile("File_Red_CRC_NoInit")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function succeeds.

        #. Check that recovered file no longer exists

           **Description**

              Call ``FileExists("File_Red_CRC_NoInit")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function succeeds and result is ``false``.


      - Scenario 14: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and no initial content, with CRC file corrupted, deleted.

        The intention of this test is to check that if master file does not match CRC because CRC file was corrupted,
        then ``RecoverFile(...)`` will recognise that the file is unrecoverable and will call ``ResetFile(...)``, which
        in this case will result in the file being deleted (updateStrategy is DELETE).

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Create file and open file as read-write (File_Red_CRC_NoInit)

           **Description**

              Call ``OpenFileReadWrite("File_Red_CRC_NoInit", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Corrupt CRC file

           **Description**

              Corrupt contents of file at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_CRC/File_Red_CRC_NoInit/<n>``
              with ``<n> == crc``.

           **Expected Result**

              CRC file does not have original content.

        #. Recover file with corrupted implementation file

           **Description**

              Call ``RecoverFile("File_Red_CRC_NoInit")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function succeeds.

        #. Check that recovered file no longer exists

           **Description**

              Call ``FileExists("File_Red_CRC_NoInit")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function succeeds and result is ``false``.


      - Scenario 15: ``RecoverFile(...)`` called on file with initial content but no redundancyHandling, not modified.

        The intention of this test is to check that if no redundancyHandling is configured, then ``RecoverFile(...)``
        will not attempt recovery of the file, and will not modify it (i.e. not reset it to initial content).

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file as read-write (File_Red_None)

           **Description**

              Call ``OpenFileReadWrite("File_Red_None", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_None).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Recover modified file

           **Description**

              Call ``RecoverFile("File_Red_None")`` on opened file storage (FS_Red_None).

           **Expected Result**

              Function succeeds.

        #. Open file as read-only (File_Red_None)

           **Description**

              Call ``OpenFileReadOnly("File_Red_None")`` on opened file storage (FS_Red_None).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"some text"``.


      - Scenario 16: ``RecoverFile(...)`` called on file with no initial content or redundancyHandling, not modified.

        The intention of this test is to check that if no redundancyHandling is configured, then ``RecoverFile(...)``
        will not attempt recovery of the file, and will not modify it (i.e. not delete it just because it doesn't
        have initial content).

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Create file and open file as read-write (File_Red_None_NoInit)

           **Description**

              Call ``OpenFileReadWrite("File_Red_None_NoInit", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_None).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Recover modified file

           **Description**

              Call ``RecoverFile("File_Red_None_NoInit")`` on opened file storage (FS_Red_None).

           **Expected Result**

              Function succeeds.

        #. Check that recovered file still exists

           **Description**

              Call ``FileExists("File_Red_None_NoInit")`` on opened file storage (FS_Red_None).

           **Expected Result**

              Function succeeds and result is ``true``.

        #. Open file as read-only (File_Red_None_NoInit)

           **Description**

              Call ``OpenFileReadOnly("File_Red_None_NoInit")`` on opened file storage (FS_Red_None).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"some text"``.


      - Scenario 17: ``RecoverFile(...)`` called on new file with only CRC redundancyHandling, with CRC file corrupted, deleted.

        The intention of this test is to check that if a file that is not in the manifest but has redundancyHandling
        is made unrecoverable, then ``RecoverFile(...)`` will recognise that the file is unrecoverable and will call
        ``ResetFile(...)``, which in this case will result in the file being deleted.

        .. note::
           This test cannot currently be run because ``ResetFile(...)`` does not delete files that don't appear in
           the manifest. Check WI #35382 to see if this has been resolved.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Create new file and open file as read-write (File_New)

           **Description**

              Call ``OpenFileReadWrite("File_New", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Corrupt CRC file

           **Description**

              Corrupt contents of file at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_CRC/File_New/<n>``
              with ``<n> == crc``.

           **Expected Result**

              CRC file does not have original content.

        #. Recover file with corrupted implementation file

           **Description**

              Call ``RecoverFile("File_New")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function succeeds.

        #. Check that recovered file no longer exists

           **Description**

              Call ``FileExists("File_New")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function succeeds and result is ``false``.


      - Scenario 18: ``RecoverFile(...)`` called on non-corrupted file with MOutOfN and CRC redundancyHandling, not modified.

        The intention of this test is to check that if a file is not corrupted or overwritten, then ``RecoverFile(...)``
        will recognise that it is not in need of recovery, and will not modify it.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file as read-write (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadWrite("File_Red_MooN_CRC", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Recover modified file

           **Description**

              Call ``RecoverFile("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Function succeeds.

        #. Open file as read-only (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadOnly("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"some text"``.


      - Scenario 19: ``RecoverFile(...)`` called on new non-corrupted file with MOutOfN and CRC redundancyHandling, not modified.

        The intention of this test is to check that if a file is not corrupted or overwritten, then ``RecoverFile(...)``
        will recognise that it is not in need of recovery, and will not modify it, even if the file does not appear
        in the manifest.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Create new file and open file as read-write (File_New)

           **Description**

              Call ``OpenFileReadWrite("File_New", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadWriteAccessor`` handle is returned.

        #. Write data to opened file

           **Description**

              Call ``WriteText("some text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"some text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Recover modified file

           **Description**

              Call ``RecoverFile("File_New")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Function succeeds.

        #. Open file as read-only (File_New)

           **Description**

              Call ``OpenFileReadOnly("File_New")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"some text"``.


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtRecoverFile`` and execute ``run.sh``.

         **Expected Result**

            - Output: ``Execution of the binary './BtRecoverFile' with filter '*' was successful``
            - File ``BtRecoverFile.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverFile_stdout.log`` was created and contains the lines ``[  PASSED  ] 17 tests.`` and ``[  SKIPPED ] 2 tests, listed below:``
