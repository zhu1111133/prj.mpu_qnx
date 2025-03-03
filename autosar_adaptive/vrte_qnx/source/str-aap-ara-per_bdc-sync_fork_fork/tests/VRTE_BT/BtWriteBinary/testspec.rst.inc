.. test_spec:: BtWriteBinary
   :id: TS_BINARY_WRITE_BINARY
   :status: accepted
   :tests: BP_ARA_PER, SB_LIB_RB_PER,
           SWS_PER_00122, SWS_PER_00423, SWS_PER_00531, SWS_PER_00321, SWS_PER_00457, SWS_PER_00533, SWS_PER_00472,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067,
           PER_TPS_MANI_01139, PER_TPS_MANI_01140,PER_TPS_MANI_01142, PER_TPS_MANI_01149, PER_TPS_MANI_01150,
           PER_TPS_MANI_01205,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_WRITE_BINARY
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that the ``WriteBinary()`` function behaves as expected.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``WriteBinary()`` called on an empty file
      - Scenario 2: ``WriteBinary()`` called on file with pre-existing content
      - Scenario 3: ``WriteBinary()`` called when there is no more storage space
      - Scenario 4: ``WriteBinary()`` called, then ``SyncToFile()`` is called to flush the file content
      - Scenario 5: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend``
      - Scenario 6: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend`` after moving position to the end
      - Scenario 7: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend`` after reading and moving position to the end
      - Scenario 8: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend`` after reading and moving position to the beginning
      - Scenario 9: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend`` with content exceeding the internal buffer size
      - Scenario 10: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend`` with content exceeding the internal buffer size twice
      - Scenario 11: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend`` twice, with position moved to the beginning in between
      - Scenario 12a: ``WriteBinary()`` is used to write a series of data buffers (within block size limits) containing all valid values of a Byte.
      - Scenario 12b: ``WriteBinary()`` is used to write a series of data buffers (larger than a block size) containing all valid values of a Byte.

      The content of the files to write to shall not be read using ara::per functionality. This is done in order to test
      the functions under test in isolation from other functionality.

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

                   Path: ``/opt/vrte/apps/BtWriteBinary/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

                   ========  ================================================  ===============
                   Filename  Initial content file path                         Initial content
                   ========  ================================================  ===============
                   File1     /opt/vrte/apps/BtWriteBinary/per/initFiles/init1
                   File2     /opt/vrte/apps/BtWriteBinary/per/initFiles/init2  0123456789
                   File3     /opt/vrte/apps/BtWriteBinary/per/initFiles/init1
                   File4     /opt/vrte/apps/BtWriteBinary/per/initFiles/init2  0123456789
                   File5     /opt/vrte/apps/BtWriteBinary/per/initFiles/init2  0123456789
                   File6     /opt/vrte/apps/BtWriteBinary/per/initFiles/init2  0123456789
                   File7     /opt/vrte/apps/BtWriteBinary/per/initFiles/init2  0123456789
                   File8     /opt/vrte/apps/BtWriteBinary/per/initFiles/init2  0123456789
                   File9     /opt/vrte/apps/BtWriteBinary/per/initFiles/init2  0123456789
                   File10    /opt/vrte/apps/BtWriteBinary/per/initFiles/init1
                   File11    /opt/vrte/apps/BtWriteBinary/per/initFiles/init1
                   ========  ================================================  ===============

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtWriteBinary/var``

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


      - Scenario 1: ``WriteBinary()`` called on an empty file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File1" for read and write

           **Description**

              Call ``fs1->OpenFileReadWrite(File1)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteBinary

           **Description**

              Call ``WriteBinary(<random binary data>)``

           **Expected Result**

              Function is successful

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File1" and check the value is the same as what was written

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to the one written with ``WriteBinary()``


      - Scenario 2: ``WriteBinary()`` called on file with pre-existing content

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File2" for read and write

           **Description**

              Call ``fs1->OpenFileReadWrite(File2)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteBinary

           **Description**

              Call ``WriteBinary(<random binary data>)``

           **Expected Result**

              Function is successful

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File2" and check the value is the same as what was written

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to the one written with ``WriteBinary()``


      - Scenario 3: ``WriteBinary()`` called when there is no more storage space

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File3" for read and write

           **Description**

              Call ``fs1->OpenFileReadWrite(File3)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteBinary with too large input

           **Description**

              Call ``WriteBinary([content])``

              The content to be written shall exceed the maximum allowed size of the FS.

           **Expected Result**

              Function returns error ``kOutOfStorageSpace``

        #. Call ResetFile in order to avoid exhausting all the storage space

           **Description**

              Call ``fs1->ResetFile("File3")``

           **Expected Result**

              Function is successful


      - Scenario 4: ``WriteBinary()`` called, then ``SyncToFile()`` is called to flush the file content

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File2" for read and write

           **Description**

              Call ``fs1->OpenFileReadWrite(File2)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteBinary

           **Description**

              Call ``WriteBinary(<random binary data>)``

           **Expected Result**

              Function is successful

        #. Call SyncToFile

           **Description**

              Call ``SyncToFile()`` to flush the file buffer to storage

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File2" and check the value is the same as what was written

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to the one written with ``WriteBinary()``


      - Scenario 5: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend``

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open File4 for read and write with OpenMode::kAppend

           **Description**

              Call ``fs1->OpenFileReadWrite("File4", OpenMode::kAppend)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteBinary()

           **Description**

              Call ``WriteBinary(<random binary data>)``

           **Expected Result**

              Function is successful

        #. Call SyncToFile()

           **Description**

              Call ``SyncToFile()`` to flush the file buffer to storage

           **Expected Result**

              The buffer is flushed to storage

        #. Check that the contents of the file are as expected

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to "0123456789"+<written random binary data>


      - Scenario 6: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend`` after moving position to the end

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open File5 for read and write with OpenMode::kAppend

           **Description**

              Call ``fs1->OpenFileReadWrite("File5", OpenMode::kAppend)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Move the cursor position to the end

           **Description**

              Call ``MovePosition(ara::per::Origin::kEnd, 0)``

           **Expected Result**

              Function is successful

        #. Call WriteBinary()

           **Description**

              Call ``WriteBinary(<random binary data>)``

           **Expected Result**

              Function is successful

        #. Call SyncToFile()

           **Description**

              Call ``SyncToFile()`` to flush the file buffer to storage

           **Expected Result**

              The buffer is flushed to storage

        #. Check that the contents of the file are as expected

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to "0123456789"+<written random binary data>


      - Scenario 7: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend`` after reading and moving position to the end

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open File6 for read and write with OpenMode::kAppend

           **Description**

              Call ``fs1->OpenFileReadWrite("File6", OpenMode::kAppend)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call ReadBinary() to move the cursor to the end

           **Description**

              Call ``ReadBinary()``

           **Expected Result**

              Function is successful

        #. Move the cursor position to the end with MovePosition()

           **Description**

              Call ``MovePosition(ara::per::Origin::kEnd, 0)``

           **Expected Result**

              Function is successful

        #. Call WriteBinary()

           **Description**

              Call ``WriteBinary(<random binary data>)``

           **Expected Result**

              Function is successful

        #. Call SyncToFile()

           **Description**

              Call ``SyncToFile()`` to flush the file buffer to storage

           **Expected Result**

              The buffer is flushed to storage

        #. Check that the contents of the file are as expected

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to "0123456789"+<written random binary data>


      - Scenario 8: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend`` after reading and moving position to the beginning

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open File7 for read and write with OpenMode::kAppend

           **Description**

              Call ``fs1->OpenFileReadWrite("File7", OpenMode::kAppend)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call ReadBinary() to move the cursor to the end

           **Description**

              Call ``ReadBinary()``

           **Expected Result**

              Function is successful

        #. Move the cursor position to the beginning

           **Description**

              Call ``MovePosition(ara::per::Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

        #. Call WriteBinary()

           **Description**

              Call ``WriteBinary(<random binary data>)``

           **Expected Result**

              Function is successful

        #. Call SyncToFile()

           **Description**

              Call ``SyncToFile()`` to flush the file buffer to storage

           **Expected Result**

              The buffer is flushed to storage

        #. Check that the contents of the file are as expected

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to "0123456789"+<written random binary data>


      - Scenario 9: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend`` with content exceeding the internal buffer size

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open File8 for read and write with OpenMode::kAppend

           **Description**

              Call ``fs1->OpenFileReadWrite("File8", OpenMode::kAppend)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call ReadBinary() to move the cursor to the end

           **Description**

              Call ``ReadBinary()``

           **Expected Result**

              Function is successful

        #. Move the cursor position to the beginning

           **Description**

              Call ``MovePosition(ara::per::Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

        #. Call WriteBinary() with string content of lenth 4090B

           **Description**

              Construct a string containing 4090 random binary data (will exceed 4096B internal buffer size when including initial content)
              Call ``WriteBinary([string])``

           **Expected Result**

              Function is successful

        #. Call SyncToFile()

           **Description**

              Call ``SyncToFile()`` to flush the file buffer to storage

           **Expected Result**

              The buffer is flushed to storage

        #. Check that the contents of the file are as expected

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to "0123456789"+<written random binary data>.


      - Scenario 10: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend`` with content exceeding the internal buffer size twice

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open File9 for read and write with OpenMode::kAppend

           **Description**

              Call ``fs1->OpenFileReadWrite("File9", OpenMode::kAppend)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call ReadBinary() to move the cursor to the end

           **Description**

              Call ``ReadBinary()``

           **Expected Result**

              Function is successful

        #. Move the cursor position to the beginning

           **Description**

              Call ``MovePosition(ara::per::Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

        #. Call WriteBinary() with string content of lenth 9000B

           **Description**

              Construct a string containing 9000 random binary data (will exceed 4096B internal buffer size twice when including initial content)
              Call ``WriteBinary([string])``

           **Expected Result**

              Function is successful

        #. Call SyncToFile()

           **Description**

              Call ``SyncToFile()`` to flush the file buffer to storage

           **Expected Result**

              The buffer is flushed to storage

        #. Check that the contents of the file are as expected

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to "0123456789"+<written random binary data>.


      - Scenario 11: ``WriteBinary()`` called on file opened with ``OpenMode::kAppend`` twice, with position moved to the beginning in between

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open File10 for read and write with OpenMode::kAppend

           **Description**

              Call ``fs1->OpenFileReadWrite("File10", OpenMode::kAppend)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteBinary()

           **Description**

              Call ``WriteBinary(<random binary data>)``

           **Expected Result**

              Function is successful

        #. Move the cursor position to the beginning

           **Description**

              Call ``MovePosition(ara::per::Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

        #. Call WriteBinary() again

           **Description**

              Call ``WriteBinary(<random binary data>)``

           **Expected Result**

              Function is successful

        #. Call SyncToFile()

           **Description**

              Call ``SyncToFile()`` to flush the file buffer to storage

           **Expected Result**

              The buffer is flushed to storage

        #. Check that the contents of the file are as expected

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to <written random binary data>+<written random binary data>.

      - Scenario 12a: ``WriteBinary()`` is used to write a series of data buffers of size 4096 containing all valid values of a Byte.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open ``File12`` (new file) for read and write with default OpenMode

           **Description**

              Call ``fs1->OpenFileReadWrite("File12")``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Create a local buffer of 4096 Bytes (== block size)

           **Description**

            Declare an Vector of Bytes with 4096 entries

        #. Fill the buffer with all valid values of a Byte, and write the buffer to the file

           **Description**

            In a loop iterate through values 0-255 (``d``);

               - Completely fill the buffer with the value ``d``;

               - Seek to the start of the file with ``readWriteAccessor->SetPosition(0)``

               - Write the entire buffer to the file with ``readWriteAccessor->WriteBinary(...)``

               - Sync the data to disk with ``readWriteAccessor->SyncToFile()``

               - Check that the file content is correct by comparing the on-disk file content against the source buffer

           **Expected Result**

              All API calls shall succeed

      - Scenario 12b: ``WriteBinary()`` is used to write a series of data buffers of size larger than 4096 containing all valid values of a Byte.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open ``File12`` (new file) for read and write with default OpenMode

           **Description**

              Call ``fs1->OpenFileReadWrite("File12")``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Create a local buffer of 4096+128 Bytes (greater than block size)

           **Description**

            Declare an Vector of Bytes with 4096+128 entries

        #. Fill the buffer with all valid values of a Byte, and write the buffer to the file

           **Description**

            In a loop iterate through values 0-255 (``d``);

               - Completely fill the buffer with the value ``d``;

               - Seek to the start of the file with ``readWriteAccessor->SetPosition(0)``

               - Write the entire buffer to the file with ``readWriteAccessor->WriteBinary(...)``

               - Sync the data to disk with ``readWriteAccessor->SyncToFile()``

               - Check that the file content is correct by comparing the on-disk file content against the source buffer

           **Expected Result**

              All API calls shall succeed


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtWriteBinary`` and execute ``BtWriteBinary``

         **Expected Result**

            - Output: ``Execution of the binary './BtWriteBinary' with filter '*' was successful``
            - File ``BtWriteBinary.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtWriteBinary_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 11 tests.``
