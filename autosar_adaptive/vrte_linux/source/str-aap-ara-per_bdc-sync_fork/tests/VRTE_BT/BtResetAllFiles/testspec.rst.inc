.. test_spec:: BtResetAllFiles
   :id: TS_BINARY_RESET_ALL_FILES
   :status: accepted
   :tests: SWS_PER_00336, SWS_PER_00478, SB_LIB_RB_PER,
           TPS_MANI_01000, TPS_MANI_01020, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_RESET_ALL_FILES_S1_TO_S4, TR_BINARY_RESET_ALL_FILES_S5, TR_BINARY_RESET_ALL_FILES_S6,
                  TR_BINARY_RESET_ALL_FILES_S7, TR_BINARY_RESET_ALL_FILES_S8, TR_BINARY_RESET_ALL_FILES_S9,
                  TR_BINARY_RESET_ALL_FILES_S10

   **Test Design**

      This test checks if ``ResetAllFiles()`` correctly resets a FileStorage to its initial state containing only files defined in the manifest with their initial data.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``ResetAllFiles()`` is called on a FileStorage that is unknown
      - Scenario 2: ``ResetAllFiles()`` is called on an empty FileStorage
      - Scenario 3: ``ResetAllFiles()`` is called while FileStorage is in use
      - Scenario 4: ``ResetAllFiles()`` is called on a modified FileStorage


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

                   Path: ``/opt/vrte/apps/BtResetAllFiles/per/initFiles``

                   UpdateStrategy: KEEP_EXISTING

                   ========  ==================================================  ==============
                   Filename  Initial content                                     UpdateStrategy
                   ========  ==================================================  ==============
                   File1     /opt/vrte/apps/BtResetAllFiles/per/initFiles/init1
                   File2     /opt/vrte/apps/BtResetAllFiles/per/initFiles/init2  KEEP_EXISTING
                   File3     /opt/vrte/apps/BtResetAllFiles/per/initFiles/init3  OVERWRITE
                   File4                                                         DELETE
                   ========  ==================================================  ==============

                   The initial content of the files "init<N>" shall be
                   ``Initial content in File<N>`` (<N> is the number of the file), except for File4
                   which shall not have any initial content.

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtResetAllFiles/var``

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

              - ``insFs1 = InstanceSpecifier::Create(insFs1)``
              - ``insFsUnknown = InstanceSpecifier::Create("unknown_fs")``

           **Expected Result**

              Functions are successful


      - Scenario 1: ``ResetAllFiles()`` is called on a FileStorage that is unknown

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Call ResetAllFiles on an unknown FileStorage

           **Description**

              Call ``ResetAllFiles(insFsUnknown)``

           **Expected Result**

              Function returns error ``kStorageNotFoundError``


      - Scenario 2: ``ResetAllFiles()`` is called on an empty FileStorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Check that FileStorage1 is not installed already

           .. note::
              The Prepare Stage does not install the manifest, thus nothing is installed at this point!

           **Description**

              Folder ``/opt/vrte/apps/BtResetAllFiles/var/fs1`` shall not exist

           **Expected Result**

              Folder does not exist


        #. Call ResetAllFiles on an empty FileStorage

           **Description**

              Call ``ResetAllFiles(insFs1)``

           **Expected Result**

              Function returns ok and the FileStorage was initialized


        #. Check the content of the files

           **Description**

              Read the file with non-ara::per functionality and compare the values with the initial content:

              - "File1": ``/opt/vrte/apps/BtResetAllFiles/var/fs1/user_data/File1/master``
              - "File2": ``/opt/vrte/apps/BtResetAllFiles/var/fs1/user_data/File2/master``
              - "File3": ``/opt/vrte/apps/BtResetAllFiles/var/fs1/user_data/File3/master``

           **Expected Result**

              The following files with the given content exist:

              - "File1": ``Initial content in file1``
              - "File2": ``Initial content in file2``
              - "File3": ``Initial content in file3``

              "File4" does not exist (Update strategy is DELETE)


      - Scenario 3: ``ResetAllFiles()`` is called while FileStorage is in use

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FileStorage (Install manifest)

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Call ResetAllFiles

           **Description**

              Call ``ResetAllFiles(insFs1)``

           **Expected Result**

              Function returns error ``kResourceBusy``


      - Scenario 4: ``ResetAllFiles()`` is called on a modified FileStorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FileStorage (Install manifest)

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Modify files and content

           **Description**

              Update the content of the files using ara::per stream operators:

              - "File1": ``This is the modified content for File1``
              - "File2": ``This is the modified content for File2``

              Create the files with content using ara::per stream operators:

              - "File10": ``This is a new file``
              - "File11": ``This is another new file``

              Delete the file using ``fs->DeleteFile()``:

              - "File3"

           **Expected Result**

              All operations are successful and the files exist with the expected content


        #. Call ResetAllFiles

           **Description**

              Call ``ResetAllFiles(insFs1)``

           **Expected Result**

              Function is successful and the FileStorage was initialized

        #. Check the content of the files

           **Description**

              Read the file with non-ara::per functionality and compare the values with the initial content:

              - "File1": ``/opt/vrte/apps/BtResetAllFiles/var/fs1/user_data/File1/master``
              - "File2": ``/opt/vrte/apps/BtResetAllFiles/var/fs1/user_data/File2/master``
              - "File3": ``/opt/vrte/apps/BtResetAllFiles/var/fs1/user_data/File3/master``

           **Expected Result**

              The following files with the given content exist:

              - "File1": ``Initial content in file1``
              - "File2": ``Initial content in file2``
              - "File3": ``Initial content in file3``

              "File10" and "File11" have been deleted

   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtResetAllFiles`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtResetAllFiles' with filter '*' was successful``
            - File ``BtResetAllFiles.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetAllFiles_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 4 tests.``
