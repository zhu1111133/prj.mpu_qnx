.. test_spec:: BtOpenFileStorage
   :id: TS_BINARY_OPEN_FILE_STORAGE
   :status: accepted
   :tests: SWS_PER_00116, SWS_PER_00265, SWS_PER_00266, SWS_PER_00267, SWS_PER_00382, SWS_PER_00385,
           SWS_PER_00507, SB_LIB_RB_PER, TPS_MANI_01000, TPS_MANI_01019, TPS_MANI_01020, TPS_MANI_01065, TPS_MANI_01079, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_OPEN_FILE_STORAGE

   **Test Design**

      This test verifies that the ``OpenFileStorage()`` function behaves as expected

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Call ``OpenFileStorage()`` with valid FileStorages
      - Scenario 2: Call ``OpenFileStorage()`` with a valid KeyValueStorage
      - Scenario 3: Call ``OpenFileStorage()`` with a non-existent FileStorage

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing

      .. note::
         This test only partially tests [:need:`SWS_PER_00265`] by verifying that the file is created after installation.
         The testing of the file being created on update shall be tested in a test intended for updates.

         This test does not cover ``PerErrc::kIntegrityCorrupted``, ``PerErrc::kValidationFailed`` or
         ``PerErrc::kPhysicalStorageFailure`` error return values, because they are either not errors returned
         by ``OpenFileStorage`` or impossible to implement in a binary test.


   **Test Details**

      - Test Preparation: Create the manifest
        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with following content:

              - AppDesign

                - FS

                  - Name: FileStorage1

                     Path: ``/opt/vrte/apps/BtOpenFileStorage/var/fs1``

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-write

                     ==========  =============  ============================================================  ================  ==============
                     Short name  File name      Initial content file path                                     Initial contents  UpdateStrategy
                     ==========  =============  ============================================================  ================  ==============
                     File1       IncorrectName  /opt/vrte/apps/BtOpenFileStorage/per/initFiles/incorrectInit  Some content      KEEP_EXISTING
                     File2       File2          /opt/vrte/apps/BtOpenFileStorage/per/initFiles/init2          0123456789        KEEP_EXISTING
                     ==========  =============  ============================================================  ================  ==============

                  - Name: FileStorage2

                     Path: ``/opt/vrte/apps/BtOpenFileStorage/var/fs2``

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-write

                     =============  =============  ====================================================  ================  ==============
                     Short name     File name      Initial content file path                             Initial contents  UpdateStrategy
                     =============  =============  ====================================================  ================  ==============
                     File4          File4          /opt/vrte/apps/BtOpenFileStorage/per/initFiles/init4  Initial content   KEEP_EXISTING
                     =============  =============  ====================================================  ================  ==============

                - KVS

                  - Name: KeyValueStorage1

                     MinimumSustainedSize: 0

                     Path: ``/opt/vrte/apps/BtOpenFileStorage/var/kvs1``

                     UpdateStrategy: KEEP_EXISTING

                     ============  =====  ==============
                     Name          Value  UpdateStrategy
                     ============  =====  ==============
                     Key1_i8       -127   KEEP_EXISTING
                     ============  =====  ==============

              - DeploymentData

                - FS

                  - Name: FileStorage1

                     Path: ``/opt/vrte/apps/BtOpenFileStorage/var/fs1``

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-write

                     ==========  =========  ====================================================  ================  ==============
                     Short name  File name  Initial content file path                             Initial contents  UpdateStrategy
                     ==========  =========  ====================================================  ================  ==============
                     File1       File1      /opt/vrte/apps/BtOpenFileStorage/per/initFiles/init1  Some content      KEEP_EXISTING
                     File3       File3      /opt/vrte/apps/BtOpenFileStorage/per/initFiles/init3                    KEEP_EXISTING
                     ==========  =========  ====================================================  ================  ==============

                  - Name: FileStorage2

                     Path: ``/opt/vrte/apps/BtOpenFileStorage/var/fs2``

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-write

                     =============  =============  ====================================================  ================  ==============
                     Short name     File name      Initial content file path                             Initial contents  UpdateStrategy
                     =============  =============  ====================================================  ================  ==============
                     File4          File4          /opt/vrte/apps/BtOpenFileStorage/per/initFiles/init4  Initial content   KEEP_EXISTING
                     =============  =============  ====================================================  ================  ==============

                - KVS

                  - Name: KeyValueStorage1

                     MinimumSustainedSize: 0

                     Path: ``/opt/vrte/apps/BtOpenFileStorage/var/kvs1``

                     UpdateStrategy: KEEP_EXISTING

                     ============  =====  ==============
                     Name          Value  UpdateStrategy
                     ============  =====  ==============
                     Key1_i8       -127   KEEP_EXISTING
                     ============  =====  ==============

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtOpenFileStorage/var``

           **Expected Result**

              No data is stored for the application

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful


      - Scenario 1: Call ``OpenFileStorage()`` with a valid FileStorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create an instance specifier for ``FileStorage1`` and ``FileStorage2``

           **Description**

              Create the instance specifier with the following function:

              -  ``insFs1 = InstanceSpecifier::Create("FileStorage1")``
              -  ``insFs2 = InstanceSpecifier::Create("FileStorage2")``

           **Expected Result**

              Function is successful

        #. Open FileStorage1 (Install manifest)

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful

        #. Verify the specified files are immediately available

           **Description**

              Read the contents of "File1" and "File2" with ara::per functionality

           **Expected Result**

              - "File1" has content "Some content"
              - "File2" has content "0123456789"
              - "File3" has no content

        #. Open FileStorage2

           **Description**

              Call ``OpenFileStorage(insFs2)``

           **Expected Result**

              Function is successful

        #. Verify the specified files are immediately available

           **Description**

              Read the contents of "File4" with ara::per functionality

           **Expected Result**

              - "File4" has content "Initial content"

        #. Close the FileStorages

           **Description**

              Close the FileStorages by taking the ``SharedHandle`` out of scope

           **Expected Result**

              ``SharedHandle`` goes out of scope

        #. Verify the specified files are available after closing the file storages

           **Description**

              Read the contents of "File1", "File2" and "File3" with non-ara::per functionality

           **Expected Result**

              - "File1" has content "Some content"
              - "File2" has content "0123456789"
              - "File3" has no content
              - "File4" has content "Initial content"


      - Scenario 2: Call ``OpenFileStorage()`` with a valid KeyValueStorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create an instance specifier for ``KeyValueStorage1``

           **Description**

              Create the instance specifier with the following function:

              -  ``instanceSpecifier = InstanceSpecifier::Create("KeyValueStorage1")``

           **Expected Result**

              Function is successful

        #. Open FileStorage (Install manifest)

           **Description**

              Call ``OpenFileStorage(instanceSpecifier)``

           **Expected Result**

              Function returns error ``kStorageNotFound``


      - Scenario 3: Call ``OpenFileStorage()`` with a non-existent FileStorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create an instance specifier for a non-existent FileStorage

           **Description**

              Create the instance specifier with the following function:

              -  ``instanceSpecifier = InstanceSpecifier::Create("ImaginaryFileStorage")``

           **Expected Result**

              Function is successful

        #. Open FileStorage (Install manifest)

           **Description**

              Call ``OpenFileStorage(instanceSpecifier)``

           **Expected Result**

              Function returns error ``kStorageNotFound``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtOpenFileStorage`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtOpenFileStorage' with filter '*' was successful``
            - File ``BtOpenFileStorage.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileStorage_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 3 tests.``
