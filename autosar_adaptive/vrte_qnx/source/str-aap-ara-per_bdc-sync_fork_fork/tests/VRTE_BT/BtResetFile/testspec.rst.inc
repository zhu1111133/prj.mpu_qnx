.. test_spec:: BtResetFile
   :id: TS_BINARY_RESET_FILE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00338, SWS_PER_00479, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01149,
           PER_TPS_MANI_01142, PER_TPS_MANI_01205, PER_TPS_MANI_01321, PER_TPS_MANI_01322, PER_TPS_MANI_01139, PER_TPS_MANI_01140
   :satisfied_by: TR_BINARY_RESET_FILE_S1_TO_S6, TR_BINARY_RESET_FILE_S7, TR_BINARY_RESET_FILE_S8,
                  TR_BINARY_RESET_FILE_S9
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if ``ResetFile()`` correctly resets the data of a file to its initial state defined in the manifest.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``ResetFile()`` is called on files that has initial content and their updateStrategy is not DELETE
      - Scenario 2: ``ResetFile()`` is called on a file that has no initial content and its updateStrategy is DELETE
      - Scenario 3: ``ResetFile()`` is called on a already opened file
      - Scenario 4: ``ResetFile()`` is called on a file with no InitialContent
      - Scenario 5: ``ResetFile()`` is called on a file with initial content defined in manifest but not present in storage
      - Scenario 6: ``ResetFile()`` is called on a file that has initial content and its updateStrategy is OVERWRITE, in a read-only file storage
      - Scenario 7: ``ResetFile()`` is called on a file whose crc file was deleted
      - Scenario 8: ``ResetFile()`` is called on a file whose file directory was deleted
      - Scenario 9: ``ResetFile()`` is called on a file whose user_data directory was deleted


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

                   Port type: Read-write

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

                - Name: FileStorage2

                   Path: ``/opt/vrte/apps/BtResetFile/var/fs2``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   ========  ==============================================  ==============
                   Filename  Initial content                                 UpdateStrategy
                   ========  ==============================================  ==============
                   File1                                                     OVERWRITE
                   ========  ==============================================  ==============

                - Name: FileStorage3

                   Path: ``/opt/vrte/apps/BtResetFile/var/fs3``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

                   Redundancy: REDUNDANT

                   RedundancyHandling: CHECKSUM_CRC

                   CRC: ETHERNET(32)

                   ========  ==============================================  ==============
                   Filename  Initial content                                 UpdateStrategy
                   ========  ==============================================  ==============
                   File1     /opt/vrte/apps/BtResetFile/per/initFiles/init1  KEEP_EXISTING
                   File2     /opt/vrte/apps/BtResetFile/per/initFiles/init2  KEEP_EXISTING
                   ========  ==============================================  ==============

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

              Create the required instance specifiers with the following functions:

              -  ``insFs1 = InstanceSpecifier::Create("FileStorage1")``
              -  ``insFs2 = InstanceSpecifier::Create("FileStorage2")``
              -  ``insFs3 = InstanceSpecifier::Create("FileStorage3")``

           **Expected Result**

              Functions are successful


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


      - Scenario 2: ``ResetFile()`` is called on a modified file that has no initial content and its updateStrategy is DELETE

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

              Update the content of the file using ara::per stream operators:

              - "File3": ``Random Data for File3!``

           **Expected Result**

              Operation is successful

        #. Check that the data was stored

           **Description**

              Read the file with non-ara::per functionality and compare the value with the modified content:

              - "File3": ``/opt/vrte/apps/BtResetFile/var/fs1/user_data/File3/master``

           **Expected Result**

              The following file with the given content exist:

              - "File3": ``Random Data for File3!``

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


      - Scenario 6: ``ResetFile()`` is called on a file that has initial content and its updateStrategy is OVERWRITE, in a read-only file storage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage (Install manifest)

           **Description**

              Call ``OpenFileStorage(insFs2)``

           **Expected Result**

              Function is successful

        #. Write data to "File1"

           **Description**

              Update the content of the file using non-ara::per functionality:

              - "File1": ``Random Data for File1!``

           **Expected Result**

              Operation is successful

        #. Check that the data was stored

           **Description**

              Read the file with non-ara::per functionality and compare the value with the modified content:

              - "File1": ``/opt/vrte/apps/BtResetFile/var/fs2/user_data/File1/master``

           **Expected Result**

              The following file with the given content exist:

              - "File1": ``Random Data for File1!``

        #. Call ResetFile

           **Description**

              Call ``ResetFile("File1"))``

           **Expected Result**

              Function is successful

        #. Check the content

           **Description**

              Read the file with non-ara::per functionality and compare the value with the initial content:

              - "File1": ``/opt/vrte/apps/BtResetFile/var/fs2/user_data/File1/master``

           **Expected Result**

              The following file with the given content exist:

              - "File1": ``Initial content in file1``

      - Scenario 7: ``ResetFile()`` is called on a file whose crc file was deleted
 
        The intention of this test is to confirm that if a file's crc file is deleted, ``ResetFile()`` still
        successfully resets the file to initial content.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage3 to install the storage

           **Description**

              Call ``OpenFileStorage(insFs3)``

           **Expected Result**

              Function is successful

        #. Delete the crc file from the storage using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtResetFile/var/fs3/user_data/File1/crc" file using a non-ara::per function

           **Expected Result**

              The file was removed from the filesystem.

        #. Call ``ResetFile()``

           **Description**

              Call ``ResetFile("File1")``

           **Expected Result**

              Function is successful and the file's contents match the initial content.


      - Scenario 8: ``ResetFile()`` is called on a file whose file directory was deleted
   
        The intention of this test is to confirm that if a file's directory is deleted, ``ResetFile()`` still
        successfully resets the file to initial content.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage3 to install the storage

           **Description**

              Call ``OpenFileStorage(insFs3)``

           **Expected Result**

              Function is successful

        #. Delete the file's directory from the storage using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtResetFile/var/fs3/user_data/File1" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call ``ResetFile()``

           **Description**

              Call ``ResetFile("File1")``

           **Expected Result**

              Function is successful and the file's contents match the initial content.

      - Scenario 9: ``ResetFile()`` is called on a file whose user_data directory was deleted
 
        The intention of this test is to confirm that if a file's user_data directory is deleted, ``ResetFile()`` still
        successfully resets the file to initial content.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage3 to install the storage

           **Description**

              Call ``OpenFileStorage(insFs3)``

           **Expected Result**

              Function is successful

        #. Delete user_data directory from the storage using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtResetFile/var/fs3/user_data/" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call ``ResetFile()``

           **Description**

              Call ``ResetFile("File1")``

           **Expected Result**

              Function is successful and the file's contents match the initial content.

   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtResetFile`` and execute ``run.sh``

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtResetFile' with filter 'BtResetFile.*' was successful
                 Execution of the binary 'BtResetFile' with filter 'BtResetFileIsolated.*S7_' was successful
                 Execution of the binary 'BtResetFile' with filter 'BtResetFileIsolated.*S8_' was successful
                 Execution of the binary 'BtResetFile' with filter 'BtResetFileIsolated.*S9_' was successful
                 Execution of the binary 'BtResetFile' with filter 'BtResetFileIsolated.*S10_' was successful

            - File ``BtResetFile_S1_to_S6.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetFile_S7.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetFile_S8.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetFile_S9.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)


            - File ``BtResetFile_S1_to_S6_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 6 tests.``
            - File ``BtResetFile_S7_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtResetFile_S8_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtResetFile_S9_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
