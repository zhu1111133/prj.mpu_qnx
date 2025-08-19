.. test_spec:: FileStorage
   :id: TS_COMPONENT_FILESTORAGE
   :status: accepted
   :tests: SC_PER_FILE_STORAGE
   :satisfied_by: SCT_FILE_STORAGE_TESTFILE
   :tags: test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test validates the api and classes defined inside FileStorage component of persistency.

      Dependencies outside of component FileStorage :need:`SC_PER_FILE_STORAGE` are mocked
      and Valid Error Checks for fucntionalities under FileStorage are checked.

      Used Methods to determine the test content:

      - Interface test

   **Test Details**

    +-----------------------------------------------+--------------------------------------------------------------------------------------+-------------------------------------------------------------+
    |        **Test Case**                          |                        **Description**                                               |                   **Expected Result**                       |
    +===============================================+======================================================================================+=============================================================+
    | GetCurrentFileSizeAborts                      |     check ``FileStorage::GetCurrentFileSize()`` for abort                            |   the program aborts                                        |
    +-----------------------------------------------+--------------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetCurrentFileSize_FileNotExisting            |     check ``FileStorage::GetCurrentFileSize()`` for kFileNotFound failure            |   returns ara::per::PerrErrc::kFileNotFound                 |
    +-----------------------------------------------+--------------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetCurrentFileSize_IntegrityCorrupted         |     check ``FileStorage::GetCurrentFileSize()`` for kIntegrityCorrupted failure      |   returns ara::per::PerrErrc::kIntegrityCorrupted           |
    +-----------------------------------------------+--------------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetCurrentFileSize_PhysicalStorageFailure     |     check ``FileStorage::GetCurrentFileSize()`` for kPhysicalStorageFailure          |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+--------------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetCurrentFileSize_Success                    |     check ``FileStorage::GetCurrentFileSize()`` for success                          |   returns success                                           |
    +-----------------------------------------------+--------------------------------------------------------------------------------------+-------------------------------------------------------------+


   **Test Execution**

      #. **Description**

            Create folder ``/test/sct/file_storage_test`` on the target.

         **Expected Result**

            Folder exists on target.


      #. **Description**

            Copy the helper script from ``tests/VRTE_CT/file_storage_test/run.sh`` to ``/test/sct/file_storage_test`` on the target.

         **Expected Result**

           Script available on the target.


      #. **Description**

            Copy the test binary from ``_build_qnx_x86_64/tests/VRTE_CT/file_storage_test/file_storage_test`` to ``/test/sct/file_storage_test`` on the target.

         **Expected Result**

            Binary is available on the target.


      #. **Description**

            Login to the target and change to ``/test/sct/file_storage_test``.

         **Expected Result**

            Shell is open and current folder is ``/test/sct/file_storage_test``. ls shows the script and the binary.


      #. **Description**

            Execute the script ``./run.sh``.

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               [==========] Running 5 tests from 1 test case.
               [----------] Global test environment set-up.
               [----------] 5 tests from file_storage_test
               [ RUN      ] file_storage_test.GetCurrentFileSize_NotInitialized
               [       OK ] file_storage_test.GetCurrentFileSize_NotInitialized (10 ms)
               [ RUN      ] file_storage_test.GetCurrentFileSize_FileNotExisting
               [       OK ] file_storage_test.GetCurrentFileSize_FileNotExisting (4 ms)
               [ RUN      ] file_storage_test.GetCurrentFileSize_IntegrityCorrupted
               [       OK ] file_storage_test.GetCurrentFileSize_IntegrityCorrupted (1 ms)
               [ RUN      ] file_storage_test.GetCurrentFileSize_PhysicalStorageFailure
               [       OK ] file_storage_test.GetCurrentFileSize_PhysicalStorageFailure (2 ms)
               [ RUN      ] file_storage_test.GetCurrentFileSize_Success
               [       OK ] file_storage_test.GetCurrentFileSize_Success (2 ms)
               [----------] 5 tests from file_storage_test (25 ms total)
               [----------] Global test environment tear-down
               [==========] 5 tests from 1 test case ran. (39 ms total)
               [  PASSED  ] 5 tests.

               All tests were executed successfully!
