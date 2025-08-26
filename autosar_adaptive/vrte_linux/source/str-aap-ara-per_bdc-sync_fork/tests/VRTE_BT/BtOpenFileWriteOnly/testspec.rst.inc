.. test_spec:: BtOpenFileWriteOnly
   :id: TS_BINARY_OPEN_FILE_WRITE_ONLY
   :status: accepted
   :tests: SWS_PER_00115, SWS_PER_00377, SB_LIB_RB_PER, TPS_MANI_01000, TPS_MANI_01019, TPS_MANI_01020, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_OPEN_FILE_WRITE_ONLY

   **Test Design**

      This test verifies that the ``OpenFileWriteOnly()`` function behaves as expected

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Call ``OpenFileWriteOnly(fileName)`` on non-existent file
      - Scenario 2: Call ``OpenFileWriteOnly(fileName)`` on a valid file
      - Scenario 3: Call ``OpenFileWriteOnly(fileName)`` on a file that is already open
      - Scenario 4: Call ``OpenFileWriteOnly(fileName)`` on a file with a redundancy failure
      - Scenario 5: Call ``OpenFileWriteOnly(fileName)`` on a file with integrity failure
      - Scenario 6: Call ``OpenFileWriteOnly(fileName)`` on a file in a read-only filestorage
      - Scenario 7: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheBeginning
      - Scenario 8: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheEnd
      - Scenario 9: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kTruncate
      - Scenario 10: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAppend
      - Scenario 11: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheEnd | OpenMode::kTruncate
      - Scenario 12: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd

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
                   File2     /opt/vrte/apps/BtOpenFileWriteOnly/per/initFiles/init1
                   File3     /opt/vrte/apps/BtOpenFileWriteOnly/per/initFiles/init1
                   File4     /opt/vrte/apps/BtOpenFileWriteOnly/per/initFiles/init4  0123456789
                   File5     /opt/vrte/apps/BtOpenFileWriteOnly/per/initFiles/init5  Some content
                   File6     /opt/vrte/apps/BtOpenFileWriteOnly/per/initFiles/init6  Some text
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

              Call ``fs1->OpenFileWriteOnly("File2")``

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


      - Scenario 6: Call ``OpenFileWriteOnly(fileName)`` on a file in a read-only filestorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileWriteOnly

           **Description**

              Call ``fs2->OpenFileWriteOnly("File7")``

           **Expected Result**

              Function returns error ``kIllegalWriteAccess``


      - Scenario 7: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheBeginning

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


      - Scenario 8: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheEnd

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


      - Scenario 9: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kTruncate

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


      - Scenario 10: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAppend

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


      - Scenario 11: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheEnd | OpenMode::kTruncate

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


      - Scenario 12: Call ``OpenFileWriteOnly(fileName, mode)`` with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd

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


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtOpenFileWriteOnly`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtOpenFileWriteOnly' with filter '*' was successful``
            - File ``BtOpenFileWriteOnly.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileWriteOnly_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 12 tests.``
