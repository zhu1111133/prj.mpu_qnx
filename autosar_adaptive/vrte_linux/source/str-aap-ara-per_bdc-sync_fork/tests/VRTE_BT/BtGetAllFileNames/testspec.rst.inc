.. test_spec:: BtGetAllFileNames
   :id: TS_BINARY_GET_ALL_FILE_NAMES
   :status: accepted
   :tests: SWS_PER_00110, SWS_PER_00509, SB_LIB_RB_PER, TPS_MANI_01000, TPS_MANI_01019, TPS_MANI_01020, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_GET_ALL_FILE_NAMES

   **Test Design**

      This test verifies that the ``GetAllFileNames()`` function behaves as expected.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``GetAllFileNames()`` called on an empty FileStorage
      - Scenario 2: ``GetAllFileNames()`` called on a FileStorage with one file
      - Scenario 3: ``GetAllFileNames()`` called on a FileStorage with multiple files
      - Scenario 4: ``GetAllFileNames()`` called on a FileStorage with multiple files, after deleting some of them
      - Scenario 5: ``GetAllFileNames()`` called on a FileStorage with multiple files, after creating more post-installation
      - Scenario 6: ``GetAllFileNames()`` called on a FileStorage after replacing the storage directory with a regular file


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

                   Path: ``/opt/vrte/apps/BtGetAllFileNames/var/fs1``

                   This FileStorage contains no files in it.

                - Name: FileStorage2

                   Path: ``/opt/vrte/apps/BtGetAllFileNames/var/fs2``

                   This FileStorage contains one file called "File1"

                   Note that the content of the files does not particularly matter as none of the test scenarios read the contents of any of the files.

                - Name: FileStorage3

                   Path: ``/opt/vrte/apps/BtGetAllFileNames/var/fs3``

                   This FileStorage contains three files called "File1", "File2" and "File3"

                   Note that the content of the files does not particularly matter as none of the test scenarios read the contents of any of the files.

                - Name: FileStorage4

                   Path: ``/opt/vrte/apps/BtGetAllFileNames/var/fs4``

                   This FileStorage contains four files called "File1", "File2", "File3" and "File4"

                   Note that the content of the files does not particularly matter as none of the test scenarios read the contents of any of the files.

                - Name: FileStorage5

                   Path: ``/opt/vrte/apps/BtGetAllFileNames/var/fs5``

                   This FileStorage contains two files called "File1" and "File2"

                   Note that the content of the files does not particularly matter as none of the test scenarios read the contents of any of the files.

                - Name: FileStorage5

                   Path: ``/opt/vrte/apps/BtGetAllFileNames/var/fs6``

                   This FileStorage contains a single file called "File1"

                   Note that the content of the files does not particularly matter as none of the test scenarios read the contents of any of the files.


           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtGetAllFileNames/var``

           **Expected Result**

              No data is stored for the application

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful


      - Scenario 1: ``GetAllFileNames()`` called on an empty FileStorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              -  ``insFs = InstanceSpecifier::Create("FileStorage1")``

           **Expected Result**

              Function is successful

        #. Open FileStorage1 (Install manifest)

           **Description**

              Open the FileStorage with the following function:

              ``fs = OpenFileStorage(insFs)``

           **Expected Result**

              Function is successful

        #. Call GetAllFileNames

           **Description**

              Call ``fs->GetAllFileNames()``

           **Expected Result**

              Function returns an empty ``ara::core::Vector<ara::core::String>``


      - Scenario 2: ``GetAllFileNames()`` called on a FileStorage with one file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              -  ``insFs = InstanceSpecifier::Create("FileStorage2")``

           **Expected Result**

              Function is successful

        #. Open FileStorage2 (Install manifest)

           **Description**

              Open the FileStorage with the following function:

              ``fs = OpenFileStorage(insFs)``

           **Expected Result**

              Function is successful

        #. Call GetAllFileNames

           **Description**

              Call ``fs->GetAllFileNames()``

           **Expected Result**

              Function returns a ``ara::core::Vector<ara::core::String>`` with the following strings:
              - "File1"


      - Scenario 3: ``GetAllFileNames()`` called on a FileStorage with multiple files

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              -  ``insFs = InstanceSpecifier::Create("FileStorage3")``

           **Expected Result**

              Function is successful

        #. Open FileStorage3 (Install manifest)

           **Description**

              Open the FileStorage with the following function:

              ``fs = OpenFileStorage(insFs)``

           **Expected Result**

              Function is successful

        #. Call GetAllFileNames

           **Description**

              Call ``fs->GetAllFileNames()``

           **Expected Result**

              Function returns a ``ara::core::Vector<ara::core::String>`` with the following strings:
              - "File1"
              - "File2"
              - "File3"


      - Scenario 4: ``GetAllFileNames()`` called on a FileStorage with multiple files, after deleting some of them

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              -  ``insFs = InstanceSpecifier::Create("FileStorage4")``

           **Expected Result**

              Function is successful

        #. Open FileStorage4 (Install manifest)

           **Description**

              Open the FileStorage with the following function:

              ``fs = OpenFileStorage(insFs)``

           **Expected Result**

              Function is successful

        #. Delete files "File2" and "File4"

           **Description**

              Delete the files with the following functions:

              ``fs->DeleteFile("File2")``
              ``fs->DeleteFile("File4")``

           **Expected Result**

              Functions are successful

        #. Call GetAllFileNames

           **Description**

              Call ``fs->GetAllFileNames()``

           **Expected Result**

              Function returns a ``ara::core::Vector<ara::core::String>`` with the following strings:
              - "File1"
              - "File3"


      - Scenario 5: ``GetAllFileNames()`` called on a FileStorage with multiple files, after creating more post-installation

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              -  ``insFs = InstanceSpecifier::Create("FileStorage5")``

           **Expected Result**

              Function is successful

        #. Open FileStorage5 (Install manifest)

           **Description**

              Open the FileStorage with the following function:

              ``fs = OpenFileStorage(insFs)``

           **Expected Result**

              Function is successful

        #. Create files "File3" and "File4"

           **Description**

              Delete the files with the following functions:

              ``fs->OpenFileWriteOnly("File3")``
              ``fs->OpenFileWriteOnly("File4")``

           **Expected Result**

              Functions are successful

        #. Call GetAllFileNames

           **Description**

              Call ``fs->GetAllFileNames()``

           **Expected Result**

              Function returns a ``ara::core::Vector<ara::core::String>`` with the following strings:
              - "File1"
              - "File2"
              - "File3"
              - "File4"


      - Scenario 6: ``GetAllFileNames()`` called on a FileStorage after replacing the storage directory with a regular file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              -  ``insFs = InstanceSpecifier::Create("FileStorage6")``

           **Expected Result**

              Function is successful

        #. Open FileStorage6 (Install manifest)

           **Description**

              Open the FileStorage with the following function:

              ``fs = OpenFileStorage(insFs)``

           **Expected Result**

              Function is successful

        #. Delete the storage directory and replace it with a regular file

           **Description**

              Replace the directory where the storage is located on the filesystem with a regular file using non-ara::per functionality

           **Expected Result**

              The path to FileStorage6 points to a regular file, not a directory

        #. Call GetAllFileNames

           **Description**

              Call ``fs->GetAllFileNames()``

           **Expected Result**

              Function returns the error ``PerErrc::kPhysicalStorageFailure``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtGetAllFileNames`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtGetAllFileNames' with filter '*' was successful``
            - File ``BtGetAllFileNames.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetAllFileNames_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 6 tests.``
