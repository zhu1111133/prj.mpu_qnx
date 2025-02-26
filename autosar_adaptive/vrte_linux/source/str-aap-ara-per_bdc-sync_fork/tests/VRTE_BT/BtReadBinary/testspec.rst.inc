.. test_spec:: BtReadBinary
   :id: TS_BINARY_READ_BINARY
   :status: accepted
   :tests: SWS_PER_00421, SWS_PER_00422, SWS_PER_00527, SWS_PER_00528, SB_LIB_RB_PER,
           TPS_MANI_01000, TPS_MANI_01020, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_READ_BINARY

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
      - Scenario 111: ``ReadBinary(n)`` is called on a valid text file, where n exceeds the file size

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

                   Redundancy: CRC

                   ========  ===============================================  ===============================
                   Filename  Initial content file path                        Initial content
                   ========  ===============================================  ===============================
                   File1     /opt/vrte/apps/BtReadBinary/per/initFiles/init1
                   File2     /opt/vrte/apps/BtReadBinary/per/initFiles/init2  First line\nSecond line
                   File3     /opt/vrte/apps/BtReadBinary/per/initFiles/init3  Test content for reading
                   File4     /opt/vrte/apps/BtReadBinary/per/initFiles/init4  Validation failed test content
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


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtReadBinary`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtReadBinary' with filter '*' was successful``
            - File ``BtReadBinary.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtReadBinary_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 11 tests.``
