.. test_spec:: BtOpenFileStorage
   :id: TS_BINARY_OPEN_FILE_STORAGE
   :status: accepted
   :tests: BP_ARA_PER, SB_LIB_RB_PER,
           SWS_PER_00116, SWS_PER_00265, SWS_PER_00266, SWS_PER_00267, SWS_PER_00382, SWS_PER_00385,
           SWS_PER_00507, SWS_PER_00472,
           SWS_AUTOSAR_PERSISTENCY_EXT_00001, SWS_AUTOSAR_PERSISTENCY_EXT_00200,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01067,
           PER_TPS_MANI_01138, PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01142, PER_TPS_MANI_01149, PER_TPS_MANI_01150, PER_TPS_MANI_01160,
           PER_TPS_MANI_01204,
           PER_TPS_MANI_01205,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_OPEN_FILE_STORAGE_1_TO_3, TR_BINARY_OPEN_FILE_STORAGE_4, TR_BINARY_OPEN_FILE_STORAGE_5
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that the ``OpenFileStorage()`` function behaves as expected

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Call ``OpenFileStorage()`` with valid FileStorages
      - Scenario 2: Call ``OpenFileStorage()`` with a valid KeyValueStorage
      - Scenario 3: Call ``OpenFileStorage()`` with a non-existent FileStorage
      - Scenario 4: Call ``OpenFileStorage()`` after deleting the storage directory
      - Scenario 5: Call ``OpenFileStorage()`` after deleting the user_data directory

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

                     Port type: Read-only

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

        #. Verify that the specified files have been created with the correct permissions

           **Description**

              Read the permissions of "File1", "File2" and "File3" with non-ara::per functionality
              and verify that permissions are ``rw-------``

           **Expected Result**

              - "File1" has permissions ``rw-------`` AND is a directory
              - "File1/master" has permissions ``rw-------`` AND is a regular file
              - "File2" has permissions ``rw-------`` AND is a directory
              - "File2/master" has permissions ``rw-------`` AND is a regular file
              - "File3" has permissions ``rw-------`` AND is a directory
              - "File3/master" has permissions ``rw-------`` AND is a regular file
              - "File4" has permissions ``rw-------`` AND is a directory
              - "File4/master" has permissions ``rw-------`` AND is a regular file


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


      - Scenario 4: Call ``OpenFileStorage()`` after deleting the storage directory

        The intention of this test is to confirm that if a previously installed storage's directory is deleted,
        ``OpenFileStorage()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a previously
        installed storage has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage1 to install it

           **Description**

              Call ``instanceSpecifier = InstanceSpecifier::Create("FileStorage1")``
              Call ``OpenFileStorage(instanceSpecifier)``

           **Expected Result**

              Functions are successful and the directory "/opt/vrte/apps/BtOpenFileStorage/var/fs1/user_data/" exists

        #. Close the application and start it again

           **Description**

              Exit the application and start the application again

           **Expected Result**

              Application is running again

        #. Delete the storage directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileStorage/var/fs1" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Attempt to open FileStorage1

           **Description**

              Call ``instanceSpecifier = InstanceSpecifier::Create("FileStorage1")``
              Call ``OpenFileStorage(instanceSpecifier)``

           **Expected Result**

              OpenFileStorage returns ``PerErrc::kIntegrityCorrupted``


      - Scenario 5: Call ``OpenFileStorage()`` after deleting the user_data directory

        The intention of this test is to confirm that if a previously installed storage's user_data directory is
        deleted, ``OpenFileStorage()`` fails with ``PerErrc::kIntegrityCorrupted``, because it detects that a
        previously installed storage has disappeared unexpectedly.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open FileStorage1 to install it

           **Description**

              Call ``instanceSpecifier = InstanceSpecifier::Create("FileStorage1")``
              Call ``OpenFileStorage(instanceSpecifier)``

           **Expected Result**

              Functions are successful and the directory "/opt/vrte/apps/BtOpenFileStorage/var/fs1/user_data/" exists

        #. Close the application and start it again

           **Description**

              Exit the application and start the application again

           **Expected Result**

              Application is running again

        #. Delete the user_data directory from the filesystem using a non-ara::per function

           **Description**

              Remove the "/opt/vrte/apps/BtOpenFileStorage/var/fs1/user_data" directory using a non-ara::per function

           **Expected Result**

              The directory was removed from the filesystem.

        #. Attempt to open FileStorage1

           **Description**

              Call ``instanceSpecifier = InstanceSpecifier::Create("FileStorage1")``
              Call ``OpenFileStorage(instanceSpecifier)``

           **Expected Result**

              OpenFileStorage returns ``PerErrc::kIntegrityCorrupted``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtOpenFileStorage`` and execute ``run.sh``

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtOpenFileStorage' with filter 'BtOpenFileStorage.*' was successful
                 Execution of the binary 'BtOpenFileStorage' with filter 'BtOpenFileStorageIsolated.*S4_' was successful
                 Execution of the binary 'BtOpenFileStorage' with filter 'BtOpenFileStorageIsolated.*S5_' was successful

            - File ``BtOpenFileStorage_S1_to_S3.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileStorage_S4.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenFileStorage_S5.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)

            - File ``BtOpenFileStorage_S1_to_S3_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 3 tests.``
            - File ``BtOpenFileStorage_S4_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtOpenFileStorage_S5_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``