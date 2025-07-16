.. test_spec:: BtGetFileInfo
   :id: TS_BINARY_GET_FILE_INFO
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00438, SWS_PER_00440, SWS_PER_00458, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01067,
           PER_TPS_MANI_01150, PER_TPS_MANI_01149, PER_TPS_MANI_01142, PER_TPS_MANI_01068,
           PER_TPS_MANI_01205, PER_TPS_MANI_01321, PER_TPS_MANI_01322, PER_TPS_MANI_01139, PER_TPS_MANI_01140
   :satisfied_by: TR_BINARY_GET_FILE_INFO_S1,
                  TR_BINARY_GET_FILE_INFO_S2,
                  TR_BINARY_GET_FILE_INFO_S3,
                  TR_BINARY_GET_FILE_INFO_S4
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if ``GetFileInfo()`` correctly gets the info of a file.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``GetFileInfo()`` is called after UpdatePersistency() is called with original manifest
      - Scenario 2: ``GetFileInfo()`` is called after UpdatePersistency() is called with new manifest
      - Scenario 3: ``GetFileInfo()`` is called after RecoverFile() called
      - Scenario 4: ``GetFileInfo()`` is called after ResetAllFiles() called with deleted file existing
      - Scenario 5: ``GetFileInfo()`` called before and after a read-only operation will have .accessTime updated


      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation: Create the manifest
        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifests with following content:

              - Manifest 1:

                This manifest is used for scenario 1.

                - AppDesign:

                  - FS

                    - Name: FileStorage1

                       UpdateStrategy: KEEP_EXISTING

                       Port type: Read-only

                       Redundancy: none

                       Storage.version: 1.0.0-0

                       ========  ================================================  =========================================================  ==============
                       Filename  Initial content                                   Initial content                                            UpdateStrategy
                       ========  ================================================  =========================================================  ==============
                       File1     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init1  Installed content from FileStorage1 initial content init1  KEEP_EXISTING
                       ========  ================================================  =========================================================  ==============

                - Deployment

                  - FS

                    - Name: FileStorage1

                       ========  ================================================  =========================================================  ==============
                       Filename  Initial content                                   Initial content                                            UpdateStrategy
                       ========  ================================================  =========================================================  ==============
                       File1     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init3  Installed content from FileStorage1 initial content init3  OVERWRITE
                       ========  ================================================  =========================================================  ==============

              - Manifest 2:

                This manifest is used for scenarios 2 and 3.

                - AppDesign

                  - FS

                    - Name: FileStorage1

                       UpdateStrategy: KEEP_EXISTING

                       Port type: Read-write

                       Redundancy: none

                       Storage.version: 1.0.1-0

                       ========  ================================================  =========================================================  ==============
                       Filename  Initial content                                   Initial content                                            UpdateStrategy
                       ========  ================================================  =========================================================  ==============
                       File1     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init1  Installed content from FileStorage1 initial content init1  OVERWRITE
                       File2     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init2  Installed content from FileStorage1 initial content init2  OVERWRITE
                       ========  ================================================  =========================================================  ==============

                - Deployment

                  - FS

                    - Name: FileStorage1

                       ========  ================================================  =========================================================  ==============
                       Filename  Initial content                                   Initial content                                            UpdateStrategy
                       ========  ================================================  =========================================================  ==============
                       File1     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init3  Installed content from FileStorage1 initial content init3  OVERWRITE
                       File2     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init4  Installed content from FileStorage1 initial content init4  OVERWRITE
                       ========  ================================================  =========================================================  ==============

              - Manifest 3:

                This manifest is used for scenario 4.

                - AppDesign

                  - FS

                    - Name: FileStorage1

                       UpdateStrategy: KEEP_EXISTING

                       Port type: Read-write

                       Redundancy: none

                       Storage.version: 1.0.0-0

                       ========  ================================================  =========================================================  ==============
                       Filename  Initial content                                   Initial content                                            UpdateStrategy
                       ========  ================================================  =========================================================  ==============
                       File1     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init1  Installed content from FileStorage1 initial content init1
                       File1     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init2  Installed content from FileStorage1 initial content init2  KEEP_EXISTING
                       File3     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init3  Installed content from FileStorage1 initial content init3  OVERWRITE
                       File4                                                                                                                  DELETE
                       ========  ================================================  =========================================================  ==============

                - Deployment

                  - FS

                    - Name: FileStorage1

                       No changes from AppDesign.

           **Expected Result**

              Manifest exists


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


      - Scenario 1: ``GetFileInfo()`` is called after UpdatePersistency() is called with original manifest

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Create the initial files

           **Description**

              Delete any data stored for the application by removing all content in the following folders

                - ``/opt/vrte/apps/BtGetFileInfo/var``
                - ``/opt/vrte/apps/BtGetFileInfo/per``
                - ``/opt/vrte/dynamic/apps/BtGetFileInfo``
                - ``/opt/vrte/str-aap-ara-per/var/BtGetFileInfo``

              Create folders with the following path to store initial files

                - ``/opt/vrte/apps/BtGetFileInfo/per/initFiles``

              Create initial files as follows

              ========  ================================================  =========================================================
              Filename  Initial content                                   Initial content
              ========  ================================================  =========================================================
              File1     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init1  Installed content from FileStorage1 initial content init1
              File2     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init2  Installed content from FileStorage1 initial content init2
              File3     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init3  Installed content from FileStorage1 initial content init3
              ========  ================================================  =========================================================


           **Expected Result**

              No data is stored for the application
              A folder to store initial files exists
              All initial files exists


        #. Check if storage folder exists

           **Description**

              check path ``/opt/vrte/apps/BtGetFileInfo/var/fs1``

           **Expected Result**

              ``/opt/vrte/apps/BtGetFileInfo/var/fs1`` doesn't exist


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Check the file info before UpdatePersistency is called

           **Description**

              Call ``GetFileInfo("File1")`` and check the file state

           **Expected Result**

              Function is successful and the file state is following:

                - the creation state of ``File1``     : ``ara::per::FileCreationState::kCreatedDuringInstallion``
                - the modification state of ``File1`` : ``ara::per::FileModificationState::kModifiedDuringUpdate``


        #. Close FileStorage

           **Description**

              Close ``insFs1``

           **Expected Result**

              ``insFs1`` is closed


        #. Call UpdatePersistency

           **Description**

              Call ``UpdatePersistency()`` with Manifest 1

           **Expected Result**

              Function is successful


        #. Check if storage folder exists

           **Description**

              check path ``/opt/vrte/apps/BtGetFileInfo/var/fs1``

           **Expected Result**

              ``/opt/vrte/apps/BtGetFileInfo/var/fs1`` exists


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Check the file info after UpdatePersistency is called

           **Description**

              Call ``GetFileInfo("File1")`` and check the file state

           **Expected Result**

              Function is successful and the file state is following:

                - the creation state of ``File1``     : ``ara::per::FileCreationState::kCreatedDuringInstallion``
                - the modification state of ``File1`` : ``ara::per::FileModificationState::kModifiedDuringUpdate``


        #. Check creationTime, modificationTime and accessTime values are valid times

           **Description**

              Get actual time of creationTime, modificationTime and accessTime and compare it with times of FileInfo

           **Expected Result**

              Actual time and FileInfo time are equal


        #. Deinitialize

           **Description**

              Call ``ara::core::Deinitialize()``

           **Expected Result**

              Operation is successful


      - Scenario 2: ``GetFileInfo()`` is called after UpdatePersistency() is called with new manifest

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Check if storage folder still exists

           **Description**

              check path ``/opt/vrte/apps/BtGetFileInfo/var/fs1``

           **Expected Result**

              ``/opt/vrte/apps/BtGetFileInfo/var/fs1`` exists


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Check the file info before UpdatePersistency is called

           **Description**

              Call ``GetFileInfo("File1")`` and check the file state

           **Expected Result**

              Function is successful and the file state is following:

                - the creation state of ``File1``     : ``ara::per::FileCreationState::kCreatedDuringInstallion``
                - the modification state of ``File1`` : ``ara::per::FileModificationState::kModifiedDuringUpdate``


        #. Close FileStorage

           **Description**

              Close ``insFs1``

           **Expected Result**

              ``insFs1`` is closed


        #. Call UpdatePersistency

           **Description**

              Call ``UpdatePersistency()`` with Manifest 2

           **Expected Result**

              Function is successful


        #. Check if storage folder exists

           **Description**

              check path ``/opt/vrte/apps/BtGetFileInfo/var/fs1``

           **Expected Result**

              ``/opt/vrte/apps/BtGetFileInfo/var/fs1`` exists


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Check the file info after UpdatePersistency is called

           **Description**

              Call ``GetFileInfo("File1")`` and ``GetFileInfo("File2")``
              Check the file state

           **Expected Result**

              Functions are successful and the file state is following:

                - the creation state of ``File1``     : ``ara::per::FileCreationState::kCreatedDuringInstallion``
                - the modification state of ``File1`` : ``ara::per::FileModificationState::kModifiedDuringUpdate``
                - the creation state of ``File2``     : ``ara::per::FileCreationState::kCreatedDuringUpdate``
                - the modification state of ``File2`` : ``ara::per::FileModificationState::kModifiedDuringUpdate``


        #. Check the file info after OpenFileReadWrite is called with a new file

           **Description**

              Call ``OpenFileReadWrite("File3")``
              Call ``GetFileInfo("File3")`` and check the file state

           **Expected Result**

              Functions are successful and the file state is following:

                - the creation state of ``File3``     : ``ara::per::FileCreationState::kCreatedByApplication``
                - the modification state of ``File3`` : ``ara::per::FileModificationState::kModifiedByApplication``


        #. Deinitialize

           **Description**

              Call ``ara::core::Deinitialize()``

           **Expected Result**

              Operation is successful


      - Scenario 3: ``GetFileInfo()`` is called after RecoverFile() called

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Create the initial files

           **Description**

              Delete any data stored for the application by removing all content in the following folders

                - ``/opt/vrte/apps/BtGetFileInfo/var``
                - ``/opt/vrte/apps/BtGetFileInfo/per``
                - ``/opt/vrte/dynamic/apps/BtGetFileInfo``
                - ``/opt/vrte/str-aap-ara-per/var/BtGetFileInfo``

              Create folders with the following path to store initial files

                - ``/opt/vrte/apps/BtGetFileInfo/per/initFiles``

              Create initial files as follows

              ========  ================================================  =========================================================
              Filename  Initial content                                   Initial content
              ========  ================================================  =========================================================
              File1     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init1  Installed content from FileStorage1 initial content init1
              File2     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init2  Installed content from FileStorage1 initial content init2
              File3     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init3  Installed content from FileStorage1 initial content init3
              ========  ================================================  =========================================================


           **Expected Result**

              No data is stored for the application
              A folder to store initial files exists
              All initial files exists


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Create new file

          **Description**

              Create following file

                - ``/opt/vrte/apps/BtGetFileInfo/var/fs1/user_data/File4/master``

           **Expected Result**

              ``/opt/vrte/apps/BtGetFileInfo/var/fs1/user_data/File4/master`` exists


        #. Call RecoverFile

           **Description**

              Call ``RecoverFile(File4)``

           **Expected Result**

              Function is successful


        #. Check the file info after RecoverFile is called with a new file

           **Description**

              Call ``GetFileInfo("File4")`` and check the file state

           **Expected Result**

              Function is successful and the file state is following:

                - the creation state of ``File4``     : ``ara::per::FileCreationState::kCreatedDuringRecovery``
                - the modification state of ``File4`` : ``ara::per::FileModificationState::kModifiedDuringRecovery``


        #. Deinitialize

           **Description**

              Call ``ara::core::Deinitialize()``

           **Expected Result**

              Operation is successful


      - Scenario 4: ``GetFileInfo()`` is called after ResetAllFiles() called with deleted file existing

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Create the initial files

           **Description**

              Delete any data stored for the application by removing all content in the following folders

                - ``/opt/vrte/apps/BtGetFileInfo/var``
                - ``/opt/vrte/apps/BtGetFileInfo/per``
                - ``/opt/vrte/dynamic/apps/BtGetFileInfo``
                - ``/opt/vrte/str-aap-ara-per/var/BtGetFileInfo``

              Create folders with the following path to store initial files

                - ``/opt/vrte/apps/BtGetFileInfo/per/initFiles``

              Create initial files as follows

              ========  ================================================  =========================================================
              Filename  Initial content                                   Initial content
              ========  ================================================  =========================================================
              File1     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init1  Installed content from FileStorage1 initial content init1
              File2     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init2  Installed content from FileStorage1 initial content init2
              File3     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init3  Installed content from FileStorage1 initial content init3
              ========  ================================================  =========================================================


           **Expected Result**

              No data is stored for the application
              A folder to store initial files exists
              All initial files exists


        #. Call ResetAllFiles (on an empty FileStorage)

           **Description**

              Call ``ResetAllFiles(insFs1)``

           **Expected Result**

              Function is successful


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

           **Expected Result**

              All operations are successful and the files exist with the expected content


        #. Check the file info

           **Description**

              Call ``GetFileInfo(File1)``, ``GetFileInfo(File2)``, ``GetFileInfo(File3)``
              Check the file state of each file

           **Expected Result**

              All functions are successful and states are following:

                - the file states are following:

                  - the creation state of ``File1``: ``ara::per::FileCreationState::kCreatedDuringReset``
                  - the creation state of ``File2``: ``ara::per::FileCreationState::kCreatedDuringReset``
                  - the creation state of ``File3``: ``ara::per::FileCreationState::kCreatedDuringReset``
                  - the modification state of ``File1``: ``ara::per::FileModificationState::kModifiedByApplication``
                  - the modification state of ``File2``: ``ara::per::FileModificationState::kModifiedByApplication``
                  - the modification state of ``File3``: ``ara::per::FileModificationState::kModifiedDuringReset``


        #. Call GetFileInfo to deleted file

           **Description**

              Call ``DeleteFile("File3")`` and ``GetFileInfo("File3")``

           **Expected Result**

              ``DeleteFile("File3")`` is successful
              ``GetFileInfo("File3")`` fails and returns ``ara::per::PerErrc::kFileNotFound``


        #. Call ResetAllFiles

           **Description**

              Call ``ResetAllFiles(insFs1)``

           **Expected Result**

              Function is successful and the FileStorage was initialized


        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


        #. Check the file info

           **Description**

              Call ``GetFileInfo(File1)``, ``GetFileInfo(File2)``, ``GetFileInfo(File3)``
              Check the creation time, modification time and access time of each file
              Check the file state of each file

           **Expected Result**

              All functions are successful and the time and states are following:

                - the eath time is following:

                  - the creation time of ``File1``    : both of before and reset are ``0``
                  - the creation time of ``File2``    : both of before and reset are ``0``
                  - the creation time of ``File3``    : both of before and reset are ``0``
                  - the modification time of ``File1``: updated from before reset
                  - the modification time of ``File2``: updated from before reset
                  - the modification time of ``File3``: updated from before reset
                  - the access time of ``File1``      : updated from before reset
                  - the access time of ``File2``      : updated from before reset
                  - the access time of ``File3``      : updated from before reset

                - the file states are following:

                  - the creation state of ``File1``: ``ara::per::FileCreationState::kCreatedDuringReset``
                  - the creation state of ``File2``: ``ara::per::FileCreationState::kCreatedDuringReset``
                  - the creation state of ``File3``: ``ara::per::FileCreationState::kCreatedDuringReset``
                  - the modification state of ``File1``: ``ara::per::FileModificationState::kModifiedDuringReset``
                  - the modification state of ``File2``: ``ara::per::FileModificationState::kModifiedDuringReset``
                  - the modification state of ``File3``: ``ara::per::FileModificationState::kModifiedDuringReset``


      - Scenario 5: ``GetFileInfo()`` called before and after a read-only operation will have .accessTime updated

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceeding scenario.

           **Expected Result**

              Scenario was executed successfully.

        #. Create the initial files

           **Description**

              Delete any data stored for the application by removing all content in the following folders

                - ``/opt/vrte/apps/BtGetFileInfo/var``
                - ``/opt/vrte/apps/BtGetFileInfo/per``
                - ``/opt/vrte/dynamic/apps/BtGetFileInfo``
                - ``/opt/vrte/str-aap-ara-per/var/BtGetFileInfo``

              Create folders with the following path to store initial files

                - ``/opt/vrte/apps/BtGetFileInfo/per/initFiles``

              Create initial files as follows

              ========  ================================================  =========================================================
              Filename  Initial content                                   Initial content
              ========  ================================================  =========================================================
              File1     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init1  Installed content from FileStorage1 initial content init1
              File2     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init2  Installed content from FileStorage1 initial content init2
              File3     /opt/vrte/apps/BtGetFileInfo/per/initFiles/init3  Installed content from FileStorage1 initial content init3
              ========  ================================================  =========================================================


           **Expected Result**

              No data is stored for the application
              A folder to store initial files exists
              All initial files exists

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful

        #. Get file info on file

           **Description**

              Call ``GetFileInfo("File1")`` on opened storage

           **Expected Result**

              Function is successful

        #. Perform read-only operation on file (read whole file)

           **Description**

              Read the contents of the file ``File1`` using ``ara::per``

           **Expected Result**

              Function is successful and file was not empty

        #. Get file info on file

           **Description**

              Call ``GetFileInfo("File1")`` on opened storage

           **Expected Result**

              Function is successful

        #. Check accessTime advanced

           **Description**

              Compare ``.accessTime`` from ``GetFileInfo`` call before and after file was read

           **Expected Result**

              Value before compares less than value after


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtGetFileInfo`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtGetFileInfo' with filter 'S1' was successful``
            - File ``BtGetFileInfo_S1.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetFileInfo_S1_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
            - Output: ``Execution of the binary './BtGetFileInfo' with filter 'S2' was successful``
            - File ``BtGetFileInfo_S2.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetFileInfo_S2_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
            - Output: ``Execution of the binary './BtGetFileInfo' with filter 'S3' was successful``
            - File ``BtGetFileInfo_S3.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetFileInfo_S3_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
            - Output: ``Execution of the binary './BtGetFileInfo' with filter 'S4' was successful``
            - File ``BtGetFileInfo_S4.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetFileInfo_S4_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
            - Output: ``Execution of the binary './BtGetFileInfo' with filter 'S5' was successful``
            - File ``BtGetFileInfo_S5.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetFileInfo_S5_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
