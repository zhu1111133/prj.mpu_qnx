.. test_spec:: BtWriteText
   :id: TS_BINARY_WRITE_TEXT
   :status: accepted
   :tests: BP_ARA_PER, SB_LIB_RB_PER,
           SWS_PER_00122, SWS_PER_00166, SWS_PER_00529, SWS_PER_00321, SWS_PER_00457, SWS_PER_00533, SWS_PER_00472,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067,
           PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01142, PER_TPS_MANI_01149,PER_TPS_MANI_01150,
           PER_TPS_MANI_01205,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_WRITE_TEXT
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that the ``WriteText()`` function behaves as expected.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``WriteText()`` called on an empty file
      - Scenario 2: ``WriteText()`` called on file with pre-existing content
      - Scenario 3: ``WriteText()`` called when there is no more storage space
      - Scenario 4: ``WriteText()`` called, then ``SyncToFile()`` is called to flush the file content
      - Scenario 5: ``WriteText()`` called to partially overwrite initial text
      - Scenario 6: ``WriteText()`` called to append to initial text
      - Scenario 7: ``WriteText()`` called on file opened with ``OpenMode::kAppend``
      - Scenario 8: ``WriteText()`` called on file opened with ``OpenMode::kAppend`` after moving position to the end
      - Scenario 9: ``WriteText()`` called on file opened with ``OpenMode::kAppend`` after reading and moving position to the end
      - Scenario 10: ``WriteText()`` called on file opened with ``OpenMode::kAppend`` after reading and moving position to the beginning
      - Scenario 11: ``WriteText()`` called on file opened with ``OpenMode::kAppend`` with content exceeding the internal buffer size
      - Scenario 12: ``WriteText()`` called on file opened with ``OpenMode::kAppend`` with content exceeding the internal buffer size twice
      - Scenario 13: ``WriteText()`` called on file opened with ``OpenMode::kAppend`` twice, with position moved to the beginning in between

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

                   Path: ``/opt/vrte/apps/BtWriteText/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

                   ========  ==============================================  =================
                   Filename  Initial content file path                       Initial content
                   ========  ==============================================  =================
                   File1     /opt/vrte/apps/BtWriteText/per/initFiles/init1
                   File2     /opt/vrte/apps/BtWriteText/per/initFiles/init2  0123456789
                   File3     /opt/vrte/apps/BtWriteText/per/initFiles/init3  Partial overwrite
                   File4     /opt/vrte/apps/BtWriteText/per/initFiles/init4  Append to this
                   File5     /opt/vrte/apps/BtWriteText/per/initFiles/init5
                   File6     /opt/vrte/apps/BtWriteText/per/initFiles/init2  0123456789
                   File7     /opt/vrte/apps/BtWriteText/per/initFiles/init2  0123456789
                   File8     /opt/vrte/apps/BtWriteText/per/initFiles/init2  0123456789
                   File9     /opt/vrte/apps/BtWriteText/per/initFiles/init2  0123456789
                   File10    /opt/vrte/apps/BtWriteText/per/initFiles/init2  0123456789
                   File11    /opt/vrte/apps/BtWriteText/per/initFiles/init2  0123456789
                   File12    /opt/vrte/apps/BtWriteText/per/initFiles/init2  0123456789
                   File13    /opt/vrte/apps/BtWriteText/per/initFiles/init1
                   ========  ==============================================  =================

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtWriteText/var``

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


      - Scenario 1: ``WriteText()`` called on an empty file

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

        #. Call WriteText

           **Description**

              Call ``WriteText("Some text to write")``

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

              Read value is equal to the one written with ``WriteText()``


      - Scenario 2: ``WriteText()`` called on file with pre-existing content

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

        #. Call WriteText

           **Description**

              Call ``WriteText("Test content")``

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

              Read value is equal to the one written with ``WriteText()``


      - Scenario 3: ``WriteText()`` called when there is no more storage space

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File5" for read and write

           **Description**

              Call ``fs1->OpenFileReadWrite(File5)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteText with too large input string

           **Description**

              Call ``WriteText([content])``

              The content to be written shall exceed the maximum allowed size of the FS.

           **Expected Result**

              Function returns error ``kOutOfStorageSpace``

        #. Call ResetFile in order to avoid exhausting all the storage space

           **Description**

              Call ``fs1->ResetFile("File5")``

           **Expected Result**

              Function is successful


      - Scenario 4: ``WriteText()`` called, then ``SyncToFile()`` is called to flush the file content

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

        #. Call WriteText

           **Description**

              Call ``WriteText("Content for test file")``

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

              Read value is equal to the one written with ``WriteText()``

      - Scenario 5: ``WriteText()`` called to partially overwrite initial text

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

        #. Call SetPosition

           **Description**

              Call ``SetPosition(7)``

           **Expected Result**

              Function is successful

        #. Call WriteText

           **Description**

              Call ``WriteText("ly overwritten content")``

           **Expected Result**

              Function is successful

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File3" and check the value is as expected

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is ``Partially overwritten content``


      - Scenario 6: ``WriteText()`` called to append to initial text

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File4" for read and write

           **Description**

              Call ``fs1->OpenFileReadWrite(File4)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call SetPosition

           **Description**

              Call ``SetPosition(14)``

           **Expected Result**

              Function is successful

        #. Call WriteText

           **Description**

              Call ``WriteText(" successfully")``

           **Expected Result**

              Function is successful

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File4" and check the value is as expected

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is ``Append to this successfully``


      - Scenario 7: ``WriteText()`` called on file opened with ``OpenMode::kAppend``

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

        #. Call WriteText()

           **Description**

              Call ``WriteText("appendedtext")``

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

              Read value is equal to "0123456789appendedtext"


      - Scenario 8: ``WriteText()`` called on file opened with ``OpenMode::kAppend`` after moving position to the end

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

        #. Move the cursor position to the end

           **Description**

              Call ``MovePosition(ara::per::Origin::kEnd, 0)``

           **Expected Result**

              Function is successful

        #. Call WriteText()

           **Description**

              Call ``WriteText("appendedtext")``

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

              Read value is equal to "0123456789appendedtext"


      - Scenario 9: ``WriteText()`` called on file opened with ``OpenMode::kAppend`` after reading and moving position to the end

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

        #. Call ReadText() to move the cursor to the end

           **Description**

              Call ``ReadText()``

           **Expected Result**

              Function is successful

        #. Move the cursor position to the end with MovePosition()

           **Description**

              Call ``MovePosition(ara::per::Origin::kEnd, 0)``

           **Expected Result**

              Function is successful

        #. Call WriteText()

           **Description**

              Call ``WriteText("appendedtext")``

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

              Read value is equal to "0123456789appendedtext"


      - Scenario 10: ``WriteText()`` called on file opened with ``OpenMode::kAppend`` after reading and moving position to the beginning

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

        #. Call ReadText() to move the cursor to the end

           **Description**

              Call ``ReadText()``

           **Expected Result**

              Function is successful

        #. Move the cursor position to the beginning

           **Description**

              Call ``MovePosition(ara::per::Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

        #. Call WriteText()

           **Description**

              Call ``WriteText("appendedtext")``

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

              Read value is equal to "0123456789appendedtext"


      - Scenario 11: ``WriteText()`` called on file opened with ``OpenMode::kAppend`` with content exceeding the internal buffer size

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

        #. Call ReadText() to move the cursor to the end

           **Description**

              Call ``ReadText()``

           **Expected Result**

              Function is successful

        #. Move the cursor position to the beginning

           **Description**

              Call ``MovePosition(ara::per::Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

        #. Call WriteText() with string content of lenth 4090B

           **Description**

              Construct a string containing 4090 characters (will exceed 4096B internal buffer size when including initial content)
              Call ``WriteText([string])``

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

              Read value is equal to "0123456789" + string consisting of 4090x 'a'.


      - Scenario 12: ``WriteText()`` called on file opened with ``OpenMode::kAppend`` with content exceeding the internal buffer size twice

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open File11 for read and write with OpenMode::kAppend

           **Description**

              Call ``fs1->OpenFileReadWrite("File11", OpenMode::kAppend)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call ReadText() to move the cursor to the end

           **Description**

              Call ``ReadText()``

           **Expected Result**

              Function is successful

        #. Move the cursor position to the beginning

           **Description**

              Call ``MovePosition(ara::per::Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

        #. Call WriteText() with string content of lenth 9000B

           **Description**

              Construct a string containing 9000 characters (will exceed 4096B internal buffer size twice when including initial content)
              Call ``WriteText([string])``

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

              Read value is equal to "0123456789" + string consisting of 9000x 'a'.


      - Scenario 13: ``WriteText()`` called on file opened with ``OpenMode::kAppend`` twice, with position moved to the beginning in between

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open File12 for read and write with OpenMode::kAppend

           **Description**

              Call ``fs1->OpenFileReadWrite("File12", OpenMode::kAppend)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteText()

           **Description**

              Call ``WriteText("appendedtext")``

           **Expected Result**

              Function is successful

        #. Move the cursor position to the beginning

           **Description**

              Call ``MovePosition(ara::per::Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

        #. Call WriteText() again

           **Description**

              Call ``WriteText("appendedtext")``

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

              Read value is equal to "0123456789" + string consisting of 9000x 'a'.


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtWriteText`` and execute ``BtWriteText``

         **Expected Result**

            - Output: ``Execution of the binary './BtWriteText' with filter '*' was successful``
            - File ``BtWriteText.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtWriteText_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 13 tests.``
