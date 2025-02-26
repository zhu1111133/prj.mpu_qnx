.. test_spec:: BtReadText
   :id: TS_BINARY_READ_TEXT
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00420, SWS_PER_00165, SWS_PER_00522, SWS_PER_00523, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01149,
           PER_TPS_MANI_01142, PER_TPS_MANI_01205, PER_TPS_MANI_01206, PER_TPS_MANI_01321, PER_TPS_MANI_01322,
           PER_TPS_MANI_01139, PER_TPS_MANI_01140
   :satisfied_by: TR_BINARY_READ_TEXT
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that ``ReadText()`` correctly reads the contents of files as per specification.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``ReadText()`` is called on an empty file
      - Scenario 2: ``ReadText()`` is called on a file with multiple lines of text
      - Scenario 3: ``ReadText()`` is called on a valid text file, starting from position 0
      - Scenario 4: ``ReadText()`` is called on a valid text file, not starting from position 0
      - Scenario 5: ``ReadText()`` is called when position is EOF
      - Scenario 6: ``ReadText()`` is called on a file where there is a CRC mismatch
      - Scenario 7: ``ReadText()`` is called after WriteText()
      - Scenario 8: ``ReadText(n)`` is called on an empty file
      - Scenario 9: ``ReadText(n)`` is called on a file with multiple lines of text
      - Scenario 10: ``ReadText(n)`` is called on a valid text file, starting from position 0, where n does not exceed the file size
      - Scenario 11: ``ReadText(n)`` is called on a valid text file, not starting from position 0, where n does not exceed the file size
      - Scenario 12: ``ReadText(n)`` is called on a valid text file, where n exceeds the file size
      - Scenario 13: ``ReadText(n)`` is called after WriteText()
      - Scenario 14: ``ReadText()`` is is called on a valid text file that contains a null character
      - Scenario 15: Check position after writing to a file with existing content and reading it from the beginning
      - Scenario 16: Check position after writing to an empty file and reading it from the beginning
      - Scenario 17: WriteText() is called on empty file, then the file is read with ReadText() from the beginning, then GetPosition is called


      The content of the files to be read shall not be written using ara::per functionality to test ReadText() in isolation from other functionality.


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

                   Path: ``/opt/vrte/apps/BtReadText/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

                   Redundancy: CRC

                   ========  ===============================================  ===============================
                   Filename  Initial content file path                        Initial content
                   ========  ===============================================  ===============================
                   File1     /opt/vrte/apps/BtReadText/per/initFiles/init1
                   File2     /opt/vrte/apps/BtReadText/per/initFiles/init2    First line\nSecond line
                   File3     /opt/vrte/apps/BtReadText/per/initFiles/init3    Test content for reading
                   File4     /opt/vrte/apps/BtReadText/per/initFiles/init4    Validation failed test content
                   File5     /opt/vrte/apps/BtReadText/per/initFiles/init5    init content
                   File6     /opt/vrte/apps/BtReadText/per/initFiles/init6    null\0character
                   File7     /opt/vrte/apps/BtReadText/per/initFiles/init7    content
                   File8     /opt/vrte/apps/BtReadText/per/initFiles/init1
                   ========  ===============================================  ===============================

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.


           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtReadText/var``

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


      - Scenario 1: ``ReadText()`` is called on an empty file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File1" for read only

           **Description**

              Call ``OpenFileReadOnly(File1)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call ReadText

           **Description**

              Call ``ReadText()``

           **Expected Result**

              Function returns error ``kIsEof``


      - Scenario 2: ``ReadText()`` is called on a file with multiple lines of text

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File2"` for read only

           **Description**

              Call ``OpenFileReadOnly(File2)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call ReadText

            **Description**

               Call ``ReadText()``

            **Expected Result**

               Function returns an ara::core::String object containing ``First line\nSecond line``


      - Scenario 3: ``ReadText()`` is called on a valid text file, starting from position 0

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File3" for read only

           **Description**

              Call ``OpenFileReadOnly(File3)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call ReadText

            **Description**

               Call ``ReadText()``

            **Expected Result**

               Function returns an ara::core::String object containing ``Test content for reading``


      - Scenario 4: ``ReadText()`` is called on a valid text file, not starting from position 0

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File3" for read only

           **Description**

              Call ``OpenFileReadOnly(File3)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Move the position

            **Description**

               Call ``SetPosition(5)``

            **Expected Result**

               Position is set to 5

         #. Call ReadText

            **Description**

               Call ``ReadText()``

            **Expected Result**

               Function returns an ara::core::String object containing ``content for reading``


      - Scenario 5: ``ReadText()`` is called when position is EOF

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File3" for read only

           **Description**

              Call ``OpenFileReadOnly(File3)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Move the position to EOF

            .. note:: We have to use ReadText() to move the position because SetPosition() and MovePosition() do not allow moving to EOF

            **Description**

               Call ``ReadText(24)``

            **Expected Result**

              Function is successful

         #. Call ReadText

            **Description**

               Call ``ReadText()``

            **Expected Result**

               Function returns error ``kIsEof``


      - Scenario 6: ``ReadText()`` is called on a file where there is a CRC mismatch

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File4" for read only

           **Description**

              Call ``OpenFileReadOnly(File4)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

        #. Corrupt "File4" by writing into it with non-ara::per functionality

           **Description**

              Write over the contents of "File4" to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File4" content is different to the original content

         #. Call ReadText()

            **Description**

               Call ``ReadText()``

            **Expected Result**

               Function returns error ``kValidationFailed``


      - Scenario 7: ``ReadText()`` is called after ``WriteText()``

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Reset "File5" to its initial content

           **Description**

              Call ``ResetFile(File5)`` to reset the file with its initial content, which is one line string "init content".

           **Expected Result**

              Function is successful

        #. Open "File5" for read only

           **Description**

              Call ``OpenFileReadOnly(File5)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

        #. Call ReadText()

           **Description**

              Confirm content of the file before writing. The mainly focused ReadText() call will come at later step, it's not this call.

           **Expected Result**

              "File5" content is same as the initial content

        #. Open "File5" for read-write

           **Description**

              After handle from OpenFileReadOnly() was closed, open the same file with OpenFileReadWrite()

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteText() to overwrite with a shorter string

           **Description**

              Overwrite head part of the text "init content" with shorter string "some text". That leaves last three characters "ent" unchanged.

           **Expected Result**

              Function is successful

        #. Call SyncToFile()

           **Description**

              Call SyncToFile() to sync the content update into storage.

           **Expected Result**

              Function is successful

        #. Call IsEof()

           **Description**

              Call ``IsEof()`` of the ReadWriteAccessor object. Since the WriteText() wrote shorter string than the "init content", current position is not EOF.

           **Expected Result**

              Function returns False

        #. Call ReadText()

           **Description**

              Call ``ReadText()``. This second ReadText() call is the one mainly focused in this scenario.

           **Expected Result**

              Function returns an ara::core::String object containing "ent"


      - Scenario 8: ``ReadText(n)`` is called on an empty file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File1" for read only

           **Description**

              Call ``OpenFileReadOnly(File1)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call ReadText(n)

           **Description**

              Call ``ReadText(5)``

           **Expected Result**

              Function returns error ``kIsEof``


      - Scenario 9: ``ReadText(n)`` is called on a file with multiple lines of text

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File2"` for read only

           **Description**

              Call ``OpenFileReadOnly(File2)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call ReadText(n)

            **Description**

               Call ``ReadText(17)``

            **Expected Result**

               Function returns an ara::core::String object containing ``First line\nSecond``


      - Scenario 10: ``ReadText(n)`` is called on a valid text file, starting from position 0, where n does not exceed the file size

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File3" for read only

           **Description**

              Call ``OpenFileReadOnly(File3)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call ReadText(n)

            **Description**

               Call ``ReadText(12)``

            **Expected Result**

               Function returns an ara::core::String object containing ``Test content``


      - Scenario 11: ``ReadText(n)`` is called on a valid text file, not starting from position 0, where n does not exceed the file size

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File3" for read only

           **Description**

              Call ``OpenFileReadOnly(File3)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Move the position

            **Description**

               Call ``SetPosition(5)``

            **Expected Result**

              Function is successful

         #. Call ReadText(n)

            **Description**

               Call ``ReadText(7)``

            **Expected Result**

               Function returns an ara::core::String object containing ``content``


      - Scenario 12: ``ReadText(n)`` is called on a valid text file, where n exceeds the file size

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File3" for read only

           **Description**

              Call ``OpenFileReadOnly(File3)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call ReadText(n)

            **Description**

               Call ``ReadText(25)``

            **Expected Result**

               Function returns an ara::core::String object containing ``Test content for reading``

         #. Check that current position is EOF

            **Description**

               Call ``IsEof()``

            **Expected Result**

               Function returns ``true``

      - Scenario 13: ``ReadText(n)`` is called after WriteText()

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Reset "File5" to its initial content

           **Description**

              Call ``ResetFile(File5)`` to reset the file with its initial content, which is one line string "init content".

           **Expected Result**

              Function is successful

        #. Open "File5" for read only

           **Description**

              Call ``OpenFileReadOnly(File5)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

        #. Call ReadText()

           **Description**

              Confirm content of the file before writing. The mainly focused ReadText() call will come at later step, it's not this call.

           **Expected Result**

              "File5" content is same as the initial content

        #. Open "File5" for read-write

           **Description**

              After handle from OpenFileReadOnly() was closed, open the same file with OpenFileReadWrite()

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteText() to overwrite with a shorter string

           **Description**

              Overwrite head part of the text "init content" with shorter string "some text". That leaves last three characters "ent" unchanged.

           **Expected Result**

              Function is successful

        #. Call SyncToFile()

           **Description**

              Call SyncToFile() to sync the content update into storage.

           **Expected Result**

              Function is successful

        #. Call IsEof()

           **Description**

              Call ``IsEof()`` of the ReadWriteAccessor object. Since the WriteText() wrote shorter string than the "init content", current position is not EOF.

           **Expected Result**

              Function returns False

        #. Call ReadText(ULLONG_MAX)

           **Description**

              Call ``ReadText(ULLONG_MAX)``. This second ReadText() call is the one mainly focused in this scenario.

           **Expected Result**

              Function returns an ara::core::String object containing "ent"

      - Scenario 14: ``ReadText()`` is is called on a valid text file that contains a null character

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File6" for read only

           **Description**

              Call ``OpenFileReadOnly(File6)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call ReadText

            **Description**

               Call ``ReadText()``

            **Expected Result**

               Function returns an ara::core::String object containing ``null\0character``


      - Scenario 15: Check position after writing to a file with existing content and reading it from the beginning
     
        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully
    
        #. Open "File7"

           **Description**

              Call ``fileAccessor = OpenFileReadWrite("File7")``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned
    
        #. Call WriteText to write something to the file

           **Description**

              Construct a String called ``content`` and call ``fileAccessor->WriteText(content)``

           **Expected Result**

              Function is successful
                  
        #. Call MovePosition to return the cursor to the beginning of the file

           **Description**

              Call ``fileAccessor->MovePosition(Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

        #. Call ReadText to read the full contents of the file

           **Description**

              Call ``fileAccessor->ReadText()``

           **Expected Result**

              Function is successful

        #. Check that the position returned by ``GetPosition()`` is equal to the length of the written bytes

           **Description**

              Call ``fileAccessor->GetPosition()``

           **Expected Result**

              Returned value is equal to the size of the content array

     
      - Scenario 16: Check position after writing to an empty file and reading it from the beginning

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully
    
        #. Open a new file that has no content

           **Description**

              Call ``fileAccessor = OpenFileReadWrite("Newfile")``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned
    
        #. Call WriteText to write something to the file

           **Description**

              Construct a String called ``content`` and call ``fileAccessor->WriteText(content)``

           **Expected Result**

              Function is successful
                  
        #. Call MovePosition to return the cursor to the beginning of the file

           **Description**

              Call ``fileAccessor->MovePosition(Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

        #. Call ReadText to read the full contents of the file

           **Description**

              Call ``fileAccessor->ReadText()``

           **Expected Result**

              Function is successful

        #. Check that the position returned by ``GetPosition()`` is equal to the length of the written bytes

           **Description**

              Call ``fileAccessor->GetPosition()``

           **Expected Result**

              Returned value is equal to the size of the content array


      - Scenario 17: ``WriteText()`` is called on empty file, then the file is read with ReadText() from the beginning, then GetPosition is called

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open File8 for read and write

           **Description**

              Call ``fs1->OpenFileReadWrite("File8")``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteText()

           **Description**

              Call ``WriteText("newcontent")``

           **Expected Result**

              Function is successful

        #. Call SyncToFile()

           **Description**

              Call ``SyncToFile()`` to flush the file buffer to storage

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File8" and check the value is the same as what was written

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to the one written with ``WriteText()``

        #. Move the cursor position to the beginning

           **Description**

              Call ``MovePosition(Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

         #. Call GetPosition

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns ``0``

        #. Call ReadText() to move the cursor to the end

           **Description**

              Call ``ReadText()``

           **Expected Result**

              Function is successful

         #. Call GetPosition

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns ``10``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtReadText`` and execute ``BtReadText``

         **Expected Result**

            - Output: ``Execution of the binary './BtReadText' with filter '*' was successful``
            - File ``BtReadText.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtReadText_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 17 tests.``
