.. test_spec:: BtResetPersistency
   :id: TS_BINARY_RESET_PERSISTENCY
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00358, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01079, PER_TPS_MANI_01067, PER_TPS_MANI_01160,
           PER_TPS_MANI_01142, PER_TPS_MANI_01144, PER_TPS_MANI_01146, PER_TPS_MANI_01149, PER_TPS_MANI_01150,
           PER_TPS_MANI_01068, PER_TPS_MANI_01205, PER_TPS_MANI_01321, PER_TPS_MANI_01322, PER_TPS_MANI_01138, PER_TPS_MANI_01139, PER_TPS_MANI_01140
   :satisfied_by: TR_BINARY_RESET_PERSISTENCY
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if ``ResetPersistency()`` correctly removes all data installed by the application when invoked.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Call ``ResetPersistency`` while KVS is already open
      - Scenario 2: Call ``ResetPersistency`` while FS is already open
      - Scenario 3: Call ``ResetPersistency`` with existing data
      - Scenario 4: Call ``ResetPersistency`` with no existing data
      - Scenario 5: Call ``ResetPersistency`` with existing data, open FS after reset
      - Scenario 6: Call ``ResetPersistency`` with existing data, open KVS after reset

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation: Create the manifest
        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with following content

              - AppDesign

                - KVS

                  - Name: KeyValueStorage1

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-only

                     ============  ================  ==============
                     Name          Value             UpdateStrategy
                     ============  ================  ==============
                     Key1_i8       -128              KEEP_EXISTING
                     Key2_i16      -32767            KEEP_EXISTING
                     Key3_i32      -100000           KEEP_EXISTING
                     Key4_u8                         DELETE
                     Key5_u16                        DELETE
                     Key6_u32                        DELETE
                     Key7_float    100.23456         OVERWRITE
                     Key8_double   400.345647368568  OVERWRITE
                     Key9_bool     TRUE              OVERWRITE
                     Key10_string  "First Last"
                     ============  ================  ==============

                - FS

                  - Name: FileStorage1

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-write

                     ========  =====================================================  ==============
                     Filename  Initial content                                        UpdateStrategy
                     ========  =====================================================  ==============
                     File1     /opt/vrte/apps/BtResetPersistency/per/initFiles/init1  KEEP_EXISTING
                     File2     /opt/vrte/apps/BtResetPersistency/per/initFiles/init2  OVERWRITE
                     File3     /opt/vrte/apps/BtResetPersistency/per/initFiles/init3
                     ========  =====================================================  ==============

                     The initial content of the files "init<N>" shall be
                     ``Initial content in file<N>`` (<N> is the number of the file)

              - DeploymentData

                - KVS

                  - Name: KeyValueStorage1

                     Path: ``/opt/vrte/apps/BtResetPersistency/var/kvs1``

                     UpdateStrategy: KEEP_EXISTING

                     ============  ================  ==============
                     Name          Value             UpdateStrategy
                     ============  ================  ==============
                     Key4_u8       100               OVERWRITE
                     Key5_u16      1000              OVERWRITE
                     Key6_u32      10000             OVERWRITE
                     Key7_float    200.12345         KEEP_EXISTING
                     Key8_double   2000.12345678     KEEP_EXISTING
                     Key9_bool     FALSE             KEEP_EXISTING
                     Key10_string  "Piet Pietersen"
                     ============  ================  ==============

                - FS

                  - Name: FileStorage1

                     Path: ``/opt/vrte/apps/BtResetPersistency/var/fs1``

                     UpdateStrategy: OVERWRITE

                     Port type: Read-write

                     ========  =====================================================  ==============
                     Filename  Initial content                                        UpdateStrategy
                     ========  =====================================================  ==============
                     File1                                                            DELETE
                     File2     /opt/vrte/apps/BtResetPersistency/per/initFiles/init4  KEEP_EXISTING
                     ========  =====================================================  ==============

                     The initial content of the files "init<N+2>" shall be
                     ``Initial content in file<N>`` (<N> is the number of the file), except for File1
                     which shall not have any initial content.

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtResetPersistency/var``

           **Expected Result**

              No data is stored for the application


        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful


        #. Create instance specifiers

           **Description**

              Create the required instance specifiers with the following functions:

              -  ``insKvs1 = InstanceSpecifier::Create("KeyValueStorage1")``
              -  ``insFs1 = InstanceSpecifier::Create("FileStorage1")``

           **Expected Result**

              Functions are successful

        #. Install all storages defined in the manifest

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

              The storage can be immediately closed again (go out of scope), as it is only used to install the storages.

           **Expected Result**

              Folders and files have been created and filled with initial content:

              - File: ``/opt/vrte/apps/BtResetPersistency/var/kvs1/user_data/master`` exists

                - KeyValueStorage1 contains the following keys and their values
                  (check with ``GetValue(<key>)``):

                  - Key4_u8 = 100
                  - Key5_u16 = 1000
                  - Key6_u32 = 10000
                  - Key7_float = 200.12345
                  - Key8_double = 2000.12345678
                  - Key9_bool = FALSE
                  - Key10_string = "Piet Pietersen"

              - Folder: ``/opt/vrte/apps/BtResetPersistency/var/fs1/user_data``

                - Content of "File2" is ``Initial content in file4`` (be careful: "File2" contains ``file4``!)
                - Content of "File3" is ``Initial content in file3``


      - Scenario 1: Call ``ResetPersistency()`` while KVS is already open

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open KVS

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function returns ok and KVS is open


        #. Call ResetPersistency

           **Description**

              Call ``ResetPersistency()``

           **Expected Result**

              Function returns error ``kResourceBusy``


      - Scenario 2: Call ``ResetPersistency()`` while FS is already open

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open FS

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function returns ok and FS is open.


        #. Call ResetPersistency

           **Description**

              Call ``ResetPersistency()``

           **Expected Result**

              Function returns error ``kResourceBusy``


      - Scenario 3: Call ``ResetPersistency`` with existing data

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Call ResetPersistency

           **Description**

              Call ``ResetPersistency()``

           **Expected Result**

              Function is successful

              All FS/KVS data has been deleted:

              - ``/opt/vrte/apps/BtResetPersistency/var/fs1``
              - ``/opt/vrte/apps/BtResetPersistency/var/kvs1``


      - Scenario 4: Call ``ResetPersistency`` with no existing data

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtResetPersistency/var``

           **Expected Result**

              No data is stored for the application


        #. Call ResetPersistency

           **Description**

              Call ``ResetPersistency()``

           **Expected Result**

              Function is successful

              As no data existed, nothing was deleted


      - Scenario 5: Call ``ResetPersistency`` with existing data, open FS after reset

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Call ResetPersistency

           **Description**

              Call ``ResetPersistency()``

           **Expected Result**

              Function is successful

              All FS/KVS data has been deleted:

              - ``/opt/vrte/apps/BtResetPersistency/var/fs1``
              - ``/opt/vrte/apps/BtResetPersistency/var/kvs1``

        #. Open KVS

           **Description**

              Call ``OpenFileStorage(insFs1)``

           **Expected Result**

              Function returns ok and FS is open


      - Scenario 6: Call ``ResetPersistency`` with existing data, open KVS after reset

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Call ResetPersistency

           **Description**

              Call ``ResetPersistency()``

           **Expected Result**

              Function is successful

              All FS/KVS data has been deleted:

              - ``/opt/vrte/apps/BtResetPersistency/var/fs1``
              - ``/opt/vrte/apps/BtResetPersistency/var/kvs1``

        #. Open KVS

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function returns ok and KVS is open


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/ResetPersistency`` and execute ``ResetPersistency``

         **Expected Result**

            - Output: ``Execution of the binary './BtResetPersistency' with filter '*' was successful``
            - File ``BtResetPersistency.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetPersistency_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 6 tests.``