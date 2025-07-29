.. test_spec:: BtReadBinary
   :id: TS_BINARY_READ_BINARY
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00421, SWS_PER_00422, SWS_PER_00527, SWS_PER_00528, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01149,
           PER_TPS_MANI_01142, PER_TPS_MANI_01205, PER_TPS_MANI_01206, PER_TPS_MANI_01321, PER_TPS_MANI_01322,
           PER_TPS_MANI_01139, PER_TPS_MANI_01140
   :satisfied_by: TR_BINARY_READ_BINARY
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that ``ReadBinary()`` correctly reads the contents of files as per specification.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``ReadBinary()`` is called on an empty file
      - Scenario 2: ``ReadBinary()`` is called on a file with multiple lines of text
      - Scenario 3: ``ReadBinary()`` is called on a valid text file, starting from position 0
      - Scenario 4: ``ReadBinary()`` is called on a valid text file, not starting from position 0
      - Scenario 5: ``ReadBinary()`` is called when position is EOF
      - Scenario 6: ``ReadBinary()`` is called on a file where there is a CRC mismatch
      - Scenario 7: ``ReadBinary(n)`` is called on an empty file
      - Scenario 8: ``ReadBinary(n)`` is called on a file with multiple lines of text
      - Scenario 9: ``ReadBinary(n)`` is called on a valid text file, starting from position 0, where n does not exceed the file size
      - Scenario 10: ``ReadBinary(n)`` is called on a valid text file, not starting from position 0, where n does not exceed the file size
      - Scenario 11: ``ReadBinary(n)`` is called on a valid text file, where n exceeds the file size
      - Scenario 12: Check position after writing to a file with existing content and reading it from the beginning
      - Scenario 13: Check position after writing to an empty file and reading it from the beginning
      - Scenario 14: ``WriteBinary()`` is called on empty file, then the file is read with ReadBinary() from the beginning, then GetPosition is called

      The content of the files to be read shall not be written using ara::per functionality to test ReadBinary() in isolation from other functionality.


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

                   Path: ``/opt/vrte/apps/BtReadBinary/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   Redundancy: CRC

                   ========  ===============================================  ===============================
                   Filename  Initial content file path                        Initial content
                   ========  ===============================================  ===============================
                   File1     /opt/vrte/apps/BtReadBinary/per/initFiles/init1
                   File2     /opt/vrte/apps/BtReadBinary/per/initFiles/init2  First line\nSecond line
                   File3     /opt/vrte/apps/BtReadBinary/per/initFiles/init3  Test content for reading
                   File4     /opt/vrte/apps/BtReadBinary/per/initFiles/init4  Validation failed test content
                   File5     /opt/vrte/apps/BtReadBinary/per/initFiles/init5  content
                   File6     /opt/vrte/apps/BtReadBinary/per/initFiles/init1
                   ========  ===============================================  ===============================

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.


           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtReadBinary/var``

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


      - Scenario 1: ``ReadBinary()`` is called on an empty file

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

         #. Call ReadBinary

           **Description**

              Call ``ReadBinary()``

           **Expected Result**

              Function returns error ``kIsEof``


      - Scenario 2: ``ReadBinary()`` is called on a file with multiple lines of text

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File2" for read only

           **Description**

              Call ``OpenFileReadOnly(File2)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call ReadBinary

            **Description**

               Call ``ReadBinary()``

            **Expected Result**

               Function returns an ara::core::Vector<ara::core::Byte> object containing ``First line\nSecond line`` in binary format.

               The binary format can be converted to a string with ``reinterpret_cast<const char*>()`` to allow comparing to a human-readable string.

      - Scenario 3: ``ReadBinary()`` is called on a valid text file, starting from position 0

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

         #. Call ReadBinary

            **Description**

               Call ``ReadBinary()``

            **Expected Result**

               Function returns an ara::core::Vector<ara::core::Byte> object containing ``Test content for reading`` in binary format


      - Scenario 4: ``ReadBinary()`` is called on a valid text file, not starting from position 0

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

         #. Call ReadBinary

            **Description**

               Call ``ReadBinary()``

            **Expected Result**

               Function returns an ara::core::Vector<ara::core::Byte> object containing ``content for reading`` in binary format


      - Scenario 5: ``ReadBinary()`` is called when position is EOF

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

            .. note:: We have to use ReadBinary() to move the position because SetPosition() and MovePosition() do not allow moving to EOF

            **Description**

               Call ``ReadBinary(24)``

            **Expected Result**

              Function is successful

         #. Call ReadBinary

            **Description**

               Call ``ReadBinary()``

            **Expected Result**

               Function returns error ``kIsEof``


      - Scenario 6: ``ReadBinary()`` is called on a file where there is a CRC mismatch

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt "File3" by writing into it with non-ara::per functionality

           **Description**

              Write over the contents of "File3" to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File3" content is different to the original content

        #. Open "File3" for read only

           **Description**

              Call ``OpenFileReadOnly(File4)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call ReadBinary()

            **Description**

               Call ``ReadBinary()``

            **Expected Result**

               Function returns error ``kValidationFailed``


      - Scenario 7: ``ReadBinary(n)`` is called on an empty file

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

         #. Call ReadBinary(n)

           **Description**

              Call ``ReadBinary(5)``

           **Expected Result**

              Function returns error ``kIsEof``


      - Scenario 8: ``ReadBinary(n)`` is called on a file with multiple lines of text

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File2" for read only

           **Description**

              Call ``OpenFileReadOnly(File2)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call ReadBinary(n)

            **Description**

               Call ``ReadBinary(17)``

            **Expected Result**

               Function returns an ara::core::Vector<ara::core::Byte> object containing ``First line\nSecond`` in binary format.


      - Scenario 9: ``ReadBinary(n)`` is called on a valid text file, starting from position 0, where n does not exceed the file size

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

         #. Call ReadBinary(n)

            **Description**

               Call ``ReadBinary(12)``

            **Expected Result**

               Function returns an ara::core::Vector<ara::core::Byte> object containing ``Test content`` in binary format


      - Scenario 10: ``ReadBinary(n)`` is called on a valid text file, not starting from position 0, where n does not exceed the file size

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

         #. Call ReadBinary(n)

            **Description**

               Call ``ReadBinary(7)``

            **Expected Result**

               Function returns an ara::core::Vector<ara::core::Byte> object containing ``content`` in binary format


      - Scenario 11: ``ReadBinary(n)`` is called on a valid text file, where n exceeds the file size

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

         #. Call ReadBinary(n)

            **Description**

               Call ``ReadBinary(25)``

            **Expected Result**

               Function returns an ara::core::Vector<ara::core::Byte> object containing ``Test content for reading`` in binary format

         #. Check that current position is EOF

            **Description**

               Call ``IsEof()``

            **Expected Result**

               Function returns ``true``


      - Scenario 12: Check position after writing to a file with existing content and reading it from the beginning
     
        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully
    
        #. Open "File5"

           **Description**

              Call ``fileAccessor = OpenFileReadWrite("File5")``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned
    
        #. Call WriteBinary to write something to the file

           **Description**

              Construct a byte array called ``content`` and call ``fileAccessor->WriteBinary(Span<Byte>(content, sizeof(content)))``

           **Expected Result**

              Function is successful
                  
        #. Call MovePosition to return the cursor to the beginning of the file

           **Description**

              Call ``fileAccessor->MovePosition(Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

        #. Call ReadBinary to read the full contents of the file

           **Description**

              Call ``fileAccessor->ReadBinary()``

           **Expected Result**

              Function is successful

        #. Check that the position returned by ``GetPosition()`` is equal to the length of the written bytes

           **Description**

              Call ``fileAccessor->GetPosition()``

           **Expected Result**

              Returned value is equal to the size of the content array

     
      - Scenario 13: Check position after writing to an empty file and reading it from the beginning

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
    
        #. Call WriteBinary to write something to the file

           **Description**

              Construct a byte array called ``content`` and call ``fileAccessor->WriteBinary(Span<Byte>(content, sizeof(content)))``

           **Expected Result**

              Function is successful
                  
        #. Call MovePosition to return the cursor to the beginning of the file

           **Description**

              Call ``fileAccessor->MovePosition(Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

        #. Call ReadBinary to read the full contents of the file

           **Description**

              Call ``fileAccessor->ReadBinary()``

           **Expected Result**

              Function is successful

        #. Check that the position returned by ``GetPosition()`` is equal to the length of the written bytes

           **Description**

              Call ``fileAccessor->GetPosition()``

           **Expected Result**

              Returned value is equal to the size of the content array


      - Scenario 14: ``WriteBinary()`` is called on empty file, then the file is read with ReadBinary() from the beginning, then GetPosition is called

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open File6 for read and write

           **Description**

              Call ``fs1->OpenFileReadWrite("File6")``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteBinary()

           **Description**

              Call ``WriteBinary("newcontent")``

           **Expected Result**

              Function is successful

        #. Call SyncToFile()

           **Description**

              Call ``SyncToFile()`` to flush the file buffer to storage

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File6" and check the value is the same as what was written

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to the one written with ``WriteBinary()``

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

        #. Call ReadBinary() to move the cursor to the end

           **Description**

              Call ``ReadBinary()``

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

            Change into the test folder ``/opt/vrte/VRTE_BT/BtReadBinary`` and execute ``BtReadBinary``

         **Expected Result**

            - Output: ``Execution of the binary './BtReadBinary' with filter '*' was successful``
            - File ``BtReadBinary.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtReadBinary_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 14 tests.``
