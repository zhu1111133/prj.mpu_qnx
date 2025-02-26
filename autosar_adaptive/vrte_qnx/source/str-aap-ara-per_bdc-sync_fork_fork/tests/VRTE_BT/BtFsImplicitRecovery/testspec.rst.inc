.. test_spec:: BtFsImplicitRecovery
   :id: TS_BINARY_FS_IMPLICIT_RECOVERY
   :status: accepted
   :tests: BP_ARA_PER, SB_LIB_RB_PER
   :satisfied_by: TR_BINARY_FS_IMPLICIT_RECOVERY
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that implicit file recovery behaves as expected

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Corrupt the master file and two redundant copis with the same data and trigger implicit recovery on a storage with both M-out-of-N and CRC redundancy
      - Scenario 2: Corrupt three redundant copies with the same data and trigger implicit recovery on a storage with both M-out-of-N and CRC redundancy
      - Scenario 3: Corrupt all but one redundant file after opening with OpenFileReadOnly on a storage with no CRC redundancy
      - Scenario 4: Corrupt all but one redundant file after opening with OpenFileReadWrite on a storage with no CRC redundancy
      - Scenario 5: Corrupt all redundant files after opening with OpenFileReadOnly on a storage with no CRC redundancy
      - Scenario 6: Corrupt all redundant files after opening with OpenFileReadWrite on a storage with no CRC redundancy
      - Scenario 7: Corrupt one redundant file, call SyncToFile and check if implicitly recovered files were persisted with OpenFileReadWrite
      - Scenario 8: Corrupt one redundant file, call OpenFileReadWrite, close the accessor and check if implicitly recovered files were persisted
      - Scenario 9: Corrupt one redundant file, call OpenFileReadOnly, close the accessor and check if implicitly recovered files were persisted
      - Scenario 10: Corrupt one redundant file, call ReadLine with a delimiter in the file, close the accessor and check if implicitly recovered files were persisted
      - Scenario 11: Corrupt one redundant file, call ReadLine with no delimiter in the file, close the accessor and check if implicitly recovered files were persisted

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

                  UpdateStrategy: KEEP_EXISTING

                  Port type: Read-write

                  Redundancy: REDUNDANT

                  RedundancyHandling: M_OUT_OF_N & CHECKSUM_CRC

                  M/N: 2/3

                  CRC: ETHERNET(32)

                   ========  =======================================================  ===================
                   Filename  Initial content file path                                Initial content
                   ========  =======================================================  ===================
                   File1     /opt/vrte/apps/BtFsImplicitRecovery/per/initFiles/init1  Initial content
                   File2     /opt/vrte/apps/BtFsImplicitRecovery/per/initFiles/init1  Initial content
                   ========  =======================================================  ===================

                - Name: FileStorage2

                  UpdateStrategy: KEEP_EXISTING

                  Port type: Read-write

                  Redundancy: REDUNDANT

                  RedundancyHandling: M_OUT_OF_N

                  M/N: 2/3

                   ========  =======================================================  ===================
                   Filename  Initial content file path                                Initial content
                   ========  =======================================================  ===================
                   File1     /opt/vrte/apps/BtFsImplicitRecovery/per/initFiles/init1  Initial content
                   File2     /opt/vrte/apps/BtFsImplicitRecovery/per/initFiles/init1  Initial content
                   File3     /opt/vrte/apps/BtFsImplicitRecovery/per/initFiles/init1  Initial content
                   File4     /opt/vrte/apps/BtFsImplicitRecovery/per/initFiles/init1  Initial content
                   File5     /opt/vrte/apps/BtFsImplicitRecovery/per/initFiles/init1  Initial content
                   File6     /opt/vrte/apps/BtFsImplicitRecovery/per/initFiles/init1  Initial content
                   File7     /opt/vrte/apps/BtFsImplicitRecovery/per/initFiles/init1  Initial content
                   ========  =======================================================  ===================

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtFsImplicitRecovery/var``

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

              -  ``inFss1 = InstanceSpecifier::Create("FileStorage1")``

           **Expected Result**

              Function is successful

        #. Install "FileStorage1"

           **Description**

              Install "FileStorage1" by calling the following function:

              -  ``OpenFileStorage("FileStorage1")``

           **Expected Result**

              Function is successful


   - Scenario 1: Corrupt the master file and two redundant copies with the same data and trigger implicit recovery on a storage with both M-out-of-N and CRC redundancy

        The intention of this test is to verify that implicit recovery is able to recover a file with one redundant file
        having a CRC match, even if there are more than M identical copies with different content.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt "File1" master and 2 redundant copies by writing into it with non-ara::per functionality

           **Description**

              Write over the contents of "File1" master file and redundant copies 1 & 2 to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File1" master and redundant copies' content is different to the original content

        #. Open "FileStorage1"

           **Description**

              Call ``fs1 = OpenFileStorage(insFs1)``

           **Expected Result**

              Function returns successfully

        #. Open "File1"

           **Description**

              Call ``readWriteAccessor = fs1->OpenFileReadWrite("File1")``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Check that implicit recovery fails to recover the file

           **Description**

              Call ``readWriteAccessor->ReadText()``

           **Expected Result**

              The function returns successfully with the content "Initial content"


   - Scenario 2: Corrupt three redundant copies with the same data and trigger implicit recovery on a storage with both M-out-of-N and CRC redundancy

        The intention of this test is to verify that implicit recovery is able to recover a file with the master file
        having a CRC match, even if there are more than M identical copies with different content.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt three redundant copies of "File2" by writing into it with non-ara::per functionality

           **Description**

              Write over the contents of the "File2" redundant copies 1, 2 and 3 to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File2" redundant copies' 1, 2 and 3 content is different to the original content

        #. Open "FileStorage1"

           **Description**

              Call ``fs1 = OpenFileStorage(insFs1)``

           **Expected Result**

              Function returns successfully

        #. Open "File2"

           **Description**

              Call ``readWriteAccessor = fs1->OpenFileReadWrite("File2")``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Check that implicit recovery fails to recover the file

           **Description**

              Call ``readWriteAccessor->ReadText()``

           **Expected Result**

              The function returns successfully with the content "Initial content"


      - Scenario 3: Corrupt master and all but one redundant file after opening with OpenFileReadOnly on a storage with no CRC redundancy

        The intention of this test is to verify that on a filesystem with only M-out-of-N redundancy, if there are
        fewer than M identical copies when using a ``ReadAccessor``, ``PerErrc::kValidationFailed`` is returned. 

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt the master file and two redundant copies of "File1" by writing random data into it with non-ara::per functionality

           **Description**

              Write over the contents of the "File1" master file and redundant copies 1 and 2 to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File1" master file and redundant copies' 1 and 2 content is different to the original content

        #. Open "FileStorage2"

           **Description**

              Call ``fs2 = OpenFileStorage(insFs2)``

           **Expected Result**

              Function returns successfully

        #. Open "File1" with OpenFileReadOnly

           **Description**

              Call ``readAccessor = fs2->OpenFileReadOnly("File1")``

           **Expected Result**

              The function fails with error code ``PerErrc::kValidationFailed``

      - Scenario 4: Corrupt master and all but one redundant file after opening with OpenFileReadWrite on a storage with no CRC redundancy

        The intention of this test is to verify that on a filesystem with only M-out-of-N redundancy, if there are
        fewer than M identical copies when using a ``ReadWriteAccessor``, ``PerErrc::kValidationFailed`` is returned. 

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt the master file and two redundant copies of "File2" by writing random data into it with non-ara::per functionality

           **Description**

              Write over the contents of the "File2" master file and redundant copies 1 and 2 to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File2" master file and redundant copies' 1 and 2 content is different to the original content

        #. Open "FileStorage2"

           **Description**

              Call ``fs2 = OpenFileStorage(insFs2)``

           **Expected Result**

              Function returns successfully

        #. Open "File2" with OpenFileReadWrite

           **Description**

              Call ``readWriteAccessor = fs2->OpenFileReadWrite"File2")``

           **Expected Result**

              The function fails with error code ``PerErrc::kValidationFailed``


      - Scenario 5: Corrupt all redundant files after opening with OpenFileReadOnly on a storage with no CRC redundancy

        The intention of this test is to verify that on a filesystem with only M-out-of-N redundancy, if there are
        fewer than M identical copies when using a ``ReadAccessor``, ``PerErrc::kValidationFailed`` is returned. 

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt three redundant copies of "File3" by writing random data into it with non-ara::per functionality

           **Description**

              Write over the contents of the "File3" redundant copies 1, 2 and 3 to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File3" redundant copies' 1, 2 and 3 content is different to the original content

        #. Open "FileStorage2"

           **Description**

              Call ``fs2 = OpenFileStorage(insFs2)``

           **Expected Result**

              Function returns successfully

        #. Open "File3" with OpenFileReadOnly

           **Description**

              Call ``readAccessor = fs2->OpenFileReadOnly("File3")``

           **Expected Result**

              The function fails with error code ``PerErrc::kValidationFailed``


      - Scenario 6: Corrupt all redundant files after opening with OpenFileReadWrite on a storage with no CRC redundancy
        
        The intention of this test is to verify that on a filesystem with only M-out-of-N redundancy, if there are
        fewer than M identical copies when using a ``ReadWriteAccessor``, ``PerErrc::kValidationFailed`` is returned. 

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt three redundant copies of "File4" by writing random data into it with non-ara::per functionality

           **Description**

              Write over the contents of the "File4" redundant copies 1, 2 and 3 to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File4" redundant copies' 1, 2 and 3 content is different to the original content

        #. Open "FileStorage2"

           **Description**

              Call ``fs2 = OpenFileStorage(insFs2)``

           **Expected Result**

              Function returns successfully

        #. Open "File4" with OpenFileReadWrite

           **Description**

              Call ``readWriteAccessor = fs2->OpenFileReadWrite("File4")``

           **Expected Result**

              The function fails with error code ``PerErrc::kValidationFailed``


      - Scenario 7: Corrupt one redundant file, call SyncToFile and check if implicitly recovered files were persisted with OpenFileReadWrite

        The intention of this test is to verify that calling ``SyncToFile`` persists recovered corrupted files, even if
        no data has been written to the file buffer by the caller.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt one redundant copy of "File5" by writing random data into it with non-ara::per functionality

           **Description**

              Write over the contents of the "File5" redundant copy 1 to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File5" redundant copy 1 content is different to the original content

        #. Open "FileStorage2"

           **Description**

              Call ``fs2 = OpenFileStorage(insFs2)``

           **Expected Result**

              Function returns successfully

        #. Open "File5" with OpenFileReadWrite

           **Description**

              Call ``readWriteAccessor = fs2->OpenFileReadWrite("File5")``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call ReadText to trigger implicit recovery

           **Description**

              Call ``readWriteAccessor->ReadText()``

           **Expected Result**

              The function returns successfully with the content "Initial content"

        #. Call SyncToFile to persist the file contents to physical storage

           **Description**

              Call ``readWriteAccessor->SyncToFile()``

           **Expected Result**

              The function returns successfully

        #. Check that all of the files have the expected content

           **Description**

              Read the contents of the files in the following paths:

              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File5/master
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File5/1
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File5/2
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File5/master

           **Expected Result**

              The content of all files matches the string "Initial content"


      - Scenario 8: Corrupt one redundant file, call OpenFileReadWrite, close the accessor and check if implicitly recovered files were persisted

        The intention of this test is to verify that closing a ReadWriteAccessor persists recovered corrupted files,
        even if no data has been written into the buffer by the caller.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt one redundant copy of "File6" by writing random data into it with non-ara::per functionality

           **Description**

              Write over the contents of the "File6" redundant copy 2 to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File6" redundant copy 1 content is different to the original content

        #. Open "FileStorage2"

           **Description**

              Call ``fs2 = OpenFileStorage(insFs2)``

           **Expected Result**

              Function returns successfully

        #. Open "File6" with OpenFileReadWrite

           **Description**

              Call ``readWriteAccessor = fs2->OpenFileReadWrite("File6")``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call ReadText to trigger implicit recovery

           **Description**

              Call ``readWriteAccessor->ReadText()``

           **Expected Result**

              The function returns successfully with the content "Initial content"

        #. Close the file accessor

           **Description**

              Close the file accessor by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Check that all of the files have the expected content

           **Description**

              Read the contents of the files in the following paths:

              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File6/master
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File6/1
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File6/2
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File6/master

           **Expected Result**

              The content of all files matches the string "Initial content"


      - Scenario 9: Corrupt one redundant file, call OpenFileReadOnly, close the accessor and check if implicitly recovered files were persisted

        The intention of this test is to verify that closing a ReadWriteAccessor persists recovered corrupted files,
        even if no data has been written into the buffer by the caller.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt one redundant copy of "File7" by writing random data into it with non-ara::per functionality

           **Description**

              Write over the contents of the "File7" redundant copy 2 to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File7" redundant copy 1 content is different to the original content

        #. Open "FileStorage2"

           **Description**

              Call ``fs2 = OpenFileStorage(insFs2)``

           **Expected Result**

              Function returns successfully

        #. Open "File7" with OpenFileReadOnly

           **Description**

              Call ``readAccessor = fs2->OpenFileReadOnly("File7")``

           **Expected Result**

              Valid ``readAccessor`` object is returned

        #. Call ReadText to trigger implicit recovery

           **Description**

              Call ``readWriteAccessor->ReadText()``

           **Expected Result**

              The function returns successfully with the content "Initial content"

        #. Close the file accessor

           **Description**

              Close the file accessor by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Check that all of the files have the expected content

           **Description**

              Read the contents of the files in the following paths:

              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/master
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/1
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/2
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/master

           **Expected Result**

              The content of all files matches the string "Initial content"

      - Scenario 10: Corrupt one redundant file, call ReadLine with a delimiter in the file, close the accessor and check if implicitly recovered files were persisted

            #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt one redundant copy of "File7" by writing random data into it with non-ara::per functionality

           **Description**

              Write over the contents of the "File7" redundant copy 2 to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File7" redundant copy 2 content is different to the original content

        #. Open "FileStorage2"

           **Description**

              Call ``fs2 = OpenFileStorage(insFs2)``

           **Expected Result**

              Function returns successfully

        #. Open "File7" with OpenFileReadOnly

           **Description**

              Call ``readAccessor = fs2->OpenFileReadOnly("File7")``

           **Expected Result**

              Valid ``readAccessor`` object is returned

        #. Call ReadLine to trigger implicit recovery

           **Description**

              Call ``fileReadWriteAccessor->ReadLine(' ')``

           **Expected Result**

              The function returns successfully with the content "Initial"

        #. Check that all of the files have the expected content

                   **Description**

                      Read the contents of the files in the following paths:

                      - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/master
                      - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/1
                      - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/2
                      - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/master

                   **Expected Result**

                      The content of all files matches the string "Initial content", apart from
                      File7/2 which should not match.

        #. Call SyncToFile to persist the file contents to physical storage

           **Description**

              Call ``readWriteAccessor->SyncToFile()``

           **Expected Result**

              The function returns successfully

        #. Close the file accessor

           **Description**

              Close the file accessor by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The file accessor is closed

        #. Check that all of the files have the expected content

           **Description**

              Read the contents of the files in the following paths:

              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/master
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/1
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/2
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/master

           **Expected Result**

              The content of all files matches the string "Initial content"


      - Scenario 11: Corrupt one redundant file, call ReadLine with no delimiter in the file, close the accessor and check if implicitly recovered files were persisted

            #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt one redundant copy of "File7" by writing random data into it with non-ara::per functionality

           **Description**

              Write over the contents of the "File7" redundant copy 2 to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File7" redundant copy 2 content is different to the original content

        #. Open "FileStorage2"

           **Description**

              Call ``fs2 = OpenFileStorage(insFs2)``

           **Expected Result**

              Function returns successfully

        #. Open "File7" with OpenFileReadOnly

           **Description**

              Call ``readAccessor = fs2->OpenFileReadOnly("File7")``

           **Expected Result**

              Valid ``readAccessor`` object is returned

        #. Call ReadLine to trigger implicit recovery

           **Description**

              Call ``fileReadWriteAccessor->ReadLine()``

           **Expected Result**

              The function returns successfully with the content "Initial content"

        #. Check that all of the files have the expected content

                   **Description**

                      Read the contents of the files in the following paths:

                      - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/master
                      - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/1
                      - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/2
                      - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/master

                   **Expected Result**

                      The content of all files matches the string "Initial content", apart from
                      File7/2 which should not match.

        #. Call SyncToFile to persist the file contents to physical storage

           **Description**

              Call ``readWriteAccessor->SyncToFile()``

           **Expected Result**

              The function returns successfully

        #. Close the file accessor

           **Description**

              Close the file accessor by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The file accessor is closed

        #. Check that all of the files have the expected content

           **Description**

              Read the contents of the files in the following paths:

              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/master
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/1
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/2
              - /opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/File7/master

           **Expected Result**

              The content of all files matches the string "Initial content"

   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtFsImplicitRecovery`` and execute ``BtFsImplicitRecovery``

         **Expected Result**

            - Output: ``Execution of the binary './BtFsImplicitRecovery' with filter '*' was successful``
            - File ``BtFsImplicitRecovery.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtFsImplicitRecovery_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 11 tests.``
