.. test_spec:: BtOpenFileReadOnly
   :id: TS_BINARY_OPEN_FILE_READ_ONLY
   :status: accepted
   :tests: SWS_PER_00114, SWS_PER_00376, SWS_PER_00512, SB_LIB_RB_PER,
           TPS_MANI_01000, TPS_MANI_01020, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_OPEN_FILE_READ_ONLY

   **Test Design**

      This test verifies that the ``OpenFileReadOnly()`` function behaves as expected

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Call ``OpenFileReadOnly(fileName)`` on non-existent file
      - Scenario 2: Call ``OpenFileReadOnly(fileName)`` on a valid file
      - Scenario 3: Call ``OpenFileReadOnly(fileName)`` on a file that is already open
      - Scenario 4: Call ``OpenFileReadOnly(fileName)`` on a file with a redundancy failure
      - Scenario 5: Call ``OpenFileReadOnly(fileName)`` on a file with integrity failure
      - Scenario 6: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning
      - Scenario 7: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheEnd
      - Scenario 8: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kTruncate
      - Scenario 9: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAppend
      - Scenario 10: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheEnd | OpenMode::kTruncate
      - Scenario 11: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd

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

                   Path: ``/opt/vrte/apps/BtOpenFileReadOnly/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Redundancy: CRC

                   ========  =====================================================  ================
                   Filename  Initial content file path                              Initial contents
                   ========  =====================================================  ================
                   File1     /opt/vrte/apps/BtOpenFileReadOnly/per/initFiles/init1
                   File2     /opt/vrte/apps/BtOpenFileReadOnly/per/initFiles/init1
                   File3     /opt/vrte/apps/BtOpenFileReadOnly/per/initFiles/init1
                   File4     /opt/vrte/apps/BtOpenFileReadOnly/per/initFiles/init4  0123456789
                   ========  =====================================================  ================

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtOpenFileReadOnly/var``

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


      - Scenario 1: Call ``OpenFileReadOnly(fileName)`` on non-existent file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("NonExistentFile")``

           **Expected Result**

              Function returns error ``kFileNotFound``


      - Scenario 2: Call ``OpenFileReadOnly(fileName)`` on a valid file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadAccessor>``


      - Scenario 3: Call ``OpenFileReadOnly(fileName)`` on a file that is already open

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadAccessor>``

        #. Call OpenFileReadOnly again

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function returns error ``kResourceBusy``


      - Scenario 4: Call ``OpenFileReadOnly(fileName)`` on a file with a redundancy failure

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

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File2")``

           **Expected Result**

              Function returns error ``kValidationFailed``


      - Scenario 5: Call ``OpenFileReadOnly(fileName)`` on a file with integrity failure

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

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File3")``

           **Expected Result**

              Function returns error ``kIntegrityCorrupted``


      - Scenario 6: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File4", OpenMode::kAtTheBeginning)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadAccessor>``

        #. Check position

           **Description**

              Call ``ReadAccessor.GetPosition()``

           **Expected Result**

              Function returns ``0``


      - Scenario 7: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheEnd

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File4", OpenMode::kAtTheEnd)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadAccessor>``

        #. Check position

           **Description**

              Call ``ReadAccessor.GetPosition()``

           **Expected Result**

              Function returns ``10``


      - Scenario 8: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kTruncate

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

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File4", OpenMode::kTruncate)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadAccessor>``

        #. Check position

           **Description**

              Call ``ReadAccessor.GetPosition()``

           **Expected Result**

              Function returns ``0``


      - Scenario 9: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAppend

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File4", OpenMode::kAppend)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadAccessor>``

        #. Check position

           **Description**

              Call ``ReadAccessor.GetPosition()``

           **Expected Result**

              Function returns ``0``


      - Scenario 10: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheEnd | OpenMode::kTruncate

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File4", OpenMode::kAtTheEnd | OpenMode::kTruncate)``

           **Expected Result**

              Function returns error ``kInvalidOpenMode``


      - Scenario 11: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File4", OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd)``

           **Expected Result**

              Function returns error ``kInvalidOpenMode``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtOpenFileReadOnly`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtOpenFileReadOnly' with filter '*' was successful``
            - File ``BtOpenFileReadOnly.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadOnly_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 11 tests.``
