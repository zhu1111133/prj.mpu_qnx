.. test_spec:: BtUpdatePersistency
   :id: TS_BINARY_UPDATE_PERSISTENCY
   :status: accepted
   :tests: BP_ARA_PER, SB_LIB_RB_PER,
           SWS_PER_00357,
           PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01067, PER_TPS_MANI_01079,
           PER_TPS_MANI_01138, PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01142, PER_TPS_MANI_01144, PER_TPS_MANI_01146, PER_TPS_MANI_01149, PER_TPS_MANI_01150, PER_TPS_MANI_01160,
           PER_TPS_MANI_01205,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_UPDATE_PERSISTENCY_S1_P1, TR_BINARY_UPDATE_PERSISTENCY_S1_P2,
                  TR_BINARY_UPDATE_PERSISTENCY_S2_P1, TR_BINARY_UPDATE_PERSISTENCY_S2_P2
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      This test checks if ``UpdatePersistency()`` correctly updates persistency when called

      The following usage scenarios have been identified and will be tested in the specified order:

      - Scenario 1: Call ``UpdatePersistency()`` after Persistency is initialised, with the original manifest
      - Scenario 2: Call ``UpdatePersistency()`` after Persistency is initialised, with a new manifest

      .. warning::
         This test can only be executed in the specified order. In order to reload the manifest in scenarios 1 and 2,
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

                     UpdateStrategy: KEEP_EXISTING
                     Port type: Read-write
                     Redundancy: none
                     Storage.version: 1.0.0-0

                     ============  ================
                     Name          Value
                     ============  ================
                     Key_string    "Original"
                     ============  ================

                - FS

                  - Name: FileStorage1

                     UpdateStrategy: KEEP_EXISTING
                     Port type: Read-only
                     Redundancy: none
                     Storage.version: 1.0.0-0

                     ========  ======================================================  ===============
                     Filename  Initial content                                         Initial content
                     ========  ======================================================  ===============
                     File1     /opt/vrte/apps/BtUpdatePersistency/per/initFiles/init1  0123456789
                     ========  ======================================================  ===============


              - Manifest 2:

                This manifest is used for scenario 2, where it is used to update KeyValueStorage1 (Storage version is higher).
                During the update, a backup is created which is needed for the test.

                - KVS

                  - Name: KeyValueStorage1

                     UpdateStrategy: KEEP_EXISTING
                     Port type: Read-write
                     Redundancy: none
                     Storage.version: 2.0.0-0

                     ============  ================
                     Name          Value
                     ============  ================
                     Key_string    "Updated"
                     ============  ================

                - FS

                  - Name: FileStorage1

                     UpdateStrategy: KEEP_EXISTING
                     Port type: Read-only
                     Redundancy: none
                     Storage.version: 1.0.0-0

                     ========  ======================================================  ===============
                     Filename  Initial content                                         Initial content
                     ========  ======================================================  ===============
                     File1     /opt/vrte/apps/BtUpdatePersistency/per/initFiles/init1  0123456789
                     ========  ======================================================  ===============


           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtUpdatePersistency/var``

           **Expected Result**

              No data is stored for the application


        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful


      - Scenario 1: Call ``UpdatePersistency()`` after Persistency is initialised, with the original manifest

        #. Initialise Persistency

           **Description**

              Call ``UpdatePersistency()``

           **Expected Result**

              Function is successful

        #. Close the application

           **Description**

              Exit the application

           **Expected Result**

              Application exited

        #. Start the application again

           **Description**

              Start the application again

           **Expected Result**

              Application is running

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Call UpdatePersistency

           **Description**

              Call ``UpdatePersistency()``

           **Expected Result**

              Function is successful

        #. Check that backups for KeyValueStorage1 and FileStorage1 do not exist

           **Description**

              Check that the following backups have not been created in the filesystem:

              - ``/opt/vrte/apps/BtUpdatePersistency/var/kvs1/backup/``
              - ``/opt/vrte/apps/BtUpdatePersistency/var/fs1/backup/``

           **Expected Result**

              Backups do not exist on the filesystem


      - Scenario 2: Call ``UpdatePersistency()`` after Persistency is initialised, with a new manifest

        #. Initialise Persistency

           **Description**

              Call ``UpdatePersistency()``

           **Expected Result**

              Function is successful

        #. Close the application

           **Description**

              Exit the application

           **Expected Result**

              Application exited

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

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Call UpdatePersistency

           **Description**

              Call ``UpdatePersistency()``

           **Expected Result**

              Function is successful

        #. Check that backups for KeyValueStorage1 and FileStorage1 exist

           **Description**

              Check that the following backups have been created in the filesystem:

              - ``/opt/vrte/apps/BtUpdatePersistency/var/kvs1/backup/``
              - ``/opt/vrte/apps/BtUpdatePersistency/var/fs1/backup/``

           **Expected Result**

              Backups exist on the filesystem


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/UpdatePersistency`` and execute ``run.sh``

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtUpdatePersistency' with filter 'S1Part1' was successful
                 Execution of the binary 'BtUpdatePersistency' with filter 'S1Part2' was successful
                 Execution of the binary 'BtUpdatePersistency' with filter 'S2Part1' was successful
                 Execution of the binary 'BtUpdatePersistency' with filter 'S2Part2' was successful

            - File ``BtUpdatePersistency_S1Part1_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
            - File ``BtUpdatePersistency_S1Part2_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
            - File ``BtUpdatePersistency_S2Part1_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``
            - File ``BtUpdatePersistency_S2Part2_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 test.``