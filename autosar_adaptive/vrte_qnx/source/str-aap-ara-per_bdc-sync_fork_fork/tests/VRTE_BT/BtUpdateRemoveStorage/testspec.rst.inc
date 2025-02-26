.. test_spec:: BtUpdateRemoveStorage
   :id: TS_BINARY_UPDATE_REMOVE_STORAGE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00389, SWS_PER_00393, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01079,
           PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01149, PER_TPS_MANI_01142, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_UPDATE_REMOVE_STORAGE_S1_P1, TR_BINARY_UPDATE_REMOVE_STORAGE_S1_P2
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      This test checks that if the PortPrototype typed by a PersistencyKeyValueStorageInterface and PersistencyFileStorageInterface is missing in an updated manifest, the Persistency shall remove the corresponding Key-Value Storage and file storage

      This test uses empty storages (KeyValueStorage without key & FileStorage without files) to verify that storages are removed if PortPrototypes is missing in the updated manifest

      The following usage scenarios have been identified and will be tested in the specified order:

      - Scenario 1: Verify that existing storages are removed if PortPrototypes is missing in the updated manifest

      .. warning::
         This test can only be executed in the specified order. In order to reload the manifest in scenarios 1 part1 and part 2,
         Deinitialize/Initialize is needed, which can only be run once per application


      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation

        #. Manifest creation

           **Description**

              Create manifests with following content:

              - Manifest 1:

                - KVS

                  - Name: KeyValueStorage1

                    Port type: Read-only

                    Storage.version: 1.0.0-0

                - FS

                  - Name: FileStorage1

                    Storage.version: 1.0.0-0


              - Manifest 2:

                This manifest is used for scenario 1 part2, where it is used to update KeyValueStorage1 and FileStorage1 (Storage version is higher).

                - KVS

                  - Name: KeyValueStorage

                    Port type: Read-only

                    Storage.version: 2.0.0-0


           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtUpdateRemoveStorage/var``

           **Expected Result**

              No data is stored for the application


        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful


        #. Create instance specifier

           **Description**

              Create the required instance specifiers with the following function:

              -  ``insFs1 = InstanceSpecifier::Create("FileStorage1")``
              -  ``insKvs1 = InstanceSpecifier::Create("KeyValueStorage1")``

           **Expected Result**

              Operation is successful


      - Scenario 1: Verify that existing storages are removed if PortPrototypes is missing in the updated manifest

        #. Open the KeyValueStorage1

           **Description**

              Call ``ara::per::OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful

        #. Open the FileStorage1

           **Description**

              Call ``ara::per::OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful

        #. Close the application

           **Description**

              Exit the application

           **Expected Result**

              Application ended

        #. Replace manifests

           **Description**

              Replace Manifest1 with Manifest2 (copy Manifest2 over Manifest1)

           **Expected Result**

              Manifest2 will be used by the application

        #. Start the application again

           **Description**

              Start the application again

           **Expected Result**

              Application is running

        #. Open the KeyValueStorage1

           **Description**

              Call ``ara::per::OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function fails with ``PerErrc::kStorageNotFound``

        #. Open the FileStorage1

           **Description**

              Call ``ara::per::OpenFileStorage(insFs1)``

           **Expected Result**

              Function fails with ``PerErrc::kStorageNotFound``

        #. Verify that the FileStorage1 does not exist

           **Description**

              Call ``Filesystem::PathExists("/opt/vrte/apps/BtUpdateRemoveStorage/var/fs1")``

           **Expected Result**

              Function return false

        #. Verify that the KeyValueStorage1 does not exist

           **Description**

              Call ``Filesystem::PathExists("/opt/vrte/apps/BtUpdateRemoveStorage/var/kvs1")``

           **Expected Result**

              Function return false


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtUpdateRemoveStorage`` and execute ``run.sh``

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtUpdateRemoveStorage' with filter 'S1Part1' was successful
                 Execution of the binary 'BtUpdateRemoveStorage' with filter 'S1Part2' was successful

            - File ``BtUpdateRemoveStorage_S1Part1_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
            - File ``BtUpdateRemoveStorage_S1Part2_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
