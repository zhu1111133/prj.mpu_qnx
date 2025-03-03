.. test_spec:: BtResetAllFiles
   :id: TS_BINARY_RESET_ALL_FILES
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00336, SWS_PER_00478, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01149,
           PER_TPS_MANI_01142, PER_TPS_MANI_01205, PER_TPS_MANI_01321, PER_TPS_MANI_01322, PER_TPS_MANI_01139, PER_TPS_MANI_01140
   :satisfied_by: TR_BINARY_RESET_ALL_FILES_S1_TO_S5, TR_BINARY_RESET_ALL_FILES_S6, TR_BINARY_RESET_ALL_FILES_S7,
                  TR_BINARY_RESET_ALL_FILES_S8, TR_BINARY_RESET_ALL_FILES_S9, TR_BINARY_RESET_ALL_FILES_S10,
                  TR_BINARY_RESET_ALL_FILES_S11
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if ``ResetAllFiles()`` correctly resets a FileStorage to its initial state containing only files defined in the manifest with their initial data.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``ResetAllFiles()`` is called on a FileStorage that is unknown
      - Scenario 2: ``ResetAllFiles()`` is called on an empty FileStorage
      - Scenario 3: ``ResetAllFiles()`` is called while FileStorage is in use
      - Scenario 4: ``ResetAllFiles()`` is called on a modified FileStorage
      - Scenario 5: ``ResetAllFiles()`` is called on a modified FileStorage which is read-only
      - Scenario 6: ``ResetAllFiles()`` is called on a FileStorage where the crc files have been removed before opening the storage
      - Scenario 7: ``ResetAllFiles()`` is called on a FileStorage where the crc files have been removed after opening the storage
      - Scenario 8: ``ResetAllFiles()`` is called on a FileStorage where the file directories have been removed before opening the storage
      - Scenario 9: ``ResetAllFiles()`` is called on a FileStorage where the file directories have been removed after opening the storage
      - Scenario 10: ``ResetAllFiles()`` is called on a FileStorage where the user_data directory has been removed before opening the storage
      - Scenario 11: ``ResetAllFiles()`` is called on a FileStorage where the user_data directory has been removed after opening the storage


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

                   Path: ``/opt/vrte/apps/BtResetAllFiles/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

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

                - Name: FileStorage2

                   Path: ``/opt/vrte/apps/BtResetAllFiles/var/fs2``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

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

                - Name: FileStorage3

                   Path: ``/opt/vrte/apps/BtResetAllFiles/var/fs3``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   Redundancy: REDUNDANT

                   RedundancyHandling: M_OUT_OF_N & CHECKSUM_CRC

                   M/N: 2/3

                   CRC: ETHERNET(32)

                   ========  ==================================================  ==============
                   Filename  Initial content                                     UpdateStrategy
                   ========  ==================================================  ==============
                   File1     /opt/vrte/apps/BtResetAllFiles/per/initFiles/init1
                   File2     /opt/vrte/apps/BtResetAllFiles/per/initFiles/init2  KEEP_EXISTING
                   ========  ==================================================  ==============

                   The initial content of the files "init<N>" shall be
                   ``Initial content in File<N>`` (<N> is the number of the file).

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

      - Scenario 5: ``ResetAllFiles()`` is called on a modified FileStorage which is read-only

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


        #. Modify files and content

           **Description**

              Update the content of the files using Filesystem::WriteToFile function:

              - "File1": ``This is the modified content for File1``
              - "File2": ``This is the modified content for File2``

              Delete the file using Filesystem::DeleteFolder function:

              - "File3"

           **Expected Result**

              All operations are successful and the files exist with the expected content


        #. Call ResetAllFiles

           **Description**

              Call ``ResetAllFiles(insFs2)``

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

              "File4" doesn't exist


      - Scenario 6: ``ResetAllFiles()`` is called on a FileStorage where the crc files have been removed before opening the storage

        The intention of this test is to confirm that if a previously installed storage's files' crc files are deleted,
        ``ResetAllFiles()`` succeeds and resets the files back to the initial content.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage3 to install it

           **Description**

              Call ``OpenFileStorage(insFs3)``

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1": "Initial content in file1"
              - "File2": "Initial content in file2"

        #. Close the application and start it again

           **Description**

              Exit the application and start the application again

           **Expected Result**

              Application is running again

        #. Delete the crc files from the filesystem using a non-ara::per function

           **Description**

              Remove the following files using a non-ara::per function
              - "/opt/vrte/apps/BtResetAllFiles/var/fs3/user_data/File1/crc"
              - "/opt/vrte/apps/BtResetAllFiles/var/fs3/user_data/File2/crc"

           **Expected Result**

              The files were removed from the filesystem.

        #. Call ResetAllFiles

           **Description**

              Call ``ResetAllFiles(insFs3)``

           **Expected Result**

              Function is successful

        #. Open FileStorage3 amd verify the content

           **Description**

              Call ``OpenFileReadOnly(<file>)``

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1": "Initial content in file1"
              - "File2": "Initial content in file2"


      - Scenario 7: ``ResetAllFiles()`` is called on a FileStorage where the crc files have been removed after opening the storage
   
        The intention of this test is to confirm that if a previously installed storage's files' crc files are deleted,
        ``ResetAllFiles()`` succeeds and resets the files back to the initial content.
   
        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully
   
        #. Open FileStorage3 to install it

           **Description**

              Call ``OpenFileStorage(insFs3)``
              Close the storage

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1": "Initial content in file1"
              - "File2": "Initial content in file2"

        #. Delete the crc files from the filesystem using a non-ara::per function

           **Description**

              Remove the following files using a non-ara::per function
              - "/opt/vrte/apps/BtResetAllFiles/var/fs3/user_data/File1/crc"
              - "/opt/vrte/apps/BtResetAllFiles/var/fs3/user_data/File2/crc"

           **Expected Result**

              The files were removed from the filesystem.

        #. Call ResetAllFiles

           **Description**

              Call ``ResetAllFiles(insFs3)``

           **Expected Result**

              Function is successful

        #. Open FileStorage3 amd verify the content

           **Description**

              Call ``OpenFileReadOnly(<file>)``

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1": "Initial content in file1"
              - "File2": "Initial content in file2"


      - Scenario 8: ``ResetAllFiles()`` is called on a FileStorage where the file directories have been removed before opening the storage
   
        The intention of this test is to confirm that if a previously installed storage's files' directories are deleted,
        ``ResetAllFiles()`` succeeds and resets the files back to the initial content.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage3 to install it

           **Description**

              Call ``OpenFileStorage(insFs3)``

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1": "Initial content in file1"
              - "File2": "Initial content in file2"

        #. Close the application and start it again

           **Description**

              Exit the application and start the application again

           **Expected Result**

              Application is running again

        #. Delete the file directories from the filesystem using a non-ara::per function

           **Description**

              Remove the following directories using a non-ara::per function
              - "/opt/vrte/apps/BtResetAllFiles/var/fs3/user_data/File1"
              - "/opt/vrte/apps/BtResetAllFiles/var/fs3/user_data/File2"

           **Expected Result**

              The directories were removed from the filesystem.

        #. Call ResetAllFiles

           **Description**

              Call ``ResetAllFiles(insFs3)``

           **Expected Result**

              Function is successful

        #. Open FileStorage3 amd verify the content

           **Description**

              Call ``OpenFileReadOnly(<file>)``

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1": "Initial content in file1"
              - "File2": "Initial content in file2"
   

      - Scenario 9: ``ResetAllFiles()`` is called on a FileStorage where the file directories have been removed after opening the storage

        The intention of this test is to confirm that if a previously installed storage's files' directories are deleted,
        ``ResetAllFiles()`` succeeds and resets the files back to the initial content.
   
        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully
   
        #. Open FileStorage3 to install it

           **Description**

              Call ``OpenFileStorage(insFs3)``
              Close the storage

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1": "Initial content in file1"
              - "File2": "Initial content in file2"

        #. Delete the file directories from the filesystem using a non-ara::per function

           **Description**

              Remove the following directories using a non-ara::per function
              - "/opt/vrte/apps/BtResetAllFiles/var/fs3/user_data/File1"
              - "/opt/vrte/apps/BtResetAllFiles/var/fs3/user_data/File2"

           **Expected Result**

              The file directories were removed from the filesystem.

        #. Call ResetAllFiles

           **Description**

              Call ``ResetAllFiles(insFs3)``

           **Expected Result**

              Function is successful

        #. Open FileStorage3 amd verify the content

           **Description**

              Call ``OpenFileReadOnly(<file>)``

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1": "Initial content in file1"
              - "File2": "Initial content in file2"
   

      - Scenario 10: ``ResetAllFiles()`` is called on a FileStorage where the user_data directory has been removed before opening the storage

        The intention of this test is to confirm that if a previously installed storage's user_data directory is deleted,
        ``ResetAllFiles()`` succeeds and resets the files back to the initial content.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage3 to install it

           **Description**

              Call ``OpenFileStorage(insFs3)``

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1": "Initial content in file1"
              - "File2": "Initial content in file2"

        #. Close the application and start it again

           **Description**

              Exit the application and start the application again

           **Expected Result**

              Application is running again

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the following directories using a non-ara::per function
              - "/opt/vrte/apps/BtResetAllFiles/var/fs3/user_data"

           **Expected Result**

              The directory were removed from the filesystem.

        #. Call ResetAllFiles

           **Description**

              Call ``ResetAllFiles(insFs3)``

           **Expected Result**

              Function is successful

        #. Open FileStorage3 amd verify the content

           **Description**

              Call ``OpenFileReadOnly(<file>)``

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1": "Initial content in file1"
              - "File2": "Initial content in file2"


      - Scenario 11: ``ResetAllFiles()`` is called on a FileStorage where the user_data directory has been removed after opening the storage

        The intention of this test is to confirm that if a previously installed storage's user_data directory is deleted,
        ``ResetAllFiles()`` succeeds and resets the files back to the initial content.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage3 to install it

           **Description**

              Call ``OpenFileStorage(insFs3)``
              Close the storage

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1": "Initial content in file1"
              - "File2": "Initial content in file2"

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the following directory using a non-ara::per function
              - "/opt/vrte/apps/BtResetAllFiles/var/fs3/user_data"

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call ResetAllFiles

           **Description**

              Call ``ResetAllFiles(insFs3)``

           **Expected Result**

              Function is successful

        #. Open FileStorage3 amd verify the content

           **Description**

              Call ``OpenFileReadOnly(<file>)``

           **Expected Result**

              Function is successful and the files have the following initial content:
              - "File1": "Initial content in file1"
              - "File2": "Initial content in file2"


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtResetAllFiles`` and execute ``run.sh``

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtResetAllFiles' with filter 'BtResetAllFiles.*' was successful
                 Execution of the binary 'BtResetAllFiles' with filter 'BtResetAllFilesIsolated.*S6_' was successful
                 Execution of the binary 'BtResetAllFiles' with filter 'BtResetAllFilesIsolated.*S7_' was successful
                 Execution of the binary 'BtResetAllFiles' with filter 'BtResetAllFilesIsolated.*S8_' was successful
                 Execution of the binary 'BtResetAllFiles' with filter 'BtResetAllFilesIsolated.*S9_' was successful
                 Execution of the binary 'BtResetAllFiles' with filter 'BtResetAllFilesIsolated.*S10_' was successful
                 Execution of the binary 'BtResetAllFiles' with filter 'BtResetAllFilesIsolated.*S11_' was successful

            - File ``BtResetAllFiles_S1_to_S5.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetAllFiles_S6.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetAllFiles_S7.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetAllFiles_S8.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetAllFiles_S9.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetAllFiles_S10.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetAllFiles_S11.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)

            - File ``BtResetAllFiles_S1_to_S5_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 5 tests.``
            - File ``BtResetAllFiles_S6_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtResetAllFiles_S7_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtResetAllFiles_S8_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtResetAllFiles_S9_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtResetAllFiles_S10_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtResetAllFiles_S11_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``