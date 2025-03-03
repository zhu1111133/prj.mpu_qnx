.. test_spec:: BtDeleteFile
   :id: TS_BINARY_DELETE_FILE
   :status: accepted
   :tests: SWS_PER_00111, SWS_PER_00510, SWS_PER_00511, SB_LIB_RB_PER, TPS_MANI_01000, TPS_MANI_01019, TPS_MANI_01020, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_DELETE_FILE

   **Test Design**

      This test verifies that the ``DeleteFile()`` function behaves as expected.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``DeleteFile()`` called on an empty file
      - Scenario 2: ``DeleteFile()`` called on a large file
      - Scenario 3: ``DeleteFile()`` called on a file that is open
      - Scenario 4: ``DeleteFile()`` called on a file that does not exist in the FS
      - Scenario 5: ``DeleteFile()`` called on a file in a read-only FS

      The content of the files to be deleted shall not be written using ara::per functionality to test the functions under test in isolation from other functionality.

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

                   Path: ``/opt/vrte/apps/BtDeleteFile/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

                   ========  ===============================================  ===================
                   Filename  Initial content file path                        Initial content
                   ========  ===============================================  ===================
                   File1     /opt/vrte/apps/BtDeleteFile/per/initFiles/init1
                   File2     /opt/vrte/apps/BtDeleteFile/per/initFiles/init2  [1024 random bytes]
                   File3     /opt/vrte/apps/BtDeleteFile/per/initFiles/init3  0123456789
                   ========  ===============================================  ===================

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.

                   Note that the content of the files does not particularly matter as none of the test scenarios read the contents of any of the files.

                - Name: FileStorage2

                   Path: ``/opt/vrte/apps/BtDeleteFile/var/fs2``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   ========  ===============================================  ================
                   Filename  Initial content file path                        Initial content
                   ========  ===============================================  ================
                   File4     /opt/vrte/apps/BtDeleteFile/per/initFiles/init4  Some content
                   ========  ===============================================  ================

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.

                   Note that the content of the files does not particularly matter as none of the test scenarios read the contents of any of the files.

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtDeleteFile/var``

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


      - Scenario 1: ``DeleteFile()`` called on an empty file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call DeleteFile on "File1" in "FileStorage1"

           **Description**

              Call ``DeleteFile("File1")``

           **Expected Result**

              Function returns successfully

        #. Check that "File1" has been deleted

           **Description**

              Confirm that "File1" no longer exists on the FS using a non-ara::per function

           **Expected Result**

              Function returns successfully


      - Scenario 2: ``DeleteFile()`` called on a large file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call DeleteFile on "File2" in "FileStorage1"

           **Description**

              Call ``DeleteFile("File2")``

           **Expected Result**

              Function returns successfully

        #. Check that "File2" has been deleted

           **Description**

              Confirm that "File2" no longer exists on the FS using a non-ara::per function

           **Expected Result**

              Function returns successfully


      - Scenario 3: ``DeleteFile()`` called on a file that is open

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File3"

           **Description**

              Call ``OpenFileReadOnly(File3)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

        #. Call DeleteFile on "File3" in "FileStorage1"

           **Description**

              Call ``DeleteFile("File3")``

           **Expected Result**

              Function returns error ``kResourceBusy``

        #. Check that "File3" has not been deleted

           **Description**

              Confirm that "File3" still exists on the FS using a non-ara::per function

           **Expected Result**

              Function returns successfully


      - Scenario 4: ``DeleteFile()`` called on a file that does not exist in the FS

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call DeleteFile on "FileX" in "FileStorage1"

           **Description**

              Call ``DeleteFile("FileX")``

           **Expected Result**

              Function returns error ``kFileNotFound``


      - Scenario 5: ``DeleteFile()`` called on a file in a read-only FS

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call DeleteFile on "File4" in "FileStorage2"

           **Description**

              Call ``DeleteFile("File4")``

           **Expected Result**

              Function returns error ``kIllegalWriteAccess``

        #. Check that "File4" has not been deleted

           **Description**

              Confirm that "File4" still exists on the FS using a non-ara::per function

           **Expected Result**

              Function returns successfully


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtDeleteFile`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtDeleteFile' with filter '*' was successful``
            - File ``BtDeleteFile.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtDeleteFile_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 5 tests.``
