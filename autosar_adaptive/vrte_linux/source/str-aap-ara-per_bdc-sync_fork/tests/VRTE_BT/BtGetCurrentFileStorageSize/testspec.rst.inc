.. test_spec:: BtGetCurrentFileStorageSize
   :id: TS_BINARY_GET_CURRENT_FILE_STORAGE_SIZE
   :status: accepted
   :tests: SWS_PER_00406, SWS_PER_00492, SB_LIB_RB_PER, TPS_MANI_01000, TPS_MANI_01019, TPS_MANI_01020, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_GET_CURRENT_FILE_STORAGE_SIZE_S1_S7,
                  TR_BINARY_GET_CURRENT_FILE_STORAGE_SIZE_S8_P1,
                  TR_BINARY_GET_CURRENT_FILE_STORAGE_SIZE_S8_P2

   **Test Design**

      This test checks if ``GetCurrentFileStorageSize()`` correctly determines the size of the FileStorage.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``GetCurrentFileStorageSize()`` is called on a not existing FileStorage that is not defined in manifest
      - Scenario 2: ``GetCurrentFileStorageSize()`` is called on a not existing FileStorage that is defined in manifest
      - Scenario 3: ``GetCurrentFileStorageSize()`` is called on an empty FileStorage
      - Scenario 4: ``GetCurrentFileStorageSize()`` is called on a filled and open FileStorage (no redundancy, no CRC)
      - Scenario 5: ``GetCurrentFileStorageSize()`` is called on a filled and open FileStorage (no redundancy, CRC)
      - Scenario 6: ``GetCurrentFileStorageSize()`` is called on a filled and open FileStorage (redundancy, CRC)
      - Scenario 7: ``GetCurrentFileStorageSize()`` is called on a filled and open FileStorage (redundancy, no CRC)
      - Scenario 8: ``GetCurrentFileStorageSize()`` is called on a filled and open FileStorage with an existing backup

      .. warning::
         This test can only be executed in the specified order.

         Reason:

         - FS cannot be deleted once they are created as Deinitialize and Initialize can only be called once.
         - Running an update needs a Deinitialize/Initialize sequence to load the new configuration.


      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing

      This test is written differently than the other tests as the test steps have to be repeated with different input data.
      To not duplicate a lot of text and make it hardly possible to see the differences, this approach was chosen.

      The part of the test that needs to be done multiple times is started with a table that holds the variables and the possible
      values. These are then referenced in the text with ``{{param.<name>}}``.


   **Test Details**

      - Test Preparation

        #. Manifest creation

           **Description**

              Create manifests with following content:

              - Manifest 1:

                - FS

                  - Name: FileStorage1

                     Redundancy: none

                     CRC: none

                     MinimumSustainedSize: 0

                     Path: ``/opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs1``

                     SoftwareCluster.version: 1.0.0-0

                     UpdateStrategy: KEEP_EXISTING

                     No files are specified in the FileStorage


                  - Parametrized FileStorages

                     The following FileStorages have to be created:

                     ============  =======  =====================  =========
                     FsName        FsShort  Redundancy             CRC
                     ============  =======  =====================  =========
                     FileStorage2  fs2      none                   none
                     FileStorage3  fs3      none                   CRC_J1850
                     FileStorage4  fs4      M-out-of-N (M=2, N=3)  CRC_J1850
                     FileStorage5  fs5      M-out-of-N (M=2, N=3)  none
                     ============  =======  =====================  =========

                     - Name: {{param.FsName}}

                        Redundancy: {{param.Redundancy}}

                        CRC: {{param.CRC}}

                        MinimumSustainedSize: 0

                        Path: ``/opt/vrte/apps/BtGetCurrentFileStorageSize/var/{{param.FsShort}}``

                        SoftwareCluster.version: 1.0.0-0

                        UpdateStrategy: KEEP_EXISTING

                        ========  ==============================================================  ==============
                        Filename  Initial content                                                 UpdateStrategy
                        ========  ==============================================================  ==============
                        File1     /opt/vrte/apps/BtGetCurrentFileStorageSize/per/initFiles/init1  KEEP_EXISTING
                        File2     /opt/vrte/apps/BtGetCurrentFileStorageSize/per/initFiles/init2  KEEP_EXISTING
                        File3     /opt/vrte/apps/BtGetCurrentFileStorageSize/per/initFiles/init3  KEEP_EXISTING
                        ========  ==============================================================  ==============

                        The initial content of the files "init<N>" shall be
                        ``Initial content in file<N>`` (<N> is the number of the file)


              - Manifest 2:

                This manifest is needed as, when it is loaded after the first manifest it updates FileStorage2 (SWC-version is higher).
                During the update a backup is created which is needed for the test.

                - FS

                  - Name: FileStorage2

                     Redundancy: none

                     CRC: none

                     MinimumSustainedSize: 0

                     Path: ``/opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs2``

                     SoftwareCluster.version: 2.0.0-0

                     UpdateStrategy: KEEP_EXISTING

                     ========  ==============================================================  ==============
                     Filename  Initial content                                                 UpdateStrategy
                     ========  ==============================================================  ==============
                     File1     /opt/vrte/apps/BtGetCurrentFileStorageSize/per/initFiles/init1  KEEP_EXISTING
                     File2     /opt/vrte/apps/BtGetCurrentFileStorageSize/per/initFiles/init2  KEEP_EXISTING
                     File3     /opt/vrte/apps/BtGetCurrentFileStorageSize/per/initFiles/init3  KEEP_EXISTING
                     File1a    /opt/vrte/apps/BtGetCurrentFileStorageSize/per/initFiles/init1  KEEP_EXISTING
                     File2a    /opt/vrte/apps/BtGetCurrentFileStorageSize/per/initFiles/init2  KEEP_EXISTING
                     File3a    /opt/vrte/apps/BtGetCurrentFileStorageSize/per/initFiles/init3  KEEP_EXISTING
                     ========  ==============================================================  ==============

                     The initial content of the files "init<N>" shall be
                     ``Initial content in file<N>`` (<N> is the number of the file)

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtGetCurrentFileStorageSize/var``

           **Expected Result**

              No data is stored for the application


        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful


      - Scenario 1: ``GetCurrentFileStorageSize()`` is called on a not existing FileStorage that is not defined in manifest

        #. Create instance specifier

           **Description**

              Create the required instance specifier with ``insFsNotThere = InstanceSpecifier::Create("FileStorageNotThere")``

           **Expected Result**

              Function is successful


        #. Get the size of a non-existing FileStorage

           **Description**

              Call ``GetCurrentFileStorageSize(insFsNotThere)``

           **Expected Result**

              Function returns error ``kStorageNotFound``


      - Scenario 2: ``GetCurrentFileStorageSize()`` is called on a not existing FileStorage that is defined in manifest

        #. Create instance specifier

           **Description**

              Create the required instance specifier with ``insFs = InstanceSpecifier::Create("FileStorage2")``

           **Expected Result**

              Function is successful


        #. Get the size of FileStorage2

           **Description**

              Call ``GetCurrentFileStorageSize(insFs)``

              Use FileStorage2 as its size shall not be 0 when it is installed.

           **Expected Result**

              Function is successful and returns the size ``0``


      - Scenario 3: ``GetCurrentFileStorageSize()`` is called on an empty FileStorage

        #. Create instance specifier

           **Description**

              Create the required instance specifier with ``insFs = InstanceSpecifier::Create("FileStorage1")``

           **Expected Result**

              Function is successful


        #. Check the size of FileStorage1 before installing it

           **Description**

              Call ``GetCurrentFileStorageSize(insFs)``

           **Expected Result**

              Function is successful and returns the size ``0``


        #. Install all storages defined in the manifest

           **Description**

              Call ``OpenFileStorage(insFs)``

              The storage shall be immediately closed again (go out of scope), as it is only used to install the storages.

           **Expected Result**

              Folders and files have been created and filled with initial content:

              - Folder: ``/opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs1``
              - Folder: ``/opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs2``
              - Folder: ``/opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs3``
              - Folder: ``/opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs4``
              - Folder: ``/opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs5``

              ``fs2`` to ``fs5`` each contains "File1", "File2" and "File3", each with the size ``24``


        #. Check the size of FileStorage1 after installation

           **Description**

              Call ``GetCurrentFileStorageSize(insFs)``

           **Expected Result**

              Function is successful and returns the size ``8192`` (the size consists of the storage directory [4096] and user data directory [4096])


      - Parametrized Scenarios

        The following Scenario has to be run multiple times with the given parameters

        ==========  ============  =======  =====================  =========
        Scenario    FileStorage   FsShort  Redundancy             CRC
        ==========  ============  =======  =====================  =========
        Scenario 4  FileStorage2  fs2      none                   none
        Scenario 5  FileStorage3  fs3      none                   CRC_J1850
        Scenario 6  FileStorage4  fs4      M-out-of-N (M=2, N=3)  CRC_J1850
        Scenario 7  FileStorage5  fs5      M-out-of-N (M=2, N=3)  none
        ==========  ============  =======  =====================  =========

        - {{param.Scenario}}: ``GetCurrentFileStorageSize()`` is called on a filled FileStorage (Redundancy: {{param.Redundancy}}, CRC: {{param.CRC}})

          #. Create instance specifier

             **Description**

                Create the required instance specifier with ``insFs = InstanceSpecifier::Create({{param.FileStorage}})``

             **Expected Result**

                Function is successful


          #. Get the size of the FileStorage

             **Description**

                Call ``GetCurrentFileStorageSize(insFs)``

             **Expected Result**

                Function is successful and returns the size:

                - Scenario4:  ``20552``
                - Scenario5:  ``20576``
                - Scenario6:  ``20792``
                - Scenario7:  ``20768``


          #. Open FileStorage

             **Description**

                Call ``OpenFileStorage(insFs)``

             **Expected Result**

                Function is successful


          #. Get the size of the opened FileStorage

             **Description**

                Call ``GetCurrentFileStorageSize(insFs)``

             **Expected Result**

                Function is successful and returns the size:

                - Scenario4:  ``20552``
                - Scenario5:  ``20576``
                - Scenario6:  ``20792``
                - Scenario7:  ``20768``


          #. Write 512 bytes to "File1"

             **Description**

                Write 512 bytes data to "File1" using ``WriteBinary()``

                Call ``SyncToFile()``

             **Expected Result**

                Functions are successful

                File "/opt/vrte/apps/BtGetCurrentFileStorageSize/var/{{param.FsShort}}/File1/master" has the size ``512``


          #. Get the size of FileStorage

             **Description**

                Call ``GetCurrentFileStorageSize({{param.InstanceSpecifier}})``

             **Expected Result**

                Function is successful and returns the size:

                - Scenario4:  ``21040``
                - Scenario5:  ``21064``
                - Scenario6:  ``22744``
                - Scenario7:  ``22720``


          #. Write 2000 bytes to "File2"

             **Description**

                Write 2000 bytes data to "File2" using ``WriteBinary()``

                Call ``SyncToFile()``

             **Expected Result**

                Functions are successful

                File "/opt/vrte/apps/BtGetCurrentFileStorageSize/var/{{param.FsShort}}/file2/master" has the size ``2000``


          #. Get the size of FileStorage

             **Description**

                Call ``GetCurrentFileStorageSize({{param.InstanceSpecifier}})``

             **Expected Result**

                Function is successful and returns the size:

                - Scenario4:  ``23016``
                - Scenario5:  ``23040``
                - Scenario6:  ``30648``
                - Scenario7:  ``30624``


      - Scenario 8: ``GetCurrentFileStorageSize()`` is called on a filled FileStorage with an existing backup

        #. Create instance specifier

           **Description**

              Create the required instance specifier with ``insFs = InstanceSpecifier::Create("FileStorage2")``

           **Expected Result**

              Function is successful


        #. Check that FileStorage2 is not yet installed

           **Description**

              Call ``GetCurrentFileStorageSize(insFs)``

           **Expected Result**

              Function is successful and returns the size ``0``


        #. Install the manifest

           **Description**

              Call ``OpenFileStorage(insFs)``

           **Expected Result**

              FileStorage is opened correctly


        #. Close the application

           **Description**

              Exit the application

           **Expected Result**

              Application ended


        #. Replace manifests

           **Description**

              Replace Manifest1 with Manifest2 (copy Manifest2 over Manifest1)

           **Expected Result**

              Manifest2 will be used by the application


        #. Start the application again

           **Description**

              Start the application again

           **Expected Result**

              Application is running


        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful


        #. Create instance specifier

           **Description**

              Create the required instance specifier with ``insFs = InstanceSpecifier::Create("FileStorage2")``

           **Expected Result**

              Function is successful


        #. Verify the size of FileStorage2 before opening it again

           **Description**

              Call ``GetCurrentFileStorageSize(insFs)``

           **Expected Result**

              Function is successful and returns the size ``20552`` + file_state_info.csv file size

              .. note::
                 The file_state_info.csv file size is added to the static value dynamically, because it is a metadata
                 file whose size is too likely to change over time.

                 The size was calculated by getting the sum of the following:

                 - Storage directory (4096)
                 - User data directory (4096)
                 - File1 directory + content (4096 + 24)
                 - File2 directory + content (4096 + 24)
                 - File3 directory + content (4096 + 24)


        #. Install the new manifest, creating the backup

           **Description**

              Call ``OpenFileStorage(insFs)``

           **Expected Result**

              FileStorage is opened correctly

              Backup of the old data has been created in "/opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs2/backup"

              The following files were installed correctly with the correct size:
              - /opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs2/user_data/File1/master (size: 24b)
              - /opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs2/user_data/File2/master (size: 24b)
              - /opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs2/user_data/File3/master (size: 24b)
              - /opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs2/user_data/File1a/master (size: 24b)
              - /opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs2/user_data/File2a/master (size: 24b)
              - /opt/vrte/apps/BtGetCurrentFileStorageSize/var/fs2/user_data/File3a/master (size: 24b)


        #. Check the size of FileStorage2 after the backup has been created

           **Description**

              Call ``GetCurrentFileStorageSize(insFs)``

           **Expected Result**

              Function is successful and returns the size ``49368`` + file_state_info.csv file size

              .. note::
                 The file_state_info.csv file size is added to the static value dynamically, because it is a metadata
                 file whose size is too likely to change over time.

                 The size was calculated by getting the sum of the following:

                 - Storage directory (4096)
                 - User data directory (4096)
                 - Backup directory (4096)
                   - Backup copies of File1, File2 and File3 (12360)
                 - File1 directory + content (4096 + 24)
                 - File2 directory + content (4096 + 24)
                 - File3 directory + content (4096 + 24)
                 - File1a directory + content (4096 + 24)
                 - File2a directory + content (4096 + 24)
                 - File3a directory + content (4096 + 24)


        #. Close the application

           **Description**

              Exit the application

           **Expected Result**

              Application ended


        #. Start the application again

           **Description**

              Start the application again

           **Expected Result**

              Application is running


        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful


        #. Create instance specifier

           **Description**

              Create the required instance specifier with ``insFs = InstanceSpecifier::Create("FileStorage2")``

           **Expected Result**

              Function is successful


        #. Verify the size of FileStorage2 before opening it again

           **Description**

              Call ``GetCurrentKeyValueStorageSize(insFs)``

           **Expected Result**

              Function is successful and returns the size ``49368`` + file_state_info.csv file size

              .. note:: The size of the storage returned here should be the same as the last time it was called


        #. Reopen FileStorage2, removing the backup

           **Description**

              Call ``OpenKeyValueStorage(FileStorage2)``

           **Expected Result**

              KeyValueStorage is opened correctly


        #. Check the size of FileStorage2 after the backup has been removed

           **Description**

              Call ``GetCurrentKeyValueStorageSize(FileStorage2)``

           **Expected Result**

              Function is successful and returns the size ``32912``

              .. note::
                 The file_state_info.csv file size is added to the static value dynamically, because it is a metadata
                 file whose size is too likely to change over time.

                 The size was calculated by getting the sum of the following:
                 - Storage directory (4096)
                 - User data directory (4096)
                 - File1 directory + content (4096 + 24)
                 - File2 directory + content (4096 + 24)
                 - File3 directory + content (4096 + 24)
                 - File1a directory + content (4096 + 24)
                 - File2a directory + content (4096 + 24)
                 - File3a directory + content (4096 + 24)


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtGetCurrentFileStorageSize`` and execute ``run.sh``

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtGetCurrentFileStorageSize' with filter 'S1_to_S7' was successful
                 Execution of the binary 'BtGetCurrentFileStorageSize' with filter 'S8Part1' was successful
                 Execution of the binary 'BtGetCurrentFileStorageSize' with filter 'S8Part2' was successful
                 Execution of the binary 'BtGetCurrentFileStorageSize' with filter 'S8Part3' was successful

            - File ``BtGetCurrentFileStorageSize_S1_to_S7.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetCurrentFileStorageSize_S8Part1.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetCurrentFileStorageSize_S8Part2.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetCurrentFileStorageSize_S8Part3.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)

            - File ``BtGetCurrentFileStorageSize_S1_to_S7_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 7 tests.``
            - File ``BtGetCurrentFileStorageSize_S8Part1_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtGetCurrentFileStorageSize_S8Part2_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtGetCurrentFileStorageSize_S8Part3_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
