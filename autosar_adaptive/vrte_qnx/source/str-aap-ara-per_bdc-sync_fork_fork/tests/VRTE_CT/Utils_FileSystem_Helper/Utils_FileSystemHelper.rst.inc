.. test_spec:: Utils_FileSystem_Helper
   :id: TS_COMPONENT_UTILS_FILE_SYSTEM_HELPER
   :status: accepted
   :tests: SC_PER_UTILS
   :satisfied_by: SCT_UTILS_FILESYSTEM_HELPER_TESTFILE
   :tags: test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test validates the api and classes defined inside Utils component of persistency.

      Dependencies outside of component Utils :need:`SC_PER_UTILS` are mocked
      and Valid Error Checks for fucntionalities under Utils are checked.

      Used Methods to determine the test content:

      - Interface test

   **Test Details**

    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    |        **Test Case**                          |                        **Description**                                          |                   **Expected Result**                       |
    +===============================================+=================================================================================+=============================================================+
    | GetFileSizeFails                              |     check ``Utils::FileSystemHelper::getFileSize()``  for failure               |   returns -1                                                |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetFileSizeSuccess                            |     check ``Utils::FileSystemHelper::getFileSize()`` for success                |   returns expected file size                                |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+

   **Test Execution**

      #. **Description**

            Create folder ``/test/sct/utils_filesystem_helper_test`` on the target.

         **Expected Result**

            Folder exists on target.


      #. **Description**

            Copy the helper script from ``tests/VRTE_CT/utils_filesystem_helper_test/run.sh`` to ``/test/sct/utils_filesystem_helper_test`` on the target.

         **Expected Result**

           Script available on the target.


      #. **Description**

            Copy the test binary from ``_build_qnx_x86_64/tests/VRTE_CT/utils_filesystem_helper_test`` to ``/test/sct/utils_filesystem_helper_test`` on the target.

         **Expected Result**

            Binary is available on the target.


      #. **Description**

            Login to the target and change to ``/test/sct/utils_filesystem_helper_test``.

         **Expected Result**

            Shell is open and current folder is ``/test/sct/utils_filesystem_helper_test``. ls shows the script and the binary.


      #. **Description**

            Execute the script ``./run.sh``.

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               [==========] Running 2 tests from 1 test case.
               [----------] Global test environment set-up.
               [----------] 2 tests from FileSystemHelper_SCT
               [ RUN      ] FileSystemHelper_SCT.getFileSize_fails
               [       OK ] FileSystemHelper_SCT.getFileSize_fails (13 ms)
               [ RUN      ] FileSystemHelper_SCT.getFileSize_success
               [       OK ] FileSystemHelper_SCT.getFileSize_success (7 ms)
               [----------] 2 tests from FileSystemHelper_SCT (23 ms total)
               [----------] Global test environment tear-down
               [==========] 2 tests from 1 test case ran. (30 ms total)
               [  PASSED  ] 2 tests

               All tests were executed successfully!
