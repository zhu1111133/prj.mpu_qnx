.. test_spec:: BtReadLine
   :id: TS_BINARY_READ_LINE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00119, SWS_PER_00524, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01139, PER_TPS_MANI_01140,
           PER_TPS_MANI_01149, PER_TPS_MANI_01142, PER_TPS_MANI_01205, PER_TPS_MANI_01206, PER_TPS_MANI_01321,
           PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_READ_LINE
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that ``ReadLine()`` correctly reads the contents of files as per specification.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``ReadLine()`` is called on an empty file
      - Scenario 2: ``ReadLine()`` is called on a file with multiple lines of text
      - Scenario 3: ``ReadLine()`` is called on a single-line text file
      - Scenario 4: ``ReadLine()`` is called when position is EOF
      - Scenario 5: ``ReadLine()`` is called on a file where there is a CRC mismatch
      - Scenario 6: ``ReadLine()`` is called with a custom delimiter
      - Scenario 7: ``ReadLine()`` is called and implicit recovery is checked using ``SyncToFile()``

      The content of the files to be read shall not be written using ara::per functionality to test ReadLine() in isolation from other functionality.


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

                   Path: ``/opt/vrte/apps/BtReadLine/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   Redundancy: CRC

                   ========  ===============================================  ================================
                   Filename  Initial content file path                        Initial content
                   ========  ===============================================  ================================
                   File1     /opt/vrte/apps/BtReadLine/per/initFiles/init1
                   File2     /opt/vrte/apps/BtReadLine/per/initFiles/init2    First line\nSecond line
                   File3     /opt/vrte/apps/BtReadLine/per/initFiles/init3    Test content for reading
                   File4     /opt/vrte/apps/BtReadLine/per/initFiles/init4    Validation failed test content
                   File5     /opt/vrte/apps/BtReadLine/per/initFiles/init5    Before delimiter|after delimiter
                   ========  ===============================================  ================================

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.


           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtReadLine/var``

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


      - Scenario 1: ``ReadLine()`` is called on an empty file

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

         #. Call ReadLine

           **Description**

              Call ``ReadLine()``

           **Expected Result**

              Function returns error ``kIsEof``


      - Scenario 2: ``ReadLine()`` is called on a file with multiple lines of text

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

         #. Call ReadLine

            **Description**

               Call ``ReadLine()``

            **Expected Result**

               Function returns an ara::core::String object containing ``First line``

         #. Check position

            **Description**

               Call ``GetPosition()``

            **Expected Result**

               Function returns the value 11


      - Scenario 3: ``ReadLine()`` is called on a single-line text file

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

         #. Call ReadLine

            **Description**

               Call ``ReadLine()``

            **Expected Result**

               Function returns an ara::core::String object containing ``Test content for reading``


      - Scenario 4: ``ReadLine()`` is called when position is EOF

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

         #. Move the position EOF

            .. note:: We have to use ReadLine() to move the position because SetPosition() and MovePosition() do not allow moving to EOF

            **Description**

               Call ``ReadLine(24)``

            **Expected Result**

              Function is successful

         #. Call ReadLine

            **Description**

               Call ``ReadLine()``

            **Expected Result**

               Function returns error ``kIsEof``


      - Scenario 5: ``ReadLine()`` is called on a file where there is a CRC mismatch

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

              Write over the contents of "File4"  to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File4" content is different to the original content

         #. Call ReadLine()

            **Description**

               Call ``ReadLine()``

            **Expected Result**

               Function returns error ``kValidationFailed``


      -  Scenario 6: ``ReadLine()`` is called with a custom delimiter

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File5" for read only

           **Description**

              Call ``OpenFileReadOnly(File5)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call ReadLine with custom delimiter '|'

            **Description**

               Call ``ReadLine('|')``

            **Expected Result**

               Function returns an ara::core::String object containing ``Before delimiter``

         #. Check position

            **Description**

               Call ``GetPosition()``

            **Expected Result**

               Function returns the value 17

         #. Call ReadLine with custom delimiter '|' again

            **Description**

               Call ``ReadLine('|')``

            **Expected Result**

               Function returns an ara::core::String object containing ``after delimiter``

      -  Scenario 7: ``ReadLine()`` is called and implicit recovery is checked using ``SyncToFile()``

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File3" for read and write

           **Description**

              Call ``OpenFileReadWrite("File3")``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call ReadLine without custom delimiter

            **Description**

               Call ``ReadLine()``

            **Expected Result**

               Function returns an ara::core::String object containing ``Test content for reading``

         #. Check SyncToFile is successful

            **Description**

               Call ``SyncToFile()``

            **Expected Result**

               Scenario was executed successfully

   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtReadLine`` and execute ``BtReadLine``

         **Expected Result**

            - Output: ``Execution of the binary './BtReadLine' with filter '*' was successful``
            - File ``BtReadLine.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtReadLine_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 7 tests.``
