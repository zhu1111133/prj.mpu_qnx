.. test_spec:: BtCentralStorageUri
   :id: TS_BINARY_CENTRAL_STORAGE_URI
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00378, SWS_PER_00463, PER_TPS_MANI_01139, PER_TPS_MANI_01140,
           PER_TPS_MANI_01205, PER_TPS_MANI_01321, PER_TPS_MANI_01322, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_CENTRAL_STORAGE_URI_FS, TR_BINARY_CENTRAL_STORAGE_URI_KVS
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      The following test scenarios verify that ``persistencyCentralStorageURI`` from the manifest is being used as the
      location to store storage information.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``OpenFileStorage(...)`` called, creating information file in expected location.
      - Scenario 2: ``OpenKeyValueStorage(...)`` called, creating information file in expected location.

      Used methods to determine the test content:

      - Requirement based testing
      - Interface testing
      - Scenario testing


   **Test Details**

      - Scenario 1: ``OpenFileStorage(...)`` called, creating information file in expected location.

        #. Preparation

           **Description**

              Create manifest with following content:

              - Deployment

                - FS

                  - Name: FileStorage1

                    PersistencyDeploymentURI: ``/opt/vrte/str-aap-ara-per/var/uri-1``

                    ExecutableVersion: ``1.0.0-0``

                    StorageVersion: ``1.0.0-0``

           **Expected Result:**

              Manifest exists.

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing the following folders and their contents:
              - ``/opt/vrte/apps/BtCentralStorageUri/var``,
              - ``/opt/vrte/apps/BtCentralStorageUri/per``,
              - ``/opt/vrte/dynamic/apps/BtCentralStorageUri``,

           **Expected Result**

              No data is stored for the application.

        #. Initialize persistency

           **Description**

              Call ``ara::core::Initialize()``.

           **Expected Result**

              Operation is successful.

        #. Open FileStorage

           **Description**

              Call ``OpenFileStorage("FileStorage1")``.

           **Expected Result**

              Operation is successful.

        #. Check information file exists

           **Description**

              Check file ``/opt/vrte/str-aap-ara-per/var/uri-1/BtCentralStorageUri/storages.csv`` exists.

           **Expected Result**

              File exists.

        #. Check executable version has expected value

           **Description**

              Read second column in first row of csv file.

           **Expected Result**

              Value read is ``1.0.0-0``.

        #. Check storage version has expected value

           **Description**

              Read third column in first row of csv file.

           **Expected Result**

              Value read is ``1.0.0-0``.


      - Scenario 2: ``OpenFileStorage(...)`` called, creating information file in expected location.

        #. Preparation

           **Description**

              Create manifest with following content:

              - Deployment

                - KVS

                  - Name: KeyValueStorage1

                    PersistencyDeploymentURI: ``/opt/vrte/str-aap-ara-per/var/uri-2``

                    ExecutableVersion: ``1.0.0-0``

                    StorageVersion ``1.0.0-0``

           **Expected Result:**

              Manifest exists.

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing the following folders and their contents:
              - ``/opt/vrte/apps/BtCentralStorageUri/var``,
              - ``/opt/vrte/apps/BtCentralStorageUri/per``,
              - ``/opt/vrte/dynamic/apps/BtCentralStorageUri``,

           **Expected Result**

              No data is stored for the application.

        #. Initialize persistency

           **Description**

              Call ``ara::core::Initialize()``.

           **Expected Result**

              Operation is successful.

        #. Open KeyValueStorage

           **Description**

              Call ``OpenFileStorage("KeyValueStorage1")``.

           **Expected Result**

              Operation is successful.

        #. Check information file exists

           **Description**

              Check file ``/opt/vrte/str-aap-ara-per/var/uri-2/BtCentralStorageUri/storages.csv`` exists.

           **Expected Result**

              File exists.

        #. Check executable version has expected value

           **Description**

              Read second column in first row of csv file.

           **Expected Result**

              Value read is ``1.0.0-0``.

        #. Check storage version has expected value

           **Description**

              Read third column in first row of csv file.

           **Expected Result**

              Value read is ``1.0.0-0``.


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

         Change into the test folder ``/opt/vrte/VRTE_BT/BtCentralStorageUri`` and execute ``run.sh``.

         **Expected Result**

            - Output: ``Execution of the binary './BtCentralStorageUri' with filter '*S1_InstalledFileStorages*' was successful``
            - File ``BtCentralStorageUri_S1_InstalledFileStorages.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtCentralStorageUri_S1_InstalledFileStorages_stdout.log`` was created and contains the line ``[  PASSED  ] 1 test.``
            - Output: ``Execution of the binary './BtCentralStorageUri' with filter '*S2_InstalledKeyValueStorages*' was successful``
            - File ``BtCentralStorageUri_S2_InstalledKeyValueStorages.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtCentralStorageUri_S2_InstalledKeyValueStorages_stdout.log`` was created and contains the line ``[  PASSED  ] 1 test.``
