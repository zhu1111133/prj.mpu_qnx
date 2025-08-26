.. test_spec:: BtResetFile
   :id: TS_BINARY_RESET_FILE
   :status: accepted
   :tests: SWS_PER_00338, SWS_PER_00479, SB_LIB_RB_PER,
           TPS_MANI_01000, TPS_MANI_01020, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_RESET_FILE_S1_TO_S5, TR_BINARY_RESET_FILE_S6, TR_BINARY_RESET_FILE_S7,
                  TR_BINARY_RESET_FILE_S8

   **Test Design**

      This test checks if ``ResetFile()`` correctly resets the data of a file to its initial state defined in the manifest.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``ResetFile()`` is called on files that has initial content and their updateStrategy is not DELETE
      - Scenario 2: ``ResetFile()`` is called on a file that has initial content and its updateStrategy is DELETE
      - Scenario 3: ``ResetFile()`` is called on a already opened file
      - Scenario 4: ``ResetFile()`` is called on a file with no InitialContent
      - Scenario 5: ``ResetFile()`` is called on a file with initial content defined in manifest but not present in storage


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

                   Path: ``/opt/vrte/apps/BtResetFile/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   ========  ==============================================  ==============
                   Filename  Initial content                                 UpdateStrategy
                   ========  ==============================================  ==============
                   File1     /opt/vrte/apps/BtResetFile/per/initFiles/init1  OVERWRITE
                   File2     /opt/vrte/apps/BtResetFile/per/initFiles/init2  KEEP_EXISTING
                   File3                                                     DELETE
                   ========  ==============================================  ==============

                   The initial content of the files "init1" and "init2" shall be
                   ``Initial content in file<N>`` (<N> is the number of the file), except for File3
                   which shall have no initial content.

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtResetFile/var``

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


      - Scenario 1: ``ResetFile()`` is called on modified files that have initial content and their updateStrategy is not DELETE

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


        #. Write data to "File1" and "File2"

           **Description**

              Update the content of the files using ara::per stream operators:

              - "File1": ``Random Data for File1!``
              - "File2": ``Random Data for File2!``

           **Expected Result**

              All operations are successful and the files exist with the expected content


        #. Call ResetFile

           **Description**

              Call ``ResetFile("File1"))``

              Call ``ResetFile("File2"))``

           **Expected Result**

              Function calls are successful


        #. Check the content

           **Description**

              Read the file with non-ara::per functionality and compare the values with the initial content:

              - "File1": ``/opt/vrte/apps/BtResetFile/var/fs1/user_data/File1/master``
              - "File2": ``/opt/vrte/apps/BtResetFile/var/fs1/user_data/File2/master``

           **Expected Result**

              The following files with the given content exist:

              - "File1": ``Initial content in file1``
              - "File2": ``Initial content in file2``


      - Scenario 2: ``ResetFile()`` is called on a modified file that has initial content and its updateStrategy is DELETE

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


        #. Write Data to "File3"

           **Description**

              Update the content of the files using ara::per stream operators:

              - "File4": ``Random Data for File3!``
              - "File2": ``Random Data for File2!``

           **Expected Result**

              All operations are successful and the files exist with the expected content


        #. Call ResetFile

           **Description**

              Call ``ResetFile("File3")``

           **Expected Result**

              Function is successful


        #. Check if "File3" is deleted

           **Description**

              Check whether "File3" is deleted

           **Expected Result**

              File is deleted


      - Scenario 3: ``ResetFile()`` is called on a already opened file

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


        #. Open a file

           **Description**

              Call ``OpenFileReadWrite("File1")``

           **Expected Result**

              Function is successful


        #. Call ResetFile

           **Description**

              Call ``ResetFile("File1")``

           **Expected Result**

              Function returns error ``kResourceBusy``


      - Scenario 4: ``ResetFile()`` is called on a file with no InitialContent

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


        #. Open File

           **Description**

              Call ``OpenFileReadWrite("File4")``

           **Expected Result**

              Function is successful


        #. Write data to file

           **Description**

              Write ``Random Data for File!`` into the "File4" using ara::per stream operators

           **Expected Result**

              Content of "File4" is ``Random Data for File!``


        #. Call ResetFile

           **Description**

              Call ``ResetFile("File4")``

           **Expected Result**

              Function returns error ``kInitValueNotAvailable``


      - Scenario 5: ``ResetFile()`` is called on a file with initial content defined in manifest but not present in storage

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


        #. Open File

           **Description**

              Call ``OpenFileReadWrite("File2")``

           **Expected Result**

              Function is successful


        #. Write data to file

           **Description**

              Write ``Random Data for File2!`` into the "File2" using ara::per stream operators

           **Expected Result**

              Content of "File2" is ``Random Data for File2!``


        #. Delete initFile "init2"

           **Description**

              Delete ``/opt/vrte/apps/BtResetFile/per/initFiles/init2``

           **Expected Result**

              "init2" is deleted


        #. Call ResetFile

           **Description**

              Call ``ResetFile("File2")``

           **Expected Result**

              Function returns error ``kFileNotFound``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtResetFile`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtResetFile' with filter '*' was successful``
            - File ``BtResetFile.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetFile_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 5 tests.``
