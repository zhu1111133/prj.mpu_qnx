.. test_spec:: BtGetSwClusterList
   :id: TS_BINARY_GET_SW_CLUSTER_LIST
   :status: accepted
   :tests: PUB_FLATCFG, SB_LIB_FLATCFG, VRTE_SWS_FLATCFG_00104, VRTE_SWS_FLATCFG_00100
   :satisfied_by: TR_BINARY_GET_SW_CLUSTER_LIST

   **Test Design**

      The following scenarios have been identified and will be tested:

      - Scenario 1: Attempt getSWCL with missing environment variable for config path, expect failure
      - Scenario 2: Attempt getSWCL with write-only config directory, expect failure
      - Scenario 3: Attempt getSWCL with config files for 2 processes, expect failure

      - Scenario 4: Call getSWCL with config files names containing single character process and config names, expect names are accepted
      - Scenario 5: Call getSWCL with config files names containing process and config names with invalid UTF-8, expect names are accepted **Not applicable to QNX**
      - Scenario 6: Call getSWCL with config files with legal and illegal file ending, expect illegal file is filtered out
      - Scenario 7: Call getSWCL with config files with recognised and unrecognised process names, expect unrecognised file to be filtered out
      - Scenario 8: Call getSWCL with config files names containing FC names matching and extending real FC name, expect extended file is filtered out
      - Scenario 9: Call getSWCL with various config files, expect that all are recognised correctly
      - Scenario 10: Call getSWCL with empty config file directory, expect empty list is returned

      Used methods to determine the test content:

      - Requirement based test
      - Interface test
      - Scenario testing

   **Test Details**

      - Scenario Test Preparation: Setup test folder

         This "Scenario" handles the preparation that is identical for all other scenarios.

         #. Delete existing test application data directory

            **Description**

               Delete directory ``./configs``.

            **Expected Result**

               Directory is successfully deleted.

         #. Created test application data directory

            **Description**

               Create directory ``./configs`` to store application data generated during test run.

            **Expected Result**

               Directory is successfully created.

      - Scenario 1: Attempt getSWCL with missing environment variable for config path, expect failure

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully.

         #. Create config file

            **Description**

               Create config file ``"/test__TEST_flatcfg.bin"`` in test application data directory.

            **Expected Result**

               File created successfully.

         #. Unset config path environment variable

            **Description**

               Call ``unsetenv(envName)`` where ``envName`` is the name of the environment variable whose value is the
               config directory path.

            **Expected Result**

               Environment variable unset successfully.

         #. Get list of existing config file names

            **Description**

               Call ``getSwClusterList()``.

            **Expected Result**

               Failure with error code ``kInvalidConfigPath``.

         #. Re-set config path environment variable

            **Description**

               Call ``setenv(envName, envValue, 1)`` where ``envName`` and ``envValue`` are the original name and value
               of the environment variable we unset above.

            **Expected Result**

               Environment variable set successfully.

      - Scenario 2: Attempt getSWCL with write-only config directory, expect failure

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully.

         #. Create config file

            **Description**

               Create config file ``"/test__TEST_flatcfg.bin`` in test application data directory.

            **Expected Result**

               File created successfully.

         #. Save current permissions for test application data directory (a.k.a. config directory)

            **Description**

               Use ``stat`` function and struct to save current permissions for config directory.

            **Expected Result**

               Permissions obtained successfully.

         #. Make config directory write-only

            **Description**

               Use ``chmod`` to make config directory write-only for USR, GRP, and OTH.

            **Expected Result**

               File permissions changed successfully.

         #. Get list of existing config file names

            **Description**

               Call ``getSwClusterList()``.

            **Expected Result**

               Failure with error code ``kFileAccessError``. TODO: maybe change after running test

         #. Restore original permissions for config directory

            **Description**

               Use ``chmod`` to restore saved permissions to config directory.

            **Expected Result**

               Permissions restored successfully.

      - Scenario 3: Attempt getSWCL with config files for 2 processes, expect failure

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully.

         #. Create two files for two difference processes in the same functional cluster

            **Description**

               Create config files ``"/test_proc1__TEST_flatcfg.bin"`` and ``"/test_proc2__TEST_flatcfg.bin"`` in test
               application data directory.

            **Expected Result**

               Files created successfully.

         #. Get list of existing config file names

            **Description**

               Call ``getSwClusterList()``.

            **Expected Result**

               Failure with error code ``kMultipleProcessesInPath``.

      - Scenario 4: Call getSWCL with config files names containing single character process and config names, expect
                    names are accepted

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully.

         #. Create config file

            **Description**

               Create config file ``"/p_r__C_flatcfg.bin"`` in test application data directory.

            **Expected Result**

               File created successfully.

         #. Get list of existing config file names

            **Description**

               Call ``getSwClusterList()``.

            **Expected Result**

               List created successfully, with ``"C"`` being the only element.

      - Scenario 5: Call getSWCL with config files names containing process and config names with invalid UTF-8, expect
                    names are accepted

         .. note::
            This test cannot be run on QNX because the QNX disk filesystem does not allow file paths with invalid UTF-8
            codepoints, meaning that creation of the config files in the first place is impossible. This also likely
            means that this issue cannot affect QNX. Link:
            https://www.qnx.com/developers/docs/7.1/#com.qnx.doc.neutrino.user_guide/topic/files_Filename_rules.html


         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully.

         #. Create config files with names containing invalid UTF-8 codepoints

            **Description**

               Create config files in test application data directory of the format ``"/test__<?>_flatcfg.bin"`` where
               ``<?>`` is replaced with the following:

                  - ``"\xc3\x28"``, invalid 2 octet sequence
                  - ``"\xa0\xa1"``, invalid sequence identifier
                  - ``"\xe2\x28\xa1"``, invalid 3 octet sequence (in 2nd octet)
                  - ``"\xe2\x82\x28"``, invalid 3 octet sequence (in 3rd octet)
                  - ``"\xf0\x28\x8c\xbc"``, invalid 4 octet sequence (in 2nd octet)
                  - ``"\xf0\x90\x28\xbc"``, invalid 4 octet sequence (in 3rd octet)
                  - ``"\xf0\x28\x8c\x28"``, invalid 4 octet sequence (in 4th octet)

            **Expected Result**

               Files created successfully.

         #. Get list of existing config file names

            **Description**

               Call ``getSwClusterList()``.

            **Expected Result**

               List created successfully, with contents matching list of ``<?>`` values from previous step.

      - Scenario 6: Call getSWCL with config files with legal and illegal file ending, expect illegal file is filtered out

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully.

         #. Create two config files, one with legal file ending, and one with illegal file ending

            **Description**

               Create config files ``"/test__LEGAL_flatcfg.bin"`` and ``"/test__ILLEGAL_bad.bin`` in test application
               data directory.

            **Expected Result**

               Files created successfully.

         #. Get list of existing config file names

             **Description**

                Call ``getSwClusterList()``.

             **Expected Result**

                List created successfully, with ``"LEGAL"`` being the only element.

      - Scenario 7: Call getSWCL with config files with recognised and unrecognised process names, expect unrecognised
                    file is filtered out

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully.

         #. Create two config files, one with recognised process name, and one with unrecognised process name

            **Description**

               Create config files ``"/test__Good_flatcfg.bin"`` and ``"/hmm_Bad_flatcfg.bin"`` in test application data
               directory.

            **Expected Result**

               Files created successfully.

         #. Get list of existing config file names

            **Description**

               Call ``getSwClusterList()``.

            **Expected Result**

               List created successfully, with ``"Good"`` being the only element.

      - Scenario 8: Call getSWCL with config files names containing FC names matching and extending real FC name, expect extended file is filtered out

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully.

         #. Create two config files, one with real FC name, and one with extended FC name

            **Description**

               Create config files ``"/test__Good_flatcfg.bin"`` and ``"/tester__Bad_flatcfg.bin"`` in test application data
               directory.

            **Expected Result**

               Files created successfully.

         #. Get list of existing config file names

            **Description**

               Call ``getSwClusterList()``.

            **Expected Result**

               List created successfully, with ``"Good"`` being the only element.

      - Scenario 9: Call getSWCL with various config files, expect that all are recognised correctly

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully.

         #. Create config files

            **Description**

               Create config files in test application data directory of the format ``"/test__<?>_flatcfg.bin"`` where
               ``<?>`` is replaced with the following:

                  - ``"SWCL3_long"``
                  - ``"SWCL2_very_long"``
                  - ``"SWCL7_flatcfg"``
                  - ``"flatcfg_SWCL13"``

            **Expected Result**

               Files created successfully.

         #. Get list of existing config file names

            **Description**

               Call ``getSwClusterList()``.

            **Expected Result**

               List created successfully, with contents matching list of ``<?>`` values from previous step.

      - Scenario 10: Call getSWCL with empty config file directory, expect empty list is returned

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully.

         #. Get list of existing config file names

            **Description**

               Call ``getSwClusterList()``.

            **Expected Result**

               List created successfully containing no elements (i.e. empty).
