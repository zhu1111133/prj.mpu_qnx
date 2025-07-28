.. test_spec:: BtRecoverFile
   :id: TS_BINARY_RECOVER_FILE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00337, SWS_PER_00455, SWS_PER_00472, SC_PER_PIPELINE, SC_PER_FILE_STORAGE, SB_LIB_RB_PER,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01149,
           PER_TPS_MANI_01142, PER_TPS_MANI_01205, PER_TPS_MANI_01206, PER_TPS_MANI_01321, PER_TPS_MANI_01322,
           PER_TPS_MANI_01139, PER_TPS_MANI_01140
   :satisfied_by: TR_BINARY_RECOVER_FILE_S1_TO_S21, TR_BINARY_RECOVER_FILE_S22, TR_BINARY_RECOVER_FILE_S23,
                  TR_BINARY_RECOVER_FILE_S24, TR_BINARY_RECOVER_FILE_S25, TR_BINARY_RECOVER_FILE_S26,
                  TR_BINARY_RECOVER_FILE_S27, TR_BINARY_RECOVER_FILE_S28, TR_BINARY_RECOVER_FILE_S29,
                  TR_BINARY_RECOVER_FILE_S30
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      This test checks if ``RecoverFile(...)`` correctly recovers the data of a file when redundancy checks file.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``RecoverFile(...)`` called on an already opened file -> kResourceBusy.
      - Scenario 2: ``RecoverFile(...)`` called on a non-existent file -> kFileNotFound.
      - Scenario 3: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with all MOutOfN redundant copies corrupted, recovers data.
      - Scenario 4: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with all MOutOfN redundant copies overwritten, recovers data.
      - Scenario 5: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with master file and all but 1 MOutOfN redundant copies corrupted, recovers data.
      - Scenario 6: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with master and CRC file corrupted, recovers data.
      - Scenario 7: ``RecoverFile(...)`` called on file with only MOutOfN redundancyHandling, with master and 1 MOutOfN redundant copy corrupted, recovers data.
      - Scenario 8: ``RecoverFile(...)`` called on file with only MOutOfN redundancyHandling, with master and 1 MOutOfN redundant copy overwritten, converts data.
      - Scenario 9: ``RecoverFile(...)`` called on file with only MOutOfN redundancyHandling and initial content, with all redundant copies corrupted, reverted to initial content.
      - Scenario 10: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and initial content, with master file corrupted, reverted to initial content.
      - Scenario 11: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and initial content, with CRC file corrupted, reverted to initial content.
      - Scenario 12: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and no initial content, with master file corrupted, deleted.
      - Scenario 13: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and no initial content, with CRC file corrupted, deleted.
      - Scenario 14: ``RecoverFile(...)`` called on file with initial content but no redundancyHandling, not modified.
      - Scenario 15: ``RecoverFile(...)`` called on file with no initial content or redundancyHandling, not modified.
      - Scenario 16: ``RecoverFile(...)`` called on new file with only CRC redundancyHandling, with CRC file corrupted, deleted.
      - Scenario 17: ``RecoverFile(...)`` called on non-corrupted file with MOutOfN and CRC redundancyHandling, not modified.
      - Scenario 18: ``RecoverFile(...)`` called on new non-corrupted file with MOutOfN and CRC redundancyHandling, not modified.
      - Scenario 19: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling and no initial content, with all MOutOfN redundant copies and master copy corrupted, recovery fails
      - Scenario 20: ``RecoverFile(...)`` called on a file after corrupting the master file and two redundant copies with the same data  
      - Scenario 21: ``RecoverFile(...)`` called on a file after corrupting three redundant copies with the same data
      - Scenario 22: ``RecoverFile(...)`` called on a file with only CRC redundancyHandling that has had its crc file deleted
      - Scenario 23: ``RecoverFile(...)`` called on a file with only CRC redundancyHandling that has had the file's directory deleted
      - Scenario 24: ``RecoverFile(...)`` called on a file with only CRC redundancyHandling that has had the user_data directory deleted
      - Scenario 25: ``RecoverFile(...)`` called on a file with only CRC redundancyHandling after calling ``DeleteFile()`` on it
      - Scenario 26: ``RecoverFile(...)`` called on a file with MOutOfN and CRC redundancyHandling that has had its crc file deleted
      - Scenario 27: ``RecoverFile(...)`` called on a file with MOutOfN and CRC redundancyHandling that has had its crc file corrupted
      - Scenario 28: ``RecoverFile(...)`` called on a file with MOutOfN and CRC redundancyHandling that has had the file's directory deleted
      - Scenario 29: ``RecoverFile(...)`` called on a file with MOutOfN and CRC redundancyHandling that has had the user_data directory deleted
      - Scenario 30: ``RecoverFile(...)`` called on a file with MOutOfN and CRC redundancyHandling after calling ``DeleteFile()`` on it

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

                    Port type: Read-write

                    Storage.version = 1.0.0-0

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

                    Port type: Read-write

                    Storage.version = 1.0.0-0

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

                    Port type: Read-write

                    Storage.version = 1.0.0-0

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

                    Port type: Read-write

                    Storage.version = 1.0.0-0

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


      - Scenario 3: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with all MOutOfN redundant copies corrupted, recovers data.

        The intention of this test is to check that if there are not at least M redundant copies of the file with matching content,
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

        #. Corrupt all MOutOfN redundant copies on closed file

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/File_Red_MooN_CRC/<n>``
              with ``<n> in [1..3]``.

           **Expected Result**

              No MOutOfN redundant copies have content equal to ``"some text"``.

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


      - Scenario 4: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with all MOutOfN redundant copies overwritten, recovers data.

        The intention of this test is to check that if M out of N redundant copies match, master and CRC files match, but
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

        #. Overwrite all MOutOfN redundant copies on closed file

           **Description**

              Set contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/File_Red_MooN_CRC/<n>``
              with ``<n> == [1..3]`` to ``"alt text"``.

           **Expected Result**

              All MOutOfN redundant copies have content equal to ``"alt text"``.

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

              All MOutOfN redundant copies have content equal to ``"some text"``.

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


      - Scenario 5: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with master file and all but 1 MOutOfN redundant copies corrupted, recovers data.

        The intention of this test is to check that if MOutOfN is not satisfied (M redundant copies do not match), and CRC file
        does not match master but matches at least 1 MOutOfN redundant copy, then ``RecoverFile(...)`` will recover all
        files to state of redundant copy matching CRC.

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

        #. Corrupt master file and all but one MOutOfN redundant copies

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/File_Red_MooN_CRC/<n>``
              with ``<n> in [1..2]`` and ``<n> == master``.

           **Expected Result**

              No MOutOfN redundant copies (except one) or master file have content equal to ``"some text"``.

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


      - Scenario 6: ``RecoverFile(...)`` called on file with MOutOfN and CRC redundancyHandling, with master and CRC file corrupted, recovers data.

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


      - Scenario 7: ``RecoverFile(...)`` called on file with only MOutOfN redundancyHandling, with master and 1 MOutOfN redundant copy corrupted, recovers data.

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

        #. Corrupt master file and one MOutOfN redundant copy

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN/File_Red_MooN/<n>``
              with ``<n> == 1`` and ``<n> == master``.

           **Expected Result**

              Neither master file nor first MOutOfN redundant copy file have contents equal to ``"some text"``.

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

              Master file and first MOutOfN redundant copy have content equal to ``"some text"``.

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


      - Scenario 8: ``RecoverFile(...)`` called on file with only MOutOfN redundancyHandling, with master and 1 MOutOfN redundant copy overwritten, converts data.

        The intention of this test is to check that if half the files (master and mn1) have contents A, and half the
        files (mn2 and mn3) have contents B, that ``RecoverFile(...)`` will look at master and mn1 and recover all files
        to state of redundant copies with contents A, rather than either failing recovery (and then ``ReadText()`` would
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

        #. Overwrite master file and one MOutOfN redundant copy

           **Description**

              Set contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN/File_Red_MooN/<n>``
              with ``<n> == 1`` and ``<n> == master`` to ``"alt text"``.

           **Expected Result**

              Both master file and first MOutOfN redundant copy have contents equal to ``"alt text"``.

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

              Master file and all three MOutOfN redundant copies have content equal to ``"alt text"``.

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


      - Scenario 9: ``RecoverFile(...)`` called on file with only MOutOfN redundancyHandling and initial content, with all redundant copies corrupted, reverted to initial content.

        The intention of this test is to check that if all MOutOfN redundant copies are corrupted, then ``RecoverFile(...)``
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

        #. Corrupt all MOutOfN redundant copies

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN/File_Red_MooN/<n>``
              with ``<n> == [1..3]``.

           **Expected Result**

              No MOutOfN redundant copies have content equal to ``"some text"``.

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

              Master file and all MOutOfN redundant copies have content equal to ``"init content"``.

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


      - Scenario 10: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and initial content, with master file corrupted, reverted to initial content.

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


      - Scenario 11: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and initial content, with CRC file corrupted, reverted to initial content.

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


      - Scenario 12: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and no initial content, with master file corrupted, deleted.

        The intention of this test is to check that if master file does not match CRC because master file was corrupted,
        then ``RecoverFile(...)`` will recognise that the file is unrecoverable and will call ``ResetFile(...)``, which
        in this case will result in the file being deleted, because the file's updateStrategy is DELETE.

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

              Function returns successfully

        #. Check that recovered file no longer exists

           **Description**

              Call ``FileExists("File_Red_CRC_NoInit")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function succeeds and result is ``false``.


      - Scenario 13: ``RecoverFile(...)`` called on file with only CRC redundancyHandling and no initial content, with CRC file corrupted, deleted.

        The intention of this test is to check that if master file does not match CRC because CRC file was corrupted,
        then ``RecoverFile(...)`` will recognise that the file is unrecoverable and will call ``ResetFile(...)``, which
        in this case will result in the file being deleted, because the file's updateStrategy is DELETE.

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

              Function returns successfully

        #. Check that recovered file no longer exists

           **Description**

              Call ``FileExists("File_Red_CRC_NoInit")`` on opened file storage (FS_Red_CRC).

           **Expected Result**

              Function succeeds and result is ``false``.


      - Scenario 14: ``RecoverFile(...)`` called on file with initial content but no redundancyHandling, not modified.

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


      - Scenario 15: ``RecoverFile(...)`` called on file with no initial content or redundancyHandling, not modified.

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


      - Scenario 16: ``RecoverFile(...)`` called on new file with only CRC redundancyHandling, with CRC file corrupted, deleted.

        The intention of this test is to check that if a file that is not in the manifest but has redundancyHandling
        is made unrecoverable, then ``RecoverFile(...)`` will recognise that the file is unrecoverable and will call
        ``ResetFile(...)``, which in this case will result in the file being deleted, because the file's updateStrategy
        is DELETE.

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

              Function returns ``PerErrc::kExtRecoveryFailed``


      - Scenario 17: ``RecoverFile(...)`` called on non-corrupted file with MOutOfN and CRC redundancyHandling, not modified.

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


      - Scenario 18: ``RecoverFile(...)`` called on new non-corrupted file with MOutOfN and CRC redundancyHandling, not modified.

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


      - Scenario 19: ``RecoverFile(...)``  called on file with MOutOfN and CRC redundancyHandling and no initial content, with all MOutOfN redundant copies and master copy corrupted, recovery fails

        The intention of this test is to check that if a file with MOutOfN and CRC redundancyHandling has no way of
        recovering itself (all files corrupted, no init file), that ``RecoverFile(...)`` returns ``PerErrc::kExtRecoveryFailed``.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Open file as read-write (File_Red_Moon_CRC_NoInit)

           **Description**

              Call ``OpenFileReadWrite("File_Red_Moon_CRC_NoInit", OpenMode::kTruncate | OpenMode::kAtTheBeginning)`` on opened file storage (FS_Red_MooN_CRC).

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

        #. corrupt master file and all MOutOfN redundant copies (N=3)

           **Description**

              Corrupt contents of files at path ``/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/File_Red_Moon_CRC_NoInit/<n>``
              with ``<n> in [1..3]`` and ``<n> == master``.

           **Expected Result**

              No MOutOfN redundant copies or master file have content equal to ``"some text"``.

        #. Attempt to recover the file

           **Description**

              Call ``RecoverFile("File_Red_Moon_CRC_NoInit")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Function returns successfully.

        #. Check that recovered file no longer exists

           **Description**

              Call ``FileExists("File_Red_MooN_CRC_NoInit")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Function succeeds and result is ``false``.


   - Scenario 20: ``RecoverFile(...)`` called on a file after corrupting the master file and two redundant copies with the same data

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Write data to opened file

           **Description**

              Call ``WriteText("alt text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"alt text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Corrupt "File_Red_MooN_CRC" master and 2 redundant copies by writing into it with non-ara::per functionality using the same value

           **Description**

              Overwrite the contents of "File_Red_MooN_CRC" master file and redundant copies 1 & 2 using a non-ara::per function with the same string "Corrupted data".

           **Expected Result**

              "File_Red_MooN_CRC" master and redundant copies' content is different to the original content and is the same.

        #. Attempt to recover the file

           **Description**

              Call ``RecoverFile("File_Red_Moon_CRC_NoInit")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              The function succeeds.


        #. Check the content of the redundant files using non ara::per functionality

           **Description**

              Read from all redundant copies of the File Storage and check the contents.

           **Expected Result**

              The contents of all files is "alt text".

        #. Check the content of the master files using non ara::per functionality

           **Description**

              Read from the master file of the File Storage and check the contents.

           **Expected Result**

              The contents of master file is "alt text".

        #. Read the file

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              The call succeeds and contents compares equal to ``"alt text"``.

   - Scenario 21: ``RecoverFile(...)`` called on a file after corrupting three redundant copies with the same data

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Write data to opened file

           **Description**

              Call ``WriteText("alt text")`` on opened file accessor.
              Call ``SyncToFile()`` on opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``SetPosition(0ULL)`` on opened file accessor.
              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Both functions succeed, and result compares equal to ``"alt text"``.

        #. Close file opened above

           **Description**

              Destroy file accessor object.

           **Expected Result**

              File is closed.

        #. Corrupt "File_Red_MooN_CRC" 3 redundant copies by writing into it with non-ara::per functionality using the same value

           **Description**

              Overwrite the contents of "File_Red_MooN_CRC" redundant copies 1, 2 & 3 using a non-ara::per function with the same string "Corrupted data".

           **Expected Result**

              "File_Red_MooN_CRC" redundant copies' content is different to the original content and is the same.

        #. Attempt to recover the file

           **Description**

              Call ``RecoverFile("File_Red_Moon_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              The function succeeds.

        #. Check the content of the redundant files using non ara::per functionality

           **Description**

              Read from all redundant copies of the File Storage and check the contents.

           **Expected Result**

              The contents of all files is "alt text".

        #. Check the content of the master files using non ara::per functionality

           **Description**

              Read from the master file of the File Storage and check the contents.

           **Expected Result**

              The contents of master file is "alt text".

        #. Read the file

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              The call succeeds and contents compares equal to ``"alt text"``.

      - Scenario 22: ``RecoverFile(...)`` called on a file with only CRC redundancyHandling that has had its crc file deleted

        The intention of this test is to check that if a file has only CRC redundancyHandling, and its CRC file is
        deleted, then ``RecoverFile(...)`` will reset the file to initial content.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_CRC to install the storage

           **Description**

              Call ``ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_CRC"))``

           **Expected Result**

              The function returns successfully

        #. Write data to the opened file

           **Description**

              Call ``OpenFileReadWrite("File_Red_CRC", OpenMode::kTruncate)`` on the opened file storage (FS_Red_CRC)
              Call ``WriteText("some text")`` on the opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Delete the crc file from the storage using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtRecoverFile/var/FS_Red_CRC/user_data/File_Red_CRC/crc" file using a non-ara::per function

           **Expected Result**

              The file was removed from the filesystem.

        #. Attempt to recover the file

           **Description**

              Call ``RecoverFile("File_Red_CRC")`` on the opened file storage (FS_Red_CRC).

           **Expected Result**

              Function returns successfully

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


      - Scenario 23: ``RecoverFile(...)`` called on a file with only CRC redundancyHandling that has had the file's directory deleted

        The intention of this test is to check that if a file has only CRC redundancyHandling, and its file directory is
        deleted, then ``RecoverFile(...)`` will reset the file to initial content.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_CRC to install the storage

           **Description**

              Call ``ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_CRC"))``

           **Expected Result**

              The function returns successfully

        #. Delete the file's directory from the storage using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtRecoverFile/var/FS_Red_CRC/user_data/File_Red_CRC" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Attempt to recover the file

           **Description**

              Call ``RecoverFile("File_Red_CRC")`` on the opened file storage (FS_Red_CRC).

           **Expected Result**

              Function returns successfully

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


      - Scenario 24: ``RecoverFile(...)`` called on a file with only CRC redundancyHandling that has had the user_data directory deleted

        The intention of this test is to check that if a file has only CRC redundancyHandling, and the user_data is
        deleted, then ``RecoverFile(...)`` will reset the file to initial content.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_CRC to install the storage

           **Description**

              Call ``ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_CRC"))``

           **Expected Result**

              The function returns successfully

        #. Delete the user_data directory from the storage using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtRecoverFile/var/FS_Red_CRC/user_data" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Attempt to recover the file

           **Description**

              Call ``RecoverFile("File_Red_CRC")`` on the opened file storage (FS_Red_CRC).

           **Expected Result**

              Function returns successfully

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


      - Scenario 25: ``RecoverFile(...)`` called on a file with only CRC redundancyHandling after calling ``DeleteFile()`` on it

        The intention of this test is to check that if a file has only CRC redundancyHandling, deleting the file with
        ``DeleteFile()`` and then calling ``RecoverFile(...)`` will result in the function returning
        ``PerErrc::kFileNotFound`` instead of  reporting a failed recovery attempt.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_CRC to install the storage

           **Description**

              Call ``ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_CRC"))``

           **Expected Result**

              The function returns successfully

        #. Call ``DeleteFile()`` to delete the file from storage

           **Description**

              Call ``DeleteFile("File_Red_CRC")`` on the opened file storage (FS_Red_CRC).

           **Expected Result**

              The function returns successfully

        #. Attempt to recover the file

           **Description**

              Call ``RecoverFile("File_Red_CRC")`` on the opened file storage (FS_Red_CRC).

           **Expected Result**

              Error ``kFileNotFound`` is returned.


      - Scenario 26: ``RecoverFile(...)`` called on a file with MOutOfN and CRC redundancyHandling that has had its crc file deleted

        The intention of this test is to check that if a file has MOutOfN and CRC redundancyHandling, and its CRC file
        is deleted, then ``RecoverFile(...)`` is still able to recover the file from valid redundant copies.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_MooN_CRC to install the storage

           **Description**

              Call ``ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_MooN_CRC"))``

           **Expected Result**

              The function returns successfully

        #. Write data to the opened file

           **Description**

              Call ``OpenFileReadWrite("File_Red_MooN_CRC", OpenMode::kTruncate)`` on the opened file storage (FS_Red_MooN_CRC)
              Call ``WriteText("some text")`` on the opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Delete the crc file from the storage using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/user_data/File_Red_MooN_CRC/crc" file using a non-ara::per function

           **Expected Result**

              The file was removed from the filesystem.

        #. Attempt to recover the file

           **Description**

              Call ``RecoverFile("File_Red_MooN_CRC")`` on the opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Recovery succeeds and the file contents are equal to the text written to the file.

        #. Check the CRC file exists

           **Description**
            
              Check the CRC file exists with non-ara-per function

           **Expected Result**

              The CRC file exists.

        #. Check the CRC file contents

           **Description**
            
              Read the CRC file contents with non-ara-per function

           **Expected Result**

              The CRC file contents is the same as before corrupting it.

      - Scenario 27: ``RecoverFile(...)`` called on a file with MOutOfN and CRC redundancyHandling that has had its crc corrupted

        The intention of this test is to check that if a file has MOutOfN and CRC redundancyHandling, and its CRC file
        is corrupted, then ``RecoverFile(...)`` is still able to recover the file from valid redundant copies.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_MooN_CRC to install the storage

           **Description**

              Call ``ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_MooN_CRC"))``

           **Expected Result**

              The function returns successfully

        #. Write data to the opened file

           **Description**

              Call ``OpenFileReadWrite("File_Red_MooN_CRC", OpenMode::kTruncate)`` on the opened file storage (FS_Red_MooN_CRC)
              Call ``WriteText("some text")`` on the opened file accessor.

           **Expected Result**

              Both functions succeed.

        #. Corrupt the crc file from the storage using a non-ara::per function

           **Description**

              Corrupt the "/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/user_data/File_Red_MooN_CRC/crc" file using a non-ara::per function

           **Expected Result**

              The files contents is changed to a random value.

        #. Attempt to recover the file

           **Description**

              Call ``RecoverFile("File_Red_MooN_CRC")`` on the opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Recovery succeeds and the file contents are equal to the text written to the file.

        #. Check the CRC file exists

           **Description**
            
              Check the CRC file exists with non-ara-per function

           **Expected Result**

              The CRC file exists.

        #. Check the CRC file contents

           **Description**
            
              Read the CRC file contents with non-ara-per function

           **Expected Result**

              The CRC file contents is the same as before corrupting it.

      - Scenario 29: ``RecoverFile(...)`` called on a file with MOutOfN and CRC redundancyHandling that has had the file's directory deleted

        The intention of this test is to check that if a file has MOutOfN and CRC redundancyHandling, and its file
        directory is deleted, then ``RecoverFile(...)`` will reset the file to initial content.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_MooN_CRC to install the storage

           **Description**

              Call ``ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_MooN_CRC"))``

           **Expected Result**

              The function returns successfully

        #. Delete the file's directory from the storage using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/user_data/File_Red_MooN_CRC" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Attempt to recover the file

           **Description**

              Call ``RecoverFile("File_Red_MooN_CRC")`` on the opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Function returns successfully

        #. Open file as read-only (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadOnly("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"init content"``.


      - Scenario 29: ``RecoverFile(...)`` called on a file with MOutOfN and CRC redundancyHandling that has had the user_data directory deleted

        The intention of this test is to check that if a file has MOutOfN and CRC redundancyHandling, and the user_data
        is deleted, then ``RecoverFile(...)`` will reset the file to initial content.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_MooN_CRC to install the storage

           **Description**

              Call ``ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_MooN_CRC"))``

           **Expected Result**

              The function returns successfully

        #. Delete the user_data directory from the storage using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/user_data/" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Attempt to recover the file

           **Description**

              Call ``RecoverFile("File_Red_MooN_CRC")`` on the opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Function returns successfully

        #. Open file as read-only (File_Red_MooN_CRC)

           **Description**

              Call ``OpenFileReadOnly("File_Red_MooN_CRC")`` on opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Valid ``ReadAccessor`` handle is returned.

        #. Check opened file contents according to ara::per

           **Description**

              Call ``ReadText()`` on opened file accessor.

           **Expected Result**

              Function succeeds and result compares equal to ``"init content"``.


      - Scenario 30: ``RecoverFile(...)`` called on a file with MOutOfN and CRC redundancyHandling after calling ``DeleteFile()`` on it

        The intention of this test is to check that if a file has MOutOfN and CRC redundancyHandling, deleting the file
        with ``DeleteFile()`` and then calling ``RecoverFile(...)`` will result in the function returning
        ``PerErrc::kFileNotFound`` instead of reporting a failed recovery attempt.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully.

        #. Open FS_Red_MooN_CRC to install the storage

           **Description**

              Call ``ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_MooN_CRC"))``

           **Expected Result**

              The function returns successfully

        #. Call ``DeleteFile()`` to delete the file from storage

           **Description**

              Call ``DeleteFile("File_Red_MooN_CRC")`` on the opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              The function returns successfully

        #. Attempt to recover the file

           **Description**

              Call ``RecoverFile("File_Red_MooN_CRC")`` on the opened file storage (FS_Red_MooN_CRC).

           **Expected Result**

              Error ``kFileNotFound`` is returned.


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtRecoverFile`` and execute ``run.sh``.

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtRecoverFile' with filter 'BtRecoverFile.*' was successful
                 Execution of the binary 'BtRecoverFile' with filter 'BtRecoverFileIsolated.*S22_' was successful
                 Execution of the binary 'BtRecoverFile' with filter 'BtRecoverFileIsolated.*S23_' was successful
                 Execution of the binary 'BtRecoverFile' with filter 'BtRecoverFileIsolated.*S24_' was successful
                 Execution of the binary 'BtRecoverFile' with filter 'BtRecoverFileIsolated.*S25_' was successful
                 Execution of the binary 'BtRecoverFile' with filter 'BtRecoverFileIsolated.*S26_' was successful
                 Execution of the binary 'BtRecoverFile' with filter 'BtRecoverFileIsolated.*S27_' was successful
                 Execution of the binary 'BtRecoverFile' with filter 'BtRecoverFileIsolated.*S28_' was successful
                 Execution of the binary 'BtRecoverFile' with filter 'BtRecoverFileIsolated.*S29_' was successful
                 Execution of the binary 'BtRecoverFile' with filter 'BtRecoverFileIsolated.*S30_' was successful

            - File ``BtRecoverFile_S1_to_S21.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverFile_S22.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverFile_S23.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverFile_S24.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverFile_S25.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverFile_S26.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverFile_S27.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverFile_S28.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverFile_S29.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverFile_S30.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)

            - File ``BtRecoverFile_S1_to_S21_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 21 tests.``
            - File ``BtRecoverFile_S22_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverFile_S23_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverFile_S24_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverFile_S25_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverFile_S26_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverFile_S27_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverFile_S28_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverFile_S29_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtRecoverFile_S30_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
