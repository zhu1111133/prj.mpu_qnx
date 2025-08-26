.. test_spec:: BtWriteBinary
   :id: TS_BINARY_WRITE_BINARY
   :status: accepted
   :tests: SWS_PER_00122, SWS_PER_00423, SWS_PER_00531, SB_LIB_RB_PER,
           TPS_MANI_01000, TPS_MANI_01020, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_WRITE_BINARY

   **Test Design**

      This test verifies that the ``WriteBinary()`` function behaves as expected.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``WriteBinary()`` called on an empty file
      - Scenario 2: ``WriteBinary()`` called on file with pre-existing content
      - Scenario 3: ``WriteBinary()`` called when there is no more storage space
      - Scenario 4: ``WriteBinary()`` called, then ``SyncToFile()`` is called to flush the file content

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

                   ========  ================================================  ===============
                   Filename  Initial content file path                         Initial content
                   ========  ================================================  ===============
                   File1     /opt/vrte/apps/BtWriteBinary/per/initFiles/init1
                   File2     /opt/vrte/apps/BtWriteBinary/per/initFiles/init2  0123456789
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

              Call ``WriteBinary("Some text to write")``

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

              Call ``WriteBinary("Test content")``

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

        #. Open "File2" for read and write

           **Description**

              Call ``fs1->OpenFileReadWrite(File2)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call WriteBinary with too large input

           **Description**

              Call ``WriteBinary([content])``

              The content to be written shall exceed the maximum allowed size of the FS.

           **Expected Result**

              Function returns error ``kOutOfStorageSpace``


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

              Call ``WriteBinary("Content for test file")``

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


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtWriteBinary`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtWriteBinary' with filter '*' was successful``
            - File ``BtWriteBinary.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtWriteBinary_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 4 tests.``
