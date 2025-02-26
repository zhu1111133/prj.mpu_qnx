.. test_spec:: BtGetCurrentFileSize
   :id: TS_BINARY_GET_CURRENT_FILE_SIZE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00407, SWS_PER_00493, SWS_PER_00472, SB_LIB_RB_PER, PER_TPS_MANI_01019,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01139, PER_TPS_MANI_01140,
           PER_TPS_MANI_01149, PER_TPS_MANI_01142, PER_TPS_MANI_01206, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_GET_CURRENT_FILE_SIZE
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if the interface ``GetCurrentFileSize`` behaves as specified in the requirement

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``GetCurrentFileSize()`` is called with a file that does not exist
      - Scenario 2: ``GetCurrentFileSize()`` is called with an existing file that is not part of the FS
      - Scenario 3: ``GetCurrentFileSize()`` is called with an existing file that is part of the FS
      - Scenario 4: ``GetCurrentFileSize()`` is called with an existing file that is part of the FS but has no redundancy configured (no M-out-of-N)
      - Scenario 5: ``GetCurrentFileSize()`` is called while the file is already open elsewhere
      - Scenario 6: ``GetCurrentFileSize()`` is called while master copy of the file is missing and other copies are there
      - Scenario 7: ``GetCurrentFileSize()`` is called while only master copy of the file is existing
      - Scenario 8: ``GetCurrentFileSize()`` is called while the master and the other copies have different sizes
      - Scenario 9: ``GetCurrentFileSize()`` is called with an existing file that is equal to the block size
      - Scenario 10: ``GetCurrentFileSize()`` is called with an existing file that is larger than the block size
      - Scenario 11: ``GetCurrentFileSize()`` is called after deinitialize was called


      Used Methods to determine the test content:

      - Requirement based Test


   **Test Details**

      - Test Preparation: Create the manifest
        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with following content:

              - FS

                - Name: FileStorage1

                   Redundancy: M-out-of-N (M=2, N=3)

                   Port type: Read-write

                   Path: ``/opt/vrte/apps/BtGetCurrentFileSize/var/fs1``

                   Files in the FS:

                   - "File1" with initial content: random data with the size 3761 bytes

                - Name: FileStorage2

                   Redundancy: no

                   Port type: Read-only

                   Path: ``/opt/vrte/apps/BtGetCurrentFileSize/var/fs2``

                   Files in the FS:

                   - "File2" with initial content: random data with the size 2490 bytes
                   - "File3" with initial content: random data with the size 4096 bytes
                   - "File4" with initial content: random data with the size 8000 bytes

           **Expected Result**

              Manifest file is created


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtGetCurrentFileSize/var``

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


      - Scenario 1: ``GetCurrentFileSize()`` is called with a file that does not exist

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FS "FileStorage1"

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Valid shared handle is returned


        #. Get file size for "file_notInFS"

           **Description**

              Call ``GetCurrentFileSize("file_notInFS")``

           **Expected Result**

              Operation fails with Error ``kFileNotFound``


      - Scenario 2: ``GetCurrentFileSize()`` is called with an existing file that is not part of the FS

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Dynamically create the file

           **Description**

              Call ``OpenFileWriteOnly("file_not_part_of_cfg")``

           **Expected Result**

              Valid shared handle is returned


        #. Write data

           **Description**

              Call ``WriteText()`` and write random data of size 4567

           **Expected Result**

              Data successfully written to file


        #. Open FS "FileStorage1"

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Valid shared handle is returned


        #. Get file size for "file_not_part_of_cfg"

           **Description**

              Call ``GetCurrentFileSize("file_not_part_of_cfg")``

           **Expected Result**

              Operation is successful, the size 4567 is returned


      - Scenario 3: ``GetCurrentFileSize()`` is called with an existing file that is part of the FS

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FS "FileStorage1"

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Valid shared handle is returned


        #. Get file size for "File1"

           **Description**

              Call ``GetCurrentFileSize("File1")``

           **Expected Result**

              Operation is successful, the size 3761 is returned


      - Scenario 4: ``GetCurrentFileSize()`` is called with an existing file that is part of the FS but has no redundancy configured (no M-out-of-N)

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FS "FileStorage2"

           **Description**

              Call ``OpenFileStorage(insFs2)``

           **Expected Result**

              Valid shared handle is returned


        #. Get file size for "File2"

           **Description**

              Call ``GetCurrentFileSize("File2")``

           **Expected Result**

              Operation is successful, the size 2490 is returned


      - Scenario 5: ``GetCurrentFileSize()`` is called while the file is already open elsewhere

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FS "FileStorage1"

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Valid shared handle is returned


        #. Open "File1"

           **Description**

              Call ``OpenFileReadOnly("File", OpenMode::kAtTheBeginning)``

           **Expected Result**

              Valid unique handle is returned


        #. Get file size for "File1"

           **Description**

              Call ``GetCurrentFileSize("File1")``

           **Expected Result**

              Operation is successful, the size 3761 is returned


      - Scenario 6: ``GetCurrentFileSize()`` is called while master copy of the file is missing and other copies are there

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FS "FileStorage1"

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Valid shared handle is returned


        #. Delete master copy

           **Description**

              Delete the master copy of "File1" from ``/opt/vrte/apps/BtGetCurrentFileSize/var/fs1/user_data/``

           **Expected Result**

              "File1" master is deleted


        #. Get file size for "File1"

           **Description**

              Call ``GetCurrentFileSize("File1")``

           **Expected Result**

              Operation fails with Error ``kPhysicalStorageFailure``


      - Scenario 7: ``GetCurrentFileSize()`` is called while only master copy of the file is existing

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FS "FileStorage1"

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Valid shared handle is returned


        #. Delete Redundant copies

           **Description**

              Delete all redundant copies of "File1" from ``/opt/vrte/apps/BtGetCurrentFileSize/var/fs1/user_data/``

           **Expected Result**

              Only "File1" master exists


        #. Get file size for "File1"

           **Description**

              Call ``GetCurrentFileSize("File1")``

           **Expected Result**

              Operation is successful, the size 4567 is returned


      - Scenario 8: ``GetCurrentFileSize()`` is called while the master and the other copies have different sizes

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FS "FileStorage1"

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Valid shared handle is returned


        #. Modify the files

           **Description**

              Modify "File1"-master and add 806 bytes (size 4567) in ``/opt/vrte/apps/BtGetCurrentFileSize/var/fs1/user_data/``

              Modify redundant copies of "File1" and add between 100 and 300 bytes (Redundancy-number * 100) in ``/opt/vrte/apps/BtGetCurrentFileSize/var/fs1/user_data/``

           **Expected Result**

              Files have been updated


        #. Get file size for "File1"

           **Description**

              Call ``GetCurrentFileSize("File1")``

           **Expected Result**

              Operation is successful, the size 4567 is returned

      - Scenario 9: ``GetCurrentFileSize()`` is called on a file equal than the block size

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FS "FileStorage2"

           **Description**

              Call ``OpenFileStorage(insFs2)``

           **Expected Result**

              Valid shared handle is returned


        #. Get file size for "File3"

           **Description**

              Call ``GetCurrentFileSize("File3")``

           **Expected Result**

              Operation is successful, the size 4096 is returned


      - Scenario 10: ``GetCurrentFileSize()`` is called on a file larger than the block size

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FS "FileStorage2"

           **Description**

              Call ``OpenFileStorage(insFs2)``

           **Expected Result**

              Valid shared handle is returned


        #. Get file size for "File4"

           **Description**

              Call ``GetCurrentFileSize("File4")``

           **Expected Result**

              Operation is successful, the size 8000 is returned


      - Scenario 11: ``GetCurrentFileSize()`` is called after deinitialize was called

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FS "FileStorage1"

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Valid shared handle is returned


        #. Deinitialize

           **Description**

              Call ``ara::core::Deinitialize()``

           **Expected Result**

              Operation is successful


        #. Get file size for "File1"

           **Description**

              Call ``GetCurrentFileSize("File1")``

           **Expected Result**

              Function ``GetCurrentFileSize()`` aborts


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtGetCurrentFileSize`` and execute ``BtGetCurrentFileSize``

         **Expected Result**

            - Output: ``Execution of the binary './BtGetCurrentFileSize' with filter '*' was successful``
            - File ``BtGetCurrentFileSize.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetCurrentFileSize_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 11 tests.``
