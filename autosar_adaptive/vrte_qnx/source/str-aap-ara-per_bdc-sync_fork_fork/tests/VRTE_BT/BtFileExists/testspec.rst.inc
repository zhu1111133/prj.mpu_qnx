.. test_spec:: BtFileExists
   :id: TS_BINARY_FILE_EXISTS
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00112, SWS_PER_00508, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01139, PER_TPS_MANI_01140,
           PER_TPS_MANI_01150, PER_TPS_MANI_01149, PER_TPS_MANI_01142,
           PER_TPS_MANI_01205, PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_FILE_EXISTS
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that the ``FileExists()`` function behaves as expected.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``FileExists()`` called on an empty file
      - Scenario 2: ``FileExists()`` called on an non-empty file
      - Scenario 3: ``FileExists()`` called on an non-existent file
      - Scenario 4: ``FileExists()`` called on a file where there is a CRC mismatch
      - Scenario 5: ``FileExists()`` called on a file of an incorrect structure

      The content of the files to be checked shall not be written using ara::per functionality to test the functions under test in isolation from other functionality.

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

                   Path: ``/opt/vrte/apps/BtFileExists/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   ========  ===============================================  ===================
                   Filename  Initial content file path                        Initial content
                   ========  ===============================================  ===================
                   File1     /opt/vrte/apps/BtFileExists/per/initFiles/init1
                   File2     /opt/vrte/apps/BtFileExists/per/initFiles/init2  0123456789
                   File3     /opt/vrte/apps/BtFileExists/per/initFiles/init3  Uncorrupted data
                   File4     /opt/vrte/apps/BtFileExists/per/initFiles/init2  0123456789
                   ========  ===============================================  ===================

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.

                   Note that the content of the files does not particularly matter as none of the test scenarios read the contents of any of the files.

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtFileExists/var``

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


      - Scenario 1: ``FileExists()`` called on an empty file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call FileExists on "File1"

           **Description**

              Call ``FileExists("File1")``

           **Expected Result**

              Function returns successfully with result ``true``


      - Scenario 2: ``FileExists()`` called on an non-empty file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call FileExists on "File2"

           **Description**

              Call ``FileExists("File2")``

           **Expected Result**

              Function returns successfully with result ``true``


      - Scenario 3: ``FileExists()`` called on an non-existent file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call FileExists on non-existent file "FileX"

           **Description**

              Call ``FileExists("FileX")``

           **Expected Result**

              Function returns successfully with result ``false``


      - Scenario 4: ``FileExists()`` called on a file where there is a CRC mismatch

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Corrupt "File3" by writing into it with non-ara::per functionality

           **Description**

              Write over the contents of "File3" to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File3" content is different to the original content

        #. Call FileExists on on "File3"

           **Description**

              Call ``FileExists("File3")``

           **Expected Result**

              Function returns successfully with result ``true``


      - Scenario 5: ``FileExists()`` called on a file of an incorrect structure

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Delete the file directory and replace it with a regular file

           **Description**

              Replace "File4" directory with a regular file using non-ara::per functionality

           **Expected Result**

              The path to "File4" points to a regular file, not a directory

        #. Call FileExists on on "File4"

           **Description**

              Call ``FileExists("File4")``

           **Expected Result**

              Function returns with error ``PerErrc::kPhysicalStorageFailure``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtFileExists`` and execute ``BtFileExists``

         **Expected Result**

            - Output: ``Execution of the binary './BtFileExists' with filter '*' was successful``
            - File ``BtFileExists.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtFileExists_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 4 tests.``
