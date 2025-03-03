.. test_spec:: BtOpenFileWriteOnly
   :id: TS_BINARY_OPEN_FILE_WRITE_ONLY
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00115, SWS_PER_00377, SB_LIB_RB_PER, PER_TPS_MANI_01019,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01149, PER_TPS_MANI_01142,
           PER_TPS_MANI_01205, PER_TPS_MANI_01206, PER_TPS_MANI_01321, PER_TPS_MANI_01322, PER_TPS_MANI_01139, PER_TPS_MANI_01140
   :satisfied_by: TR_BINARY_OPEN_FILE_WRITE_ONLY_1_TO_15, TR_BINARY_OPEN_FILE_WRITE_ONLY_16, TR_BINARY_OPEN_FILE_WRITE_ONLY_17,
                  TR_BINARY_OPEN_FILE_WRITE_ONLY_18, TR_BINARY_OPEN_FILE_WRITE_ONLY_19, TR_BINARY_OPEN_FILE_WRITE_ONLY_20,
                  TR_BINARY_OPEN_FILE_WRITE_ONLY_21, TR_BINARY_OPEN_FILE_WRITE_ONLY_22, TR_BINARY_OPEN_FILE_WRITE_ONLY_23,
                  TR_BINARY_OPEN_FILE_WRITE_ONLY_24, TR_BINARY_OPEN_FILE_WRITE_ONLY_25, TR_BINARY_OPEN_FILE_WRITE_ONLY_26,
                  TR_BINARY_OPEN_FILE_WRITE_ONLY_27
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that the ``OpenFileWriteOnly()`` function behaves as expected

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Call ``OpenFileWriteOnly(fileName)`` on non-existent file
      - Scenario 2: Call ``OpenFileWriteOnly(fileName)`` on a valid file
      - Scenario 3: Call ``OpenFileWriteOnly(fileName)`` on a file that is already open
      - Scenario 4: Call ``OpenFileWriteOnly(fileName)`` on a file with a redundancy failure
      - Scenario 5: Call ``OpenFileWriteOnly(fileName)`` on a file with integrity failure
      - Scenario 6: Call ``OpenFileWriteOnly(fileName)`` on an existing file in a read-only filestorage
      - Scenario 7: Call ``OpenFileWriteOnly(fileName, mode)`` on an existing file in a read-only filestorage
      - Scenario 8: Call ``OpenFileWriteOnly(fileName)`` on a non-existing file in a read-only filestorage
      - Scenario 9: Call ``OpenFileWriteOnly(fileName, mode)`` on a non-existing file in a read-only filestorage
      - Scenario 10: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheBeginning
      - Scenario 11: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheEnd
      - Scenario 12: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kTruncate
      - Scenario 13: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAppend
      - Scenario 14: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheEnd | OpenMode::kTruncate
      - Scenario 15: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd
      - Scenario 16: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with initial content after calling DeleteFile
      - Scenario 17: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with initial content after deleting the file directory
      - Scenario 18: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with initial content after deleting the user_data directory
      - Scenario 19: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with initial content after deleting the storage directory
      - Scenario 20: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with no initial content after calling DeleteFile
      - Scenario 21: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with no initial content after deleting the file directory
      - Scenario 22: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with no initial content after deleting the user_data directory
      - Scenario 23: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with no initial content after deleting the storage directory
      - Scenario 24: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file that was not configured in the manifest with after calling DeleteFile
      - Scenario 25: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file that was not configured in the manifest with after deleting the file directory
      - Scenario 26: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file that was not configured in the manifest with after deleting the user_data directory
      - Scenario 27: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file that was not configured in the manifest with after deleting the storage directory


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

              - FS

                - Name: FileStorage1

                   Path: ``/opt/vrte/apps/BtOpenFileWriteOnly/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

                   Redundancy: CRC

                   ========  ======================================================  ================
                   Filename  Initial content file path                               Initial contents
                   ========  ======================================================  ================
                   File1     /opt/vrte/apps/BtOpenFileWriteOnly/per/initFiles/init1
                   File2     /opt/vrte/apps/BtOpenFileWriteOnly/per/initFiles/init1  0123456789
                   File3     /opt/vrte/apps/BtOpenFileWriteOnly/per/initFiles/init1
                   File4     /opt/vrte/apps/BtOpenFileWriteOnly/per/initFiles/init4  0123456789
                   File5     /opt/vrte/apps/BtOpenFileWriteOnly/per/initFiles/init5  Some content
                   File6     /opt/vrte/apps/BtOpenFileWriteOnly/per/initFiles/init6  Some text
                   File7
                   ========  ======================================================  ================

                - Name: FileStorage2

                   Path: ``/opt/vrte/apps/BtOpenFileWriteOnly/var/fs2``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   Redundancy: None

                   ========  ======================================================  ================
                   Filename  Initial content file path                               Initial content
                   ========  ======================================================  ================
                   File7     /opt/vrte/apps/BtOpenFileWriteOnly/per/initFiles/init7
                   ========  ======================================================  ================


           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtOpenFileWriteOnly/var``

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

              -  ``insFs1 = InstanceSpecifier::Create("FileStorage1")``
              -  ``insFs2 = InstanceSpecifier::Create("FileStorage2")``

           **Expected Result**

              Functions are successful

        #. Open FileStorages (Install manifest)

           **Description**

              Open the FileStorages with the following functions:

              ``fs1 = OpenFileStorage(insFs1)``
              ``fs2 = OpenFileStorage(insFs2)``

           **Expected Result**

              Functions are successful


      - Scenario 1: Call ``OpenFileWriteOnly(fileName)`` on non-existent file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("NonExistentFile")``

           **Expected Result**

              Function returns successfully

        #. Check that "NonExistentFile" exists in the FileStorage

           **Description**

              Use non-ara::per functionality to check that the file exists

           **Expected Result**

              File exists in the FileStorage


      - Scenario 2: Call ``OpenFileWriteOnly(fileName)`` on a valid file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File1")``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadWriteAccessor>``


      - Scenario 3: Call ``OpenFileWriteOnly(fileName)`` on a file that is already open

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File1")``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadWriteAccessor>``

        #. Call OpenFileWriteOnly again

           **Description**

              Call ``fs1->OpenFileWriteOnly("File1")``

           **Expected Result**

              Function returns error ``kResourceBusy``


      - Scenario 4: Call ``OpenFileWriteOnly(fileName)`` on a file with a redundancy failure

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt "File2" by writing into it with non-ara::per functionality

           **Description**

              Write over the contents of "File2" to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File2" content is different to the original content

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File2", ara::per::OpenMode::kAtTheBeginning)``

           **Expected Result**

              Function returns error ``kValidationFailed``


      - Scenario 5: Call ``OpenFileWriteOnly(fileName)`` on a file with integrity failure

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Delete the crc portion of "File3" by using non-ara::per functionality

           **Description**

              Delete "File3/crc" in FileStorage1 to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File3" crc file is deleted

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File3")``

           **Expected Result**

              Function returns error ``kIntegrityCorrupted``


      - Scenario 6: Call ``OpenFileWriteOnly(fileName)`` on an existing file in a read-only filestorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly with filename only

           **Description**

              Call ``fs2->OpenFileWriteOnly("File7")``

           **Expected Result**

              Function returns error ``kIllegalWriteAccess``


      - Scenario 7: Call ``OpenFileWriteOnly(fileName, mode)`` on an existing file in a read-only filestorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly with filename and open mode

           **Description**

              Call ``fs2->OpenFileWriteOnly("File7", OpenMode::kAtTheBeginning)``

           **Expected Result**

              Function returns error ``kIllegalWriteAccess``


      - Scenario 8: Call ``OpenFileWriteOnly(fileName)`` on a non-existing file in a read-only filestorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly with filename only

           **Description**

              Call ``fs2->OpenFileWriteOnly("FileX")``

           **Expected Result**

              Function returns error ``kIllegalWriteAccess``


      - Scenario 9: Call ``OpenFileWriteOnly(fileName, mode)`` on a non-existing file in a read-only filestorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly with filename and open mode

           **Description**

              Call ``fs2->OpenFileWriteOnly("FileX", OpenMode::kAtTheBeginning)``

           **Expected Result**

              Function returns error ``kIllegalWriteAccess``


      - Scenario 10: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheBeginning

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File4", OpenMode::kAtTheBeginning)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadWriteAccessor>``

        #. Check position

           **Description**

              Call ``ReadWriteAccessor.GetPosition()``

           **Expected Result**

              Function returns ``0``


      - Scenario 11: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheEnd

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File4", OpenMode::kAtTheEnd)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadWriteAccessor>``

        #. Check position

           **Description**

              Call ``ReadWriteAccessor.GetPosition()``

           **Expected Result**

              Function returns ``10``


      - Scenario 12: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kTruncate

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File5", OpenMode::kTruncate)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadWriteAccessor>``

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File5" and check that the file content has been removed

           **Description**

              Read the file with non-ara::per functionality

           **Expected Result**

              File content is empty


      - Scenario 13: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAppend

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File6", OpenMode::kAppend)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadWriteAccessor>``

        #. Call WriteText

           **Description**

              Call ``WriteText(" to append")``

           **Expected Result**

              Function is successful

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File6" and check that the file content is as expected

           **Description**

              Read the file with non-ara::per functionality

           **Expected Result**

              File content is ``Some text to append``


      - Scenario 14: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheEnd | OpenMode::kTruncate

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File4", OpenMode::kAtTheEnd | OpenMode::kTruncate)``

           **Expected Result**

              Function returns error ``kInvalidOpenMode``


      - Scenario 15: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File4", OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd)``

           **Expected Result**

              Function returns error ``kInvalidOpenMode``


      - Scenario 16: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with initial content after calling DeleteFile

        The intention of this test is to confirm that if a previously installed file is deleted in Persistency,
        ``OpenFileWriteOnly()`` succeeds because it will create a new file.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly to install the file

           **Description**

              Call ``fs1->OpenFileWriteOnly("File1")``

           **Expected Result**

              Function returns successfully

        #. Call DeleteFile

           **Description**

              Call ``fs1->DeleteFile("File1")``

           **Expected Result**

              Function returns successfully

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File1")``

           **Expected Result**

              Function returns successfully

      
      - Scenario 17: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with initial content after deleting the file directory

        The intention of this test is to confirm that if a previously installed file's file directory is deleted,
        ``OpenFileWriteOnly()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly to install the file

           **Description**

              Call ``fs1->OpenFileWriteOnly("File1")``

           **Expected Result**

              Function returns successfully

        #. Delete the file directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileWriteOnly/var/fs1/user_data/File1" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File1")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 18: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with initial content after deleting the user_data directory

        The intention of this test is to confirm that if a previously installed file's user_data directory is deleted,
        ``OpenFileWriteOnly()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly to install the file

           **Description**

              Call ``fs1->OpenFileWriteOnly("File1")``

           **Expected Result**

              Function returns successfully

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileWriteOnly/var/fs1/user_data" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File1")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 19: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with initial content after deleting the storage directory
      
        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly to install the file

           **Description**

              Call ``fs1->OpenFileWriteOnly("File1")``

           **Expected Result**

              Function returns successfully

        #. Delete the storage directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileWriteOnly/var/fs1" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File1")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 20: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with no initial content after calling DeleteFile

        The intention of this test is to confirm that if a previously installed file is deleted in Persistency,
        ``OpenFileWriteOnly()`` succeeds because it will create a new file.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly to install the file

           **Description**

              Call ``fs1->OpenFileWriteOnly("File7")``

           **Expected Result**

              Function returns successfully

        #. Call DeleteFile

           **Description**

              Call ``fs1->DeleteFile("File7")``

           **Expected Result**

              Function returns successfully

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File7")``

           **Expected Result**

              Function returns successfully

      
      - Scenario 21: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with no initial content after deleting the file directory

        The intention of this test is to confirm that if a previously installed file's file directory is deleted,
        ``OpenFileWriteOnly()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly to install the file

           **Description**

              Call ``fs1->OpenFileWriteOnly("File7")``

           **Expected Result**

              Function returns successfully

        #. Delete the file directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileWriteOnly/var/fs1/user_data/File7" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File7")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``

      
      - Scenario 22: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with no initial content after deleting the user_data directory

        The intention of this test is to confirm that if a previously installed file's user_data directory is deleted,
        ``OpenFileWriteOnly()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly to install the file

           **Description**

              Call ``fs1->OpenFileWriteOnly("File7")``

           **Expected Result**

              Function returns successfully

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileWriteOnly/var/fs1/user_data" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File7")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 23: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file with no initial content after deleting the storage directory

        The intention of this test is to confirm that if a previously installed file's storage directory is deleted,
        ``OpenFileWriteOnly()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly to install the file

           **Description**

              Call ``fs1->OpenFileWriteOnly("File7")``

           **Expected Result**

              Function returns successfully

        #. Delete the storage directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileWriteOnly/var/fs1" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("File7")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 24: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file that was not configured in the manifest with after calling DeleteFile

        The intention of this test is to confirm that if a previously installed file is deleted in Persistency,
        ``OpenFileWriteOnly()`` succeeds because it will create a new file.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly to install the file

           **Description**

              Call ``fs1->OpenFileWriteOnly("NonConfiguredFile")``

           **Expected Result**

              Function returns successfully

        #. Call DeleteFile

           **Description**

              Call ``fs1->DeleteFile("NonConfiguredFile")``

           **Expected Result**

              Function returns successfully

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("NonConfiguredFile")``

           **Expected Result**

              Function returns successfully


      - Scenario 25: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file that was not configured in the manifest with after deleting the file directory
      
        The intention of this test is to confirm that if a previously installed file's file directory is deleted,
        ``OpenFileWriteOnly()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly to install the file

           **Description**

              Call ``fs1->OpenFileWriteOnly("NonConfiguredFile")``

           **Expected Result**

              Function returns successfully

        #. Delete the file directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileWriteOnly/var/fs1/user_data/NonConfiguredFile" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("NonConfiguredFile")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 26: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file that was not configured in the manifest with after deleting the user_data directory

        The intention of this test is to confirm that if a previously installed file's user_data directory is deleted,
        ``OpenFileWriteOnly()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly to install the file

           **Description**

              Call ``fs1->OpenFileWriteOnly("NonConfiguredFile")``

           **Expected Result**

              Function returns successfully

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileWriteOnly/var/fs1/user_data" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("NonConfiguredFile")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 27: Call ``OpenFileWriteOnly(fileName)`` on a pre-installed file that was not configured in the manifest with after deleting the storage directory

        The intention of this test is to confirm that if a previously installed file's storage directory is deleted,
        ``OpenFileWriteOnly()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly to install the file

           **Description**

              Call ``fs1->OpenFileWriteOnly("NonConfiguredFile")``

           **Expected Result**

              Function returns successfully

        #. Delete the storage directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileWriteOnly/var/fs1" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs1->OpenFileWriteOnly("NonConfiguredFile")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtOpenFileWriteOnly`` and execute ``run.sh``

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtOpenFileWriteOnly' with filter 'BtOpenFileWriteOnly.*' was successful
                 Execution of the binary 'BtOpenFileWriteOnly' with filter 'BtOpenFileWriteOnlyIsolated.*S16_' was successful
                 Execution of the binary 'BtOpenFileWriteOnly' with filter 'BtOpenFileWriteOnlyIsolated.*S17_' was successful
                 Execution of the binary 'BtOpenFileWriteOnly' with filter 'BtOpenFileWriteOnlyIsolated.*S18_' was successful
                 Execution of the binary 'BtOpenFileWriteOnly' with filter 'BtOpenFileWriteOnlyIsolated.*S19_' was successful
                 Execution of the binary 'BtOpenFileWriteOnly' with filter 'BtOpenFileWriteOnlyIsolated.*S20_' was successful
                 Execution of the binary 'BtOpenFileWriteOnly' with filter 'BtOpenFileWriteOnlyIsolated.*S21_' was successful
                 Execution of the binary 'BtOpenFileWriteOnly' with filter 'BtOpenFileWriteOnlyIsolated.*S22_' was successful
                 Execution of the binary 'BtOpenFileWriteOnly' with filter 'BtOpenFileWriteOnlyIsolated.*S23_' was successful
                 Execution of the binary 'BtOpenFileWriteOnly' with filter 'BtOpenFileWriteOnlyIsolated.*S24_' was successful
                 Execution of the binary 'BtOpenFileWriteOnly' with filter 'BtOpenFileWriteOnlyIsolated.*S25_' was successful
                 Execution of the binary 'BtOpenFileWriteOnly' with filter 'BtOpenFileWriteOnlyIsolated.*S26_' was successful
                 Execution of the binary 'BtOpenFileWriteOnly' with filter 'BtOpenFileWriteOnlyIsolated.*S27_' was successful

            - File ``BtOpenFileWriteOnly_S1_to_S15.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileWriteOnly_S16.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileWriteOnly_S17.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileWriteOnly_S18.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileWriteOnly_S19.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileWriteOnly_S20.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileWriteOnly_S21.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileWriteOnly_S22.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileWriteOnly_S23.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileWriteOnly_S24.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileWriteOnly_S25.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileWriteOnly_S26.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileWriteOnly_S27.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)


            - File ``BtOpenFileWriteOnly_S1_to_S15_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 15 tests.``
            - File ``BtOpenFileWriteOnly_S16_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileWriteOnly_S17_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileWriteOnly_S18_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileWriteOnly_S19_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileWriteOnly_S20_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileWriteOnly_S21_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileWriteOnly_S22_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileWriteOnly_S23_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileWriteOnly_S24_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileWriteOnly_S25_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileWriteOnly_S26_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileWriteOnly_S27_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
