.. test_spec:: BtKvsImplicitRecovery
   :id: TS_BINARY_KVS_IMPLICIT_RECOVERY
   :status: accepted
   :tests: BP_ARA_PER, SB_LIB_RB_PER,
           SWS_AUTOSAR_PERSISTENCY_EXT_00002,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01079,
           PER_TPS_MANI_01138, PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01144, PER_TPS_MANI_01146, PER_TPS_MANI_01160,
           PER_TPS_MANI_01204, PER_TPS_MANI_01205, PER_TPS_MANI_01206,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_KVS_IMPLICIT_RECOVERY
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that the ``OpenKeyValueStorage()`` function behaves as expected

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Invoke implicit recovery on a KeyValueStorage by corrupting a redundant copy
      - Scenario 2: Invoke implicit recovery on a KeyValueStorage by deleting a redundant copy
      - Scenario 3: Invoke implicit recovery on a KeyValueStorage by corrupting the master copy
      - Scenario 4: Invoke implicit recovery on a KeyValueStorage by deleting the master copy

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

              - KVS

                - Name: KeyValueStorage1

                  UpdateStrategy: KEEP_EXISTING

                  Port type: Read-write

                  Redundancy: REDUNDANT

                  RedundancyHandling: M_OUT_OF_N & CHECKSUM_CRC

                  M/N: 2/3

                  CRC: ETHERNET(32)

                  ============  ================  ==============
                  Name          Value             UpdateStrategy
                  ============  ================  ==============
                  Key1_i8       -127              KEEP_EXISTING
                  Key2_i16      -32767            KEEP_EXISTING
                  Key3_i32      -100000           KEEP_EXISTING
                  ============  ================  ==============

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtKvsImplicitRecovery/var``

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

              -  ``insKvs = InstanceSpecifier::Create("KeyValueStorage")``

           **Expected Result**

              Functions are successful

      - Parametrized Scenarios

        The intention of these test scenarios is to check that a KeyValueStorage with a corrupted or deleted file copy can
        still be recovered with sufficient redundant copies available, and that the missing copy is replaced with a new copy.

        Scenarios 1 to 4 are run as parametrized tests, where the difference between each test is what type of
        corruption causes the implicit recovery to be invoked.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Reset KeyValueStorage1

           **Description**

              Call `ResetKeyValueStorage(insKvs)``

           **Expected Result**

              Function is successful

        #. Open KeyValueStorage1

           **Description**

              Call ``kvs = OpenKeyValueStorage(insKvs)``

           **Expected Result**

              Function is successful

        #. Write data to KeyValueStorage1

           **Description**

              Call ``kvs->SetValue<std::int8_t>("Key1_i8", 123)``

           **Expected Result**

              Function returns successfully

        #. Close KeyValueStorage1

           **Description**

              Close the file by taking the ``SharedHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Call the corruption number specific to the test scenario


           **Description**

           Execute the corruption function for the given scenario:

           - Scenario 1
             - Corrupt the file ``/opt/vrte/apps/BtKvsImplicitRecovery/var/kvs1/1`` using a non-ara::per functionality
           - Scenario 2
             - Delete the file ``/opt/vrte/apps/BtKvsImplicitRecovery/var/kvs1/1`` using a non-ara::per functionality
           - Scenario 3
             - Corrupt the file ``/opt/vrte/apps/BtKvsImplicitRecovery/var/kvs1/master`` using a non-ara::per functionality
           - Scenario 4
             - Delete the file ``/opt/vrte/apps/BtKvsImplicitRecovery/var/kvs1/master`` using a non-ara::per functionality

           **Expected Result**

              The function succeeds

        #. Invoke implicit recovery by opening the storage and trying to sync it

           **Description**

              Call ``kvs = OpenKeyValueStorage(insKvs)``
              Call ``kvs->SyncToStorage()``

           **Expected Result**

              Master file exists and its contents are identical to a redundant copy

        #. Check that the master file and all redundant files exist and have the same contents

           **Description**

              Check that the contents of the master file match the contents of each redundant copy using non-ara::per functionality.

           **Expected Result**

              Master file and all redundant copies exist and the contents of each file are identical to one another


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtKvsImplicitRecovery`` and execute ``BtKvsImplicitRecovery``

         **Expected Result**

            - Output: ``Execution of the binary './BtKvsImplicitRecovery' with filter '*' was successful``
            - File ``BtKvsImplicitRecovery.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtKvsImplicitRecovery_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 4 tests.``
