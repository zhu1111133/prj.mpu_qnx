.. test_spec:: BtLoad
   :id: TS_BINARY_LOAD
   :status: accepted
   :tests: PUB_FLATCFG, SB_LIB_FLATCFG,
           VRTE_SWS_FLATCFG_00002, VRTE_SWS_FLATCFG_00005, VRTE_SWS_FLATCFG_00006,
           VRTE_SWS_FLATCFG_00100, VRTE_SWS_FLATCFG_00105
   :satisfied_by: TR_BINARY_LOAD

   **Test Design**

      The following scenarios have been identified and will be tested:

      - Scenario 1: Attempt to load non-existent SWCL name -> kInvalidSWCLName error
      - Scenario 2: Attempt to load existing SWCL name pointing to non-existent file -> kFileNotFound error
      - Scenario 3: Attempt to load existing SWCL name pointing to write-only file (EACCESS) -> kFileAccessError error
      - Scenario 4: Attempt to load empty config file -> kFileEmpty error
      - Scenario 5: Attempt to load config file structured for buffer overflow -> kInvalidBinaryFormat error
      - Scenario 6: Attempt to load config file with wrong FC name in binary -> kBadName error
      - Scenario 7: Attempt to load config file with wrong major version in binary -> kBadVersionMajor error
      - Scenario 8: Attempt to load config file with wrong minor version in binary -> kBadVersionMinor error
      - Scenario 9: Load config file and compare FC name/version, expect matches generated header constants
      - Scenario 10: Load config file, modify FC name in binary, reload file, expect failure second time -> kBadName error

      Used methods to determine the test content:

      - Requirement based testing
      - Interface testing
      - Scenario testing


   **Test Details**

      - Scenario Test Preparation: Setup binary files

        This "scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              The following **output** files shall be made available for all test scenarios, compiled using the command
              ``flatc --vrte-extension --binary {{input.fbs}} {{input.json}}``:

              +------------------+-----------------------------+----------------------------+
              | Input FBS File   | Input JSON File             | Output File                |
              +==================+=============================+============================+
              | test_flatcfg.fbs | test__GOOD_flatcfg.json     | test__GOOD_flatcfg.bin     |
              +------------------+-----------------------------+----------------------------+
              | test_flatcfg.fbs | test__BAD_NAME_flatcfg.json | test__BAD_NAME_flatcfg.bin |
              +------------------+-----------------------------+----------------------------+
              | test_flatcfg.fbs | test__BAD_VMAJ_flatcfg.json | test__BAD_VMAJ_flatcfg.bin |
              +------------------+-----------------------------+----------------------------+
              | test_flatcfg.fbs | test__BAD_VMIN_flatcfg.json | test__BAD_VMIN_flatcfg.bin |
              +------------------+-----------------------------+----------------------------+

              The term "made available" in this case means placed in the directory referenced by the environment
              variable ``ECUCFG_ENV_VAR_ROOTFOLDER``.

           **Expected Result**

              Directory referenced by the environment variable ``ECUCFG_ENV_VAR_ROOTFOLDER`` contains the output files
              referenced above.

        #. Delete other files

           **Description**

              All files not mentioned in the list of output files above that reside in the directory referenced by the
              environment variable ``ECUCFG_ENV_VAR_ROOTFOLDER`` shall be removed.

           **Expected Result**

              Directory referenced by the environment variable ``ECUCFG_ENV_VAR_ROOTFOLDER`` contains **only** the
              output files referenced above.


      - Scenario 1: Attempt to load non-existent SWCL name -> kInvalidSWCLName error

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Get list of existing config file names

           **Description**

              Call ``FlatCfg::getSwClusterList()``.

           **Expected Result**

              List created successfully, and does not contain the string ``"NON_EXISTENT"``.

        #. Attempt to load non-existent SWCL name

           **Description**

              Call ``FlatCfg::load("NON_EXISTENT")``.

           **Expected Result**

              Failure with error code ``kInvalidSWCLName``.


      - Scenario 2: Attempt to load existing SWCL name pointing to non-existent file -> kFileNotFound error

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Create config file to be checked

           **Description**

              Create file with name ``"test__DELETE_flatcfg.bin"`` in directory referenced by environment variable
              ``ECUCFG_ENV_VAR_ROOTFOLDER``.

           **Expected Result**

              File created successfully.

        #. Get list of existing config file names

           **Description**

              Call ``FlatCfg::getSwClusterList()``.

           **Expected Result**

              List created successfully, and contains the string ``"DELETE"``.

        #. Delete created config file

           **Description**

              Delete file with name ``"test__DELETE_flatcfg.bin"`` in directory referenced by environment variable
              ``ECUCFG_ENV_VAR_ROOTFOLDER``.

           **Expected Result**

              File deleted successfully.

        #. Attempt to load SWCL name corresponding to deleted file

           **Description**

              Call ``FlatCfg::load("DELETE")``.

           **Expected Result**

              Failure with error code ``kFileNotFound``.


      - Scenario 3: Attempt to load existing SWCL name pointing to write-only file (EACCESS) -> kFileAccessError error

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Create and write data to config file to be checked

           **Description**

              Create file with name ``"test__WRITE_ONLY_flatcfg.bin"`` and with contents
              ``"test file data that won't get loaded"`` in directory referenced by environment variable
              ``ECUCFG_ENV_VAR_ROOTFOLDER``.

           **Expected Result**

              File created and written to successfully.

        #. Make file write-only

           **Description**

              Call ``chmod({{path}}, S_IWUSR | S_IWGRP | S_IWOTH)`` where ``{{path}}`` is the path of the file created
              in the previous step.

           **Expected Result**

              Call succeeds with return value ``0``.

        #. Get list of existing config file names

           **Description**

              Call ``FlatCfg::getSwClusterList()``.

           **Expected Result**

              List created successfully, and contains the string ``"WRITE_ONLY"``.

        #. Attempt to load SWCL name corresponding to write-only file

           **Description**

              Call ``FlatCfg::load("WRITE_ONLY")``.

           **Expected Result**

              Failure with error code ``kFileAccessError``.


      - Scenario 4: Attempt to load empty config file -> kFileEmpty error

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Create empty config file to be checked

           **Description**

              Create file with name ``"test__EMPTY_flatcfg.bin"`` in directory referenced by environment variable
              ``ECUCFG_ENV_VAR_ROOTFOLDER``.

           **Expected Result**

              File created successfully.

        #. Get list of existing config file names

           **Description**

              Call ``FlatCfg::getSwClusterList()``.

           **Expected Result**

              List created successfully, and contains the string ``"EMPTY"``.

        #. Attempt to load SWCL name corresponding to empty file

           **Description**

              Call ``FlatCfg::load("EMPTY")``.

           **Expected Result**

              Failure with error code ``kFileEmpty``.


      - Scenario 5: Attempt to load config file structured for buffer overflow -> kInvalidBinaryFormat error

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Create and write data to config file to be checked

           **Description**

              Create file with name ``"test__MALICIOUS_flatcfg.bin"`` and with contents ``"\0\0\0a"`` in directory
              referenced by environment variable ``ECUCFG_ENV_VAR_ROOTFOLDER``.

           **Expected Result**

              File created and written to successfully.

        #. Get list of existing config file names

           **Description**

              Call ``FlatCfg::getSwClusterList()``.

           **Expected Result**

              List created successfully, and contains the string ``"MALICIOUS"``.

        #. Attempt to load SWCL name corresponding to malicious file

           **Description**

              Call ``FlatCfg::load("MALICIOUS")``.

           **Expected Result**

              Failure with error code ``kInvalidBinaryFormat``.


      - Scenario 6: Attempt to load config file with wrong FC name in binary -> kBadName error

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Get list of existing config file names

           **Description**

              Call ``FlatCfg::getSwClusterList()``.

           **Expected Result**

              List created successfully, and contains the string ``"BAD_NAME"``.

        #. Attempt to load SWCL name corresponding to valid file with wrong value for FC name in binary

           **Description**

              Call ``FlatCfg::load("BAD_NAME")``.

           **Expected Result**

              Failure with error code ``kBadName``.


      - Scenario 7: Attempt to load config file with wrong major version in binary -> kBadVersionMajor error

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Get list of existing config file names

           **Description**

              Call ``FlatCfg::getSwClusterList()``.

           **Expected Result**

              List created successfully, and contains the string ``"BAD_VMAJ"``.

        #. Attempt to load SWCL name corresponding to valid file with wrong value for major version in binary

           **Description**

              Call ``FlatCfg::load("BAD_VMAJ")``.

           **Expected Result**

              Failure with error code ``kBadVersionMajor``.


      - Scenario 8: Attempt to load config file with wrong minor version in binary -> kBadVersionMinor error

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Get list of existing config file names

           **Description**

              Call ``FlatCfg::GetSwClusterList()``.

           **Expected Result**

              List created successfully, and contains the string ``"BAD_VMIN"``.

        #. Attempt to load SWCL name corresponding to valid file name with wrong value for minor version in binary

           **Description**

              Call ``FlatCfg::load("BAD_VMIN")``.

           **Expected Result**

              Failure with error code ``kBadVersionMinor``.


      - Scenario 9: Load config file and compare FC name/version, expect matches generated header constants

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Get list of existing config file names

           **Description**

              Call ``FlatCfg::getSwClusterList()``.

           **Expected Result**

              List created successfully, and contains the string ``"GOOD"``.

        #. Attempt to load SWCL name corresponding to good file

           **Description**

              Call ``FlatCfg::load("GOOD")``.

           **Expected Result**

              Success.

        #. Check parsed binary values

           **Description**

              Execute ``ptr = GetTest(res->get())`` where ``res`` is result of previous step, and perform the following
              comparisons:

              - ``ptr->functionCluster() != nullptr``
              - ``ptr->functionCluster() == flatbuffers::vrte::TEST::name()``
              - ``ptr->versionMajor() == flatbuffers::vrte::TEST::versionMajor()``
              - ``ptr->versionMinor() == flatbuffers::vrte::TEST::versionMinor()``

           **Expected Result**

              All comparisons are successful.


      - Scenario 10: Load config file, modify FC name in binary, reload file, expect failure second time -> kBadName error

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation".

           **Expected Result**

              Scenario was executed successfully.

        #. Create and write data to config file to be checked

           **Description**

              Create file with name ``"test__ALTERED_flatcfg.bin"`` with contents of file ``"test__GOOD_flatcfg.bin"``
              in directory referenced by environment variable ``ECUCFG_ENV_VAR_ROOTFOLDER``.

           **Expected Result**

              File created and written to successfully.

        #. Get list of existing config file names

           **Description**

              Call ``FlatCfg::getSwClusterList()``.

           **Expected Result**

              List created successfully, and contains the string ``"ALTERED"``.

        #. Attempt to load SWCL name corresponding to created file

           **Description**

              Call ``FlatCfg::load("ALTERED")``.

           **Expected Result**

              Success.

        #. Modify FC name in binary

           **Description**

              Delete created file and recreate with same path but with contents of file ``"test__BAD_NAME_flatcfg.bin"``
              in directory referenced by environment variable ``ECUCFG_ENV_VAR_ROOTFOLDER``.

           **Expected Result**

              File deleted, created, and written to successfully.

        #. Attempt to load same file again

           **Description**

              Call ``FlatCfg::load("ALTERED")``.

           **Expected Result**

              Failure with error code ``kBadName``.

        - Scenario 11: Create and write two config files, attempt to open both. Expected result should be success.

            #. Prepare test environment

               **Description**

                  Execute scenario "Test Preparation".

               **Expected Result**

                  Scenario was executed successfully.

            #. Create and write data to config file A

               **Description**

                  Create file with name ``"test__MULTIPLEA_flatcfg.bin"`` with contents of file ``"test__GOOD_flatcfg.bin"``
                  in directory referenced by environment variable ``ECUCFG_ENV_VAR_ROOTFOLDER``.

               **Expected Result**

                  File created and written to successfully.

            #. Create and write data to config file B

               **Description**

                  Create file with name ``"test__MULTIPLEB_flatcfg.bin"`` with contents of file ``"test__GOOD_flatcfg.bin"``
                  in directory referenced by environment variable ``ECUCFG_ENV_VAR_ROOTFOLDER``.

               **Expected Result**

                  File created and written to successfully.

            #. Get list of existing config file names

               **Description**

                  Call ``FlatCfg::getSwClusterList()``.

               **Expected Result**

                  List created successfully, and contains the string ``"MULTIPLEA"`` and ``MULTIPLEB``.

            #. Attempt to load SWCL name corresponding to created file

               **Description**

                  Call ``FlatCfg::load("MULTIPLEA")`` and ``FlatCfg::load("MULTIPLEB")``.

               **Expected Result**

                  Success.

   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtLoad`` and run the executable.

         **Expected Result**

            - Output: ``Execution of the binary './BtLoad' with filter '*' was successful``
            - File ``BtLoad.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtRecoverFile_stdout.log`` was created and contains the lines ``[  PASSED  ] 10 tests.``
