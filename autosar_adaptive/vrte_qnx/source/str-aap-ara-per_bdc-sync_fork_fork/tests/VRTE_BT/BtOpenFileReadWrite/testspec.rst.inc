.. test_spec:: BtOpenFileReadWrite
   :id: TS_BINARY_OPEN_FILE_READ_WRITE
   :status: accepted
   :tests: BP_ARA_PER, SB_LIB_RB_PER,
           SWS_PER_00113, SWS_PER_00375, SWS_PER_00472, SWS_PER_00513,
           SWS_AUTOSAR_PERSISTENCY_EXT_00001,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067,
           PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01142, PER_TPS_MANI_01149, PER_TPS_MANI_01150,
           PER_TPS_MANI_01205, PER_TPS_MANI_01206,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_OPEN_FILE_READ_WRITE_1_TO_20, TR_BINARY_OPEN_FILE_READ_WRITE_21, TR_BINARY_OPEN_FILE_READ_WRITE_22,
                  TR_BINARY_OPEN_FILE_READ_WRITE_23, TR_BINARY_OPEN_FILE_READ_WRITE_24, TR_BINARY_OPEN_FILE_READ_WRITE_25,
                  TR_BINARY_OPEN_FILE_READ_WRITE_26, TR_BINARY_OPEN_FILE_READ_WRITE_27, TR_BINARY_OPEN_FILE_READ_WRITE_28,
                  TR_BINARY_OPEN_FILE_READ_WRITE_29, TR_BINARY_OPEN_FILE_READ_WRITE_30, TR_BINARY_OPEN_FILE_READ_WRITE_31,
                  TR_BINARY_OPEN_FILE_READ_WRITE_32
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that the ``OpenFileReadWrite()`` function behaves as expected

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Call ``OpenFileReadWrite(fileName)`` on non-existent file
      - Scenario 2: Call ``OpenFileReadWrite(fileName)`` on a valid file
      - Scenario 3: Call ``OpenFileReadWrite(fileName)`` on a file that is already open
      - Scenario 4: Call ``OpenFileReadWrite(fileName)`` on a file with a redundancy failure
      - Scenario 5: Call ``OpenFileReadWrite(fileName)`` on a file with integrity failure
      - Scenario 6: Call ``OpenFileReadWrite(fileName)`` on an existing file in a read-only filestorage
      - Scenario 7: Call ``OpenFileReadWrite(fileName, mode)`` on an existing file in a read-only filestorage
      - Scenario 8: Call ``OpenFileReadWrite(fileName)`` on a non-existing file in a read-only filestorage
      - Scenario 9: Call ``OpenFileReadWrite(fileName, mode)`` on a non-existing file in a read-only filestorage
      - Scenario 10: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheBeginning
      - Scenario 11: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheEnd
      - Scenario 12: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kTruncate
      - Scenario 13: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAppend
      - Scenario 14: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheEnd | OpenMode::kTruncate
      - Scenario 15: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd
      - Scenario 16: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning + ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheEnd
      - Scenario 17: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kTruncate, then with OpenMode::kAppend + ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning
      - Scenario 18: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheEnd + ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning
      - Scenario 19: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheEnd + ``WriteText()``
      - Scenario 20: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheEnd + ``WriteBinary()``
      - Scenario 21: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with initial content after calling DeleteFile
      - Scenario 22: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with initial content after deleting the file directory
      - Scenario 23: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with initial content after deleting the user_data directory
      - Scenario 24: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with initial content after deleting the storage directory
      - Scenario 25: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with no initial content after calling DeleteFile
      - Scenario 26: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with no initial content after deleting the file directory
      - Scenario 27: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with no initial content after deleting the user_data directory
      - Scenario 28: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with no initial content after deleting the storage directory
      - Scenario 29: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file that was not configured in the manifest with after calling DeleteFile
      - Scenario 30: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file that was not configured in the manifest with after deleting the file directory
      - Scenario 31: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file that was not configured in the manifest with after deleting the user_data directory
      - Scenario 32: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file that was not configured in the manifest with after deleting the storage directory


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

                   Path: ``/opt/vrte/apps/BtOpenFileReadWrite/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

                   Redundancy: CRC

                   ========  ======================================================  ================
                   Filename  Initial content file path                               Initial contents
                   ========  ======================================================  ================
                   File1     /opt/vrte/apps/BtOpenFileReadWrite/per/initFiles/init1
                   File2     /opt/vrte/apps/BtOpenFileReadWrite/per/initFiles/init1  0123456789
                   File3     /opt/vrte/apps/BtOpenFileReadWrite/per/initFiles/init1
                   File4     /opt/vrte/apps/BtOpenFileReadWrite/per/initFiles/init4  0123456789
                   File5     /opt/vrte/apps/BtOpenFileReadWrite/per/initFiles/init5  Some content
                   File6     /opt/vrte/apps/BtOpenFileReadWrite/per/initFiles/init6  Some text
                   File7
                   ========  ======================================================  ================

                - Name: FileStorage2

                   Path: ``/opt/vrte/apps/BtOpenFileReadWrite/var/fs2``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   Redundancy: None

                   ========  ======================================================  ================
                   Filename  Initial content file path                               Initial content
                   ========  ======================================================  ================
                   File7     /opt/vrte/apps/BtOpenFileReadWrite/per/initFiles/init7
                   ========  ======================================================  ================

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.

                   Note that the content of the files does not particularly matter as none of the test scenarios read the contents of any of the files.

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtOpenFileReadWrite/var``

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

              -  ``insFs1 = InstanceSpecifier::Create("FileStorage1")``

           **Expected Result**

              Function is successful

        #. Open FileStorage (Install manifest)

           **Description**

              Open the FileStorage with the following function:

              ``fs1 = OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


      - Scenario 1: Call ``OpenFileReadWrite(fileName)`` on non-existent file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("NonExistentFile")``

           **Expected Result**

              Function returns successfully

        #. Check that "NonExistentFile" exists in the FileStorage

           **Description**

              Use non-ara::per functionality to check that the file exists

           **Expected Result**

              File exists in the FileStorage


      - Scenario 2: Call ``OpenFileReadWrite(fileName)`` on a valid file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File1")``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadWriteAccessor>``


      - Scenario 3: Call ``OpenFileReadWrite(fileName)`` on a file that is already open

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File1")``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadWriteAccessor>``

        #. Call OpenFileReadWrite again

           **Description**

              Call ``fs1->OpenFileReadWrite("File1")``

           **Expected Result**

              Function returns error ``kResourceBusy``


      - Scenario 4: Call ``OpenFileReadWrite(fileName)`` on a file with a redundancy failure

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

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File2")``

           **Expected Result**

              Function returns error ``kValidationFailed``


      - Scenario 5: Call ``OpenFileReadWrite(fileName)`` on a file with integrity failure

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

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File3")``

           **Expected Result**

              Function returns error ``kIntegrityCorrupted``


      - Scenario 6: Call ``OpenFileReadWrite(fileName)`` on an existing file in a read-only filestorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite with filename only

           **Description**

              Call ``fs2->OpenFileReadWrite("File7")``

           **Expected Result**

              Function returns error ``kIllegalWriteAccess``


      - Scenario 7: Call ``OpenFileReadWrite(fileName, mode)`` on an existing file in a read-only filestorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite with filename and open mode

           **Description**

              Call ``fs2->OpenFileReadWrite("File7", OpenMode::kAtTheBeginning)``

           **Expected Result**

              Function returns error ``kIllegalWriteAccess``


      - Scenario 8: Call ``OpenFileReadWrite(fileName)`` on a non-existing file in a read-only filestorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite with filename only

           **Description**

              Call ``fs2->OpenFileReadWrite("FileX")``

           **Expected Result**

              Function returns error ``kIllegalWriteAccess``


      - Scenario 9: Call ``OpenFileReadWrite(fileName, mode)`` on a non-existing file in a read-only filestorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite with filename and open mode

           **Description**

              Call ``fs2->OpenFileReadWrite("FileX", OpenMode::kAtTheBeginning)``

           **Expected Result**

              Function returns error ``kIllegalWriteAccess``


      - Scenario 10: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheBeginning

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File4", OpenMode::kAtTheBeginning)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadWriteAccessor>``

        #. Check position

           **Description**

              Call ``ReadWriteAccessor.GetPosition()``

           **Expected Result**

              Function returns ``0``


      - Scenario 11: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheEnd

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File4", OpenMode::kAtTheEnd)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadWriteAccessor>``

        #. Check position

           **Description**

              Call ``ReadWriteAccessor.GetPosition()``

           **Expected Result**

              Function returns ``10``


      - Scenario 12: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kTruncate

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

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File5", OpenMode::kTruncate)``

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


      - Scenario 13: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAppend

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File6", OpenMode::kAppend)``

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


      - Scenario 14: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheEnd | OpenMode::kTruncate

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File4", OpenMode::kAtTheEnd | OpenMode::kTruncate)``

           **Expected Result**

              Function returns error ``kInvalidOpenMode``


      - Scenario 15: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File4", OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd)``

           **Expected Result**

              Function returns error ``kInvalidOpenMode``


      - Scenario 16: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning + ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheEnd

      The intention of this test is to verify that calling ``OpenFileReadOnly()`` with OpenMode::kAtTheBeginning then calling
      ``OpenFileReadWrite()`` with OpenMode::kAtTheEnd the cursor positioning is correct and the file is opened without errors.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File6", OpenMode::kAtTheBeginning)``

           **Expected Result**

              Function returns successfully

         #. Check position

            **Description**

               Call ``GetPosition()``

            **Expected Result**

               Function returns the value 0

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File6", OpenMode::kAtTheEnd)``

           **Expected Result**

              Function returns successfully

         #. Check position

            **Description**

               Call ``GetPosition()``

            **Expected Result**

               Function returns the value 19

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage


      - Scenario 17: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kTruncate, then with OpenMode::kAppend + ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning

      The intention of this test is to verify that calling ``OpenFileReadWrite()`` with OpenMode::kTruncate, then calling ``OpenFileReadWrite()``
      with OpenMode::kAppend, then calling ``OpenFileReadOnly()`` with OpenMode::kAtTheBeginning the cursor positioning is correct and the file is opened without errors.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File6", OpenMode::kTruncate)``

           **Expected Result**

              Function returns successfully

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File6" and check that the file content has been removed

           **Description**

              Read the file with non-ara::per functionality

           **Expected Result**

              File content is empty

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File6", OpenMode::kAppend)``

           **Expected Result**

              Function returns successfully

        #. Call WriteText

           **Description**

              Call ``WriteText("String1")``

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

              File content is ``String1``

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File6", OpenMode::kAtTheBeginning)``

           **Expected Result**

              Function returns successfully

         #. Check position

            **Description**

               Call ``GetPosition()``

            **Expected Result**

               Function returns the value 0

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage


      - Scenario 18: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheEnd + ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning

      The intention of this test is to verify that calling ``OpenFileReadWrite()`` with OpenMode::kAtTheEnd, then calling ``OpenFileReadOnly()``
      with OpenMode::kAtTheBeginning the cursor positioning is correct and the file is opened without errors.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadWrite("File6", OpenMode::kAtTheEnd)``

           **Expected Result**

              Function returns successfully

         #. Check position

            **Description**

               Call ``GetPosition()``

            **Expected Result**

               Function returns the value 7

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File6", OpenMode::kAtTheBeginning)``

           **Expected Result**

              Function returns successfully

         #. Check position

            **Description**

               Call ``GetPosition()``

            **Expected Result**

               Function returns the value 0

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage


      - Scenario 19: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheEnd + ``WriteText()``

      The intention of this test is to verify that calling ``OpenFileReadWrite()`` with OpenMode::kAtTheEnd, then calling
      ``WriteText()`` works without errors and writes the content to the end of the file properly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File6", OpenMode::kAtTheEnd)``

           **Expected Result**

              Function returns successfully

         #. Check position

            **Description**

               Call ``GetPosition()``

            **Expected Result**

               Function returns the value 7

        #. Call WriteText

           **Description**

              Call ``WriteText(" String2")``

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

              File content is ``String1 String2``


      - Scenario 20: Call ``OpenFileReadWrite(fileName, mode)`` with OpenMode::kAtTheEnd + ``WriteBinary()``

      The intention of this test is to verify that calling ``OpenFileReadWrite()`` with OpenMode::kAtTheEnd, then calling
      ``WriteBinary()`` works without errors and writes the content to the end of the file properly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File6", OpenMode::kAtTheEnd)``

           **Expected Result**

              Function returns successfully

         #. Check position

            **Description**

               Call ``GetPosition()``

            **Expected Result**

               Function returns the value 15

        #. Call WriteBinary

           **Description**

              Call ``WriteBinary(" String3")``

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

              File content is ``String1 String2 String3``


      - Scenario 21: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with initial content after calling DeleteFile

        The intention of this test is to confirm that if a previously installed file is deleted in Persistency,
        ``OpenFileReadWrite()`` succeeds because it will create a new file.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite to install the file

           **Description**

              Call ``fs1->OpenFileReadWrite("File1")``

           **Expected Result**

              Function returns successfully

        #. Call DeleteFile

           **Description**

              Call ``fs1->DeleteFile("File1")``

           **Expected Result**

              Function returns successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File1")``

           **Expected Result**

              Function returns successfully

      
      - Scenario 22: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with initial content after deleting the file directory

        The intention of this test is to confirm that if a previously installed file's file directory is deleted,
        ``OpenFileReadWrite()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite to install the file

           **Description**

              Call ``fs1->OpenFileReadWrite("File1")``

           **Expected Result**

              Function returns successfully

        #. Delete the file directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileReadWrite/var/fs1/user_data/File1" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File1")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 23: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with initial content after deleting the user_data directory

        The intention of this test is to confirm that if a previously installed file's user_data directory is deleted,
        ``OpenFileReadWrite()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite to install the file

           **Description**

              Call ``fs1->OpenFileReadWrite("File1")``

           **Expected Result**

              Function returns successfully

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileReadWrite/var/fs1/user_data" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File1")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 24: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with initial content after deleting the storage directory
      
        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite to install the file

           **Description**

              Call ``fs1->OpenFileReadWrite("File1")``

           **Expected Result**

              Function returns successfully

        #. Delete the storage directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileReadWrite/var/fs1" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File1")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 25: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with no initial content after calling DeleteFile

        The intention of this test is to confirm that if a previously installed file is deleted in Persistency,
        ``OpenFileReadWrite()`` succeeds because it will create a new file.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite to install the file

           **Description**

              Call ``fs1->OpenFileReadWrite("File7")``

           **Expected Result**

              Function returns successfully

        #. Call DeleteFile

           **Description**

              Call ``fs1->DeleteFile("File7")``

           **Expected Result**

              Function returns successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File7")``

           **Expected Result**

              Function returns successfully

      
      - Scenario 26: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with no initial content after deleting the file directory

        The intention of this test is to confirm that if a previously installed file's file directory is deleted,
        ``OpenFileReadWrite()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite to install the file

           **Description**

              Call ``fs1->OpenFileReadWrite("File7")``

           **Expected Result**

              Function returns successfully

        #. Delete the file directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileReadWrite/var/fs1/user_data/File7" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File7")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``

      
      - Scenario 27: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with no initial content after deleting the user_data directory

        The intention of this test is to confirm that if a previously installed file's user_data directory is deleted,
        ``OpenFileReadWrite()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite to install the file

           **Description**

              Call ``fs1->OpenFileReadWrite("File7")``

           **Expected Result**

              Function returns successfully

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileReadWrite/var/fs1/user_data" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File7")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 28: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file with no initial content after deleting the storage directory

        The intention of this test is to confirm that if a previously installed file's storage directory is deleted,
        ``OpenFileReadWrite()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite to install the file

           **Description**

              Call ``fs1->OpenFileReadWrite("File7")``

           **Expected Result**

              Function returns successfully

        #. Delete the storage directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileReadWrite/var/fs1" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("File7")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 29: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file that was not configured in the manifest with after calling DeleteFile

        The intention of this test is to confirm that if a previously installed file is deleted in Persistency,
        ``OpenFileReadWrite()`` succeeds because it will create a new file.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite to install the file

           **Description**

              Call ``fs1->OpenFileReadWrite("NonConfiguredFile")``

           **Expected Result**

              Function returns successfully

        #. Call DeleteFile

           **Description**

              Call ``fs1->DeleteFile("NonConfiguredFile")``

           **Expected Result**

              Function returns successfully

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("NonConfiguredFile")``

           **Expected Result**

              Function returns successfully


      - Scenario 30: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file that was not configured in the manifest with after deleting the file directory
      
        The intention of this test is to confirm that if a previously installed file's file directory is deleted,
        ``OpenFileReadWrite()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite to install the file

           **Description**

              Call ``fs1->OpenFileReadWrite("NonConfiguredFile")``

           **Expected Result**

              Function returns successfully

        #. Delete the file directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileReadWrite/var/fs1/user_data/NonConfiguredFile" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("NonConfiguredFile")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 31: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file that was not configured in the manifest with after deleting the user_data directory

        The intention of this test is to confirm that if a previously installed file's user_data directory is deleted,
        ``OpenFileReadWrite()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite to install the file

           **Description**

              Call ``fs1->OpenFileReadWrite("NonConfiguredFile")``

           **Expected Result**

              Function returns successfully

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileReadWrite/var/fs1/user_data" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("NonConfiguredFile")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 32: Call ``OpenFileReadWrite(fileName)`` on a pre-installed file that was not configured in the manifest with after deleting the storage directory

        The intention of this test is to confirm that if a previously installed file's storage directory is deleted,
        ``OpenFileReadWrite()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed file has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadWrite to install the file

           **Description**

              Call ``fs1->OpenFileReadWrite("NonConfiguredFile")``

           **Expected Result**

              Function returns successfully

        #. Delete the storage directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileReadWrite/var/fs1" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileReadWrite

           **Description**

              Call ``fs1->OpenFileReadWrite("NonConfiguredFile")``

           **Expected Result**

              Function returns ``PerErrc::kIntegrityCorrupted``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtOpenFileReadWrite`` and execute ``run.sh``

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtOpenFileReadWrite' with filter 'BtOpenFileReadWrite.*' was successful
                 Execution of the binary 'BtOpenFileReadWrite' with filter 'BtOpenFileReadWriteIsolated.*S21_' was successful
                 Execution of the binary 'BtOpenFileReadWrite' with filter 'BtOpenFileReadWriteIsolated.*S22_' was successful
                 Execution of the binary 'BtOpenFileReadWrite' with filter 'BtOpenFileReadWriteIsolated.*S23_' was successful
                 Execution of the binary 'BtOpenFileReadWrite' with filter 'BtOpenFileReadWriteIsolated.*S24_' was successful
                 Execution of the binary 'BtOpenFileReadWrite' with filter 'BtOpenFileReadWriteIsolated.*S25_' was successful
                 Execution of the binary 'BtOpenFileReadWrite' with filter 'BtOpenFileReadWriteIsolated.*S26_' was successful
                 Execution of the binary 'BtOpenFileReadWrite' with filter 'BtOpenFileReadWriteIsolated.*S27_' was successful
                 Execution of the binary 'BtOpenFileReadWrite' with filter 'BtOpenFileReadWriteIsolated.*S28_' was successful
                 Execution of the binary 'BtOpenFileReadWrite' with filter 'BtOpenFileReadWriteIsolated.*S29_' was successful
                 Execution of the binary 'BtOpenFileReadWrite' with filter 'BtOpenFileReadWriteIsolated.*S30_' was successful
                 Execution of the binary 'BtOpenFileReadWrite' with filter 'BtOpenFileReadWriteIsolated.*S31_' was successful
                 Execution of the binary 'BtOpenFileReadWrite' with filter 'BtOpenFileReadWriteIsolated.*S32_' was successful

            - File ``BtOpenFileReadWrite_S1_to_S20.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadWrite_S21.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadWrite_S22.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadWrite_S23.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadWrite_S24.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadWrite_S25.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadWrite_S26.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadWrite_S27.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadWrite_S28.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadWrite_S29.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadWrite_S30.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadWrite_S31.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadWrite_S32.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)


            - File ``BtOpenFileReadWrite_S1_to_S20_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 20 tests.``
            - File ``BtOpenFileReadWrite_S21_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadWrite_S22_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadWrite_S23_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadWrite_S24_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadWrite_S25_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadWrite_S26_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadWrite_S27_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadWrite_S28_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadWrite_S29_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadWrite_S30_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadWrite_S31_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadWrite_S32_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
