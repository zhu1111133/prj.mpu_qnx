.. test_spec:: BtGetSize
   :id: TS_BINARY_GET_SIZE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00424, SWS_PER_00519
   :satisfied_by: TR_BINARY_GET_SIZE
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      This test verifies that the ``GetSize()`` function behaves as expected.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``GetSize()`` called on an empty file
      - Scenario 2: ``GetSize()`` called on a file with initial content
      - Scenario 3: ``GetSize()`` called on a file before and after writing data to it, without syncing
      - Scenario 4: ``GetSize()`` called on a file before and after writing data to it, after syncing
      - Scenario 5: ``GetSize()`` called on a file before and after a large amount of writing data to it
      - Scenario 6: ``GetSize()`` called on a file before and after moving position in the file
      - Scenario 7: ``GetSize()`` called on a file after writing over existing data

      The content of the files to be read shall not be written using ara::per functionality to test the functions under test in isolation from other functionality.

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

                   Path: ``/opt/vrte/apps/BtGetSize/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

                   ========  ============================================  ===============
                   Filename  Initial content file path                     Initial content
                   ========  ============================================  ===============
                   File1     /opt/vrte/apps/BtGetSize/per/initFiles/init1
                   File2     /opt/vrte/apps/BtGetSize/per/initFiles/init2  0123456789
                   File3     /opt/vrte/apps/BtGetSize/per/initFiles/init2  0123456789
                   File4     /opt/vrte/apps/BtGetSize/per/initFiles/init2  0123456789
                   File5     /opt/vrte/apps/BtGetSize/per/initFiles/init2  0123456789
                   File6     /opt/vrte/apps/BtGetSize/per/initFiles/init2  0123456789
                   File7     /opt/vrte/apps/BtGetSize/per/initFiles/init2  0123456789
                   ========  ============================================  ===============

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.


           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtGetSize/var``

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


      - Scenario 1: ``GetSize()`` called on an empty file

      The intention of this test is to verify that ``GetSize()`` returns 0 for an empty file.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File1" in read-write mode

           **Description**

              Call ``fs1->OpenFileReadWrite(File1)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call GetSize()

           **Description**

              Call ``GetSize()``

           **Expected Result**

              Function returns the value 0


      - Scenario 2: ``GetSize()`` called on a file with initial content

      The intention of this test is to verify that ``GetSize()`` returns the size occupied by the initial content if
      called on a file with some initial content.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File3" in read-write mode

           **Description**

              Call ``fs1->OpenFileReadWrite(File3)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call GetSize()

           **Description**

              Call ``GetSize()``

           **Expected Result**

              Function returns the value 10


      - Scenario 3: ``GetSize()`` called on a file before and after writing data to it, without syncing

      The intention of this test is to verify that ``GetSize()`` returns the size occupied by the initial content if
      no new data has been written to the file, and the size occupied by the initial content plus the size of the
      newly written data if new data has been written to the file, even if the file buffer has not been flushed.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File3" in read-write mode with append mode

           **Description**

              Call ``fs1->OpenFileReadWrite(File3, OpenMode::kAppend)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call GetSize()

           **Description**

              Call ``GetSize()``

           **Expected Result**

              Function returns the value 10

        #. Call WriteText

           **Description**

              Call ``WriteText("somecontent")``

           **Expected Result**

              Function is successful

        #. Call GetSize()

           **Description**

              Call ``GetSize()``

           **Expected Result**

              Function returns the value 21


      - Scenario 4: ``GetSize()`` called on a file before and after writing data to it, after syncing

      The intention of this test is to verify that ``GetSize()`` returns the size occupied by the initial content if
      no new data has been written to the file, and the size occupied by the initial content plus the size of the
      newly written data if new data has been written and synced to the file.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File4" in read-write mode with append mode

           **Description**

              Call ``fs1->OpenFileReadWrite(File4, OpenMode::kAppend)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call GetSize()

           **Description**

              Call ``GetSize()``

           **Expected Result**

              Function returns the value 10

        #. Call WriteText

           **Description**

              Call ``WriteText("somecontent")``

           **Expected Result**

              Function is successful

        #. Call SyncToFile()

           **Description**

              Call ``SyncToFile()`` to flush the file buffer to storage

           **Expected Result**

              Function returns successfully

        #. Call GetSize()

           **Description**

              Call ``GetSize()``

           **Expected Result**

              Function returns the value 21


      - Scenario 5: ``GetSize()`` called on a file before and after a large amount of writing data to it

      The intention of this test is to verify that ``GetSize()`` returns the size occupied by the file content when
      more than a single block's worth of data has been written.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File5" in read-write mode with append mode

           **Description**

              Call ``fs1->OpenFileReadWrite(File5, OpenMode::kAppend)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call GetSize()

           **Description**

              Call ``GetSize()``

           **Expected Result**

              Function returns the value 10

        #. Call WriteText

           **Description**

              Construct a string containing 4096 characters
              Call ``WriteText([string])``

           **Expected Result**

              Function is successful

        #. Call SyncToFile()

           **Description**

              Call ``SyncToFile()`` to flush the file buffer to storage

           **Expected Result**

              Function returns successfully

        #. Call GetSize()

           **Description**

              Call ``GetSize()``

           **Expected Result**

              Function returns the value 4106


      - Scenario 6: ``GetSize()`` called on a file before and after moving position in the file

      The intention of this test is to verify that ``GetSize()`` returns the size occupied by the file regardless of
      the current position of the cursor.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File6" in read-write mode

           **Description**

              Call ``fs1->OpenFileReadWrite(File6)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call GetSize()

           **Description**

              Call ``GetSize()``

           **Expected Result**

              Function returns the value 10

        #. Move the cursor position to the end

           **Description**

              Call ``MovePosition(ara::per::Origin::kEnd, 0)``

           **Expected Result**

              Function is successful

        #. Call GetSize()

           **Description**

              Call ``GetSize()``

           **Expected Result**

              Function returns the value 10

      - Scenario 7: ``GetSize()`` called on a file after writing over existing data

      The intention of this test is to verify that ``GetSize()`` doesn't return the size of the newly written data
      if it does not exceed the size of the existing data, when the data was written over existing data.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File7" in read-write mode

           **Description**

              Call ``fs1->OpenFileReadWrite(File7)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteText() with data shorter than the initial content

           **Description**

              Call ``WriteText("newdata")``

           **Expected Result**

              Function is successful

        #. Call GetSize()

           **Description**

              Call ``GetSize()``

           **Expected Result**

              Function returns the value 10


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtGetSize`` and execute ``BtGetSize``

         **Expected Result**

            - Output: ``Execution of the binary './BtGetSize' with filter '*' was successful``
            - File ``BtGetSize.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetSize_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 7 tests.``
