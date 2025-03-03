.. test_spec:: BtOpenFileReadOnly
   :id: TS_BINARY_OPEN_FILE_READ_ONLY
   :status: accepted
   :tests: BP_ARA_PER, SB_LIB_RB_PER,
           SWS_PER_00114, SWS_PER_00376, SWS_PER_00472, SWS_PER_00512,
           SWS_AUTOSAR_PERSISTENCY_EXT_00001,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067,
           PER_TPS_MANI_01142, PER_TPS_MANI_01149, PER_TPS_MANI_01150,
           PER_TPS_MANI_01205, PER_TPS_MANI_01206,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_OPEN_FILE_READ_ONLY_1_TO_11, TR_BINARY_OPEN_FILE_READ_ONLY_12, TR_BINARY_OPEN_FILE_READ_ONLY_13,
                  TR_BINARY_OPEN_FILE_READ_ONLY_14, TR_BINARY_OPEN_FILE_READ_ONLY_15
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that the ``OpenFileReadOnly()`` function behaves as expected

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Call ``OpenFileReadOnly(fileName)`` on non-existent file
      - Scenario 2: Call ``OpenFileReadOnly(fileName)`` on a valid file
      - Scenario 3: Call ``OpenFileReadOnly(fileName)`` on a file that is already open
      - Scenario 4: Call ``OpenFileReadOnly(fileName)`` on a file with a redundancy failure
      - Scenario 5: Call ``OpenFileReadOnly(fileName)`` on a file with integrity failure
      - Scenario 6: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning
      - Scenario 7: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheEnd
      - Scenario 8: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kTruncate
      - Scenario 9: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAppend
      - Scenario 10: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheEnd | OpenMode::kTruncate
      - Scenario 11: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd
      - Scenario 12: Call ``OpenFileReadOnly(fileName)`` on a file in an installed storage after calling DeleteFile
      - Scenario 13: Call ``OpenFileReadOnly(fileName)`` on a file in an installed storage after deleting the file directory
      - Scenario 14: Call ``OpenFileReadOnly(fileName)`` on a file in an installed storage after deleting the user_data directory
      - Scenario 15: Call ``OpenFileReadOnly(fileName)`` on a file in an installed storage after deleting the storage directory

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

                   Path: ``/opt/vrte/apps/BtOpenFileReadOnly/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   Redundancy: CRC

                   RedundancyHandling: CHECKSUM_CRC

                   CRC: ETHERNET(32)

                   ========  =====================================================  ================
                   Filename  Initial content file path                              Initial contents
                   ========  =====================================================  ================
                   File1     /opt/vrte/apps/BtOpenFileReadOnly/per/initFiles/init1
                   File2     /opt/vrte/apps/BtOpenFileReadOnly/per/initFiles/init1  0123456789
                   File3     /opt/vrte/apps/BtOpenFileReadOnly/per/initFiles/init1
                   File4     /opt/vrte/apps/BtOpenFileReadOnly/per/initFiles/init4  0123456789
                   ========  =====================================================  ================

                - Name: FileStorage2

                   Path: ``/opt/vrte/apps/BtOpenFileReadOnly/var/fs2``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

                   Redundancy: REDUNDANT

                   RedundancyHandling: CHECKSUM_CRC

                   CRC: ETHERNET(32)


                   ========  =====================================================  ================
                   Filename  Initial content file path                              Initial contents
                   ========  =====================================================  ================
                   File1     /opt/vrte/apps/BtOpenFileReadOnly/per/initFiles/init1
                   ========  =====================================================  ================

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtOpenFileReadOnly/var``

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

        #. Open FileStorage (Install manifest)

           **Description**

              Open the FileStorage with the following function:

              ``fs1 = OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


      - Scenario 1: Call ``OpenFileReadOnly(fileName)`` on non-existent file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("NonExistentFile")``

           **Expected Result**

              Function returns error ``kFileNotFound``


      - Scenario 2: Call ``OpenFileReadOnly(fileName)`` on a valid file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadAccessor>``


      - Scenario 3: Call ``OpenFileReadOnly(fileName)`` on a file that is already open

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadAccessor>``

        #. Call OpenFileReadOnly again

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function returns error ``kResourceBusy``


      - Scenario 4: Call ``OpenFileReadOnly(fileName)`` on a file with a redundancy failure

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt "File2" by writing into it with non-ara::per functionality

           **Description**

              Write over the contents of "File2" to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File2" content is different to the original content

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File2")``

           **Expected Result**

              Function returns error ``kValidationFailed``


      - Scenario 5: Call ``OpenFileReadOnly(fileName)`` on a file with integrity failure

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Delete the crc portion of "File3" by using non-ara::per functionality

           **Description**

              Delete "File3/crc" in FileStorage1 to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File3" crc file is deleted

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File3")``

           **Expected Result**

              Function returns error ``kIntegrityCorrupted``


      - Scenario 6: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File4", OpenMode::kAtTheBeginning)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadAccessor>``

        #. Check position

           **Description**

              Call ``ReadAccessor.GetPosition()``

           **Expected Result**

              Function returns ``0``


      - Scenario 7: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheEnd

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File4", OpenMode::kAtTheEnd)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadAccessor>``

        #. Check position

           **Description**

              Call ``ReadAccessor.GetPosition()``

           **Expected Result**

              Function returns ``10``


      - Scenario 8: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kTruncate

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File4", OpenMode::kTruncate)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadAccessor>``

        #. Check position

           **Description**

              Call ``ReadAccessor.GetPosition()``

           **Expected Result**

              Function returns ``0``


      - Scenario 9: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAppend

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File4", OpenMode::kAppend)``

           **Expected Result**

              Function successfully returns a valid ``UniqueHandle<ReadAccessor>``

        #. Check position

           **Description**

              Call ``ReadAccessor.GetPosition()``

           **Expected Result**

              Function returns ``0``


      - Scenario 10: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheEnd | OpenMode::kTruncate

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File4", OpenMode::kAtTheEnd | OpenMode::kTruncate)``

           **Expected Result**

              Function returns error ``kInvalidOpenMode``


      - Scenario 11: Call ``OpenFileReadOnly(fileName, mode)`` with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly

           **Description**

              Call ``fs1->OpenFileReadOnly("File4", OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd)``

           **Expected Result**

              Function returns error ``kInvalidOpenMode``


      - Scenario 12: Call ``OpenFileReadOnly(fileName)`` on a file in an installed storage after calling DeleteFile

        The intention of this test is to confirm that if a file is deleted with ``DeleteFile()``, ``OpenFileReadOnly()``
        fails with ``PerErrc::kFileNotFound`` because the file no longer exists.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly before deleting the file

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function returns successfully

        #. Call DeleteFile

           **Description**

              Call ``fs1->DeleteFile("File1")``

           **Expected Result**

              Function returns successfully

        #. Call OpenFileReadOnly after deleting the file

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function returns error ``kFileNotFound``


      - Scenario 13: Call ``OpenFileReadOnly(fileName)`` on a file in an installed storage after deleting the file directory

        The intention of this test is to confirm that if a file's directory is deleted, ``OpenFileReadOnly()`` fails
        with ``PerErrc::kIntegrityCorrupted`` because the file's structural integrity is corrupted.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly before deleting the directory

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function returns successfully

        #. Delete the file directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileReadOnly/var/fs2/user_data/File1" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileReadOnly after deleting the directory

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function returns error ``kIntegrityCorrupted``


      - Scenario 14: Call ``OpenFileReadOnly(fileName)`` on a file in an installed storage after deleting the user_data directory

        The intention of this test is to confirm that if a file's user_data directory is deleted, ``OpenFileReadOnly()``
        fails with ``PerErrc::kIntegrityCorrupted`` because the file's structural integrity is corrupted.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly before deleting the directory

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function returns successfully

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileReadOnly/var/fs2/user_data" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileReadOnly after deleting the directory

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function returns error ``kIntegrityCorrupted``


      - Scenario 15: Call ``OpenFileReadOnly(fileName)`` on a file in an installed storage after deleting the storage directory

        The intention of this test is to confirm that if a file's storage directory is deleted, ``OpenFileReadOnly()``
        fails with ``PerErrc::kIntegrityCorrupted`` because the file's structural integrity is corrupted.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation", even if it has already been executed before. This ensures that the
              application data is cleaned up for this test and it is executed in isolation from other test cases.

           **Expected Result**

              Scenario was executed successfully

        #. Call OpenFileReadOnly before deleting the directory

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function returns successfully

        #. Delete the storage directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileReadOnly/var/fs2" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Call OpenFileReadOnly after deleting the directory

           **Description**

              Call ``fs1->OpenFileReadOnly("File1")``

           **Expected Result**

              Function returns error ``kIntegrityCorrupted``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtOpenFileReadOnly`` and execute ``run.sh``

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtOpenFileReadOnly' with filter 'BtOpenFileReadOnly.*' was successful
                 Execution of the binary 'BtOpenFileReadOnly' with filter 'BtOpenFileReadOnlyIsolated.*S12_' was successful
                 Execution of the binary 'BtOpenFileReadOnly' with filter 'BtOpenFileReadOnlyIsolated.*S13_' was successful
                 Execution of the binary 'BtOpenFileReadOnly' with filter 'BtOpenFileReadOnlyIsolated.*S14_' was successful
                 Execution of the binary 'BtOpenFileReadOnly' with filter 'BtOpenFileReadOnlyIsolated.*S15_' was successful

            - File ``BtOpenFileReadOnly_S1_to_S11.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadOnly_S12.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadOnly_S13.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadOnly_S14.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileReadOnly_S15.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)


            - File ``BtOpenFileReadOnly_S1_to_S11_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 11 tests.``
            - File ``BtOpenFileReadOnly_S12_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadOnly_S13_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadOnly_S14_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileReadOnly_S15_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
