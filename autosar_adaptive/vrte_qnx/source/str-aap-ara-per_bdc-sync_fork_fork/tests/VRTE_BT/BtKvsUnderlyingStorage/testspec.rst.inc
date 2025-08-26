.. test_spec:: BtKvsUnderlyingStorage
   :id: TS_BINARY_KVS_UNDERLYING_STORAGE
   :status: accepted
   :tests: SB_LIB_RB_PER,
           SWS_PER_00331, SWS_PER_00494, SWS_PER_00495, SWS_PER_00506,
           SWS_AUTOSAR_PERSISTENCY_EXT_00002
   :satisfied_by: TR_BINARY_KVS_UNDERLYING_STORAGE
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      The following test scenarios verify how KVS behaves with regard to the underlying persistent storage mechanism.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Open KVS, call ``SyncToStorage()`` once, check if changes are persisted
      - Scenario 2: Open KVS, call ``SyncToStorage()`` twice, check if changes are persisted
      - Scenario 3: Open KVS, call ``DiscardPendingChanges()``, check if changes are undone
      - Scenario 4: Open KVS, call ``SyncToStorage()``, call ``DiscardPendingChanges()``, check if changes are undone
      - Scenario 5: Open KVS, modify content, close KVS, check if changes are not persisted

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

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtKvsUnderlyingStorage/var``

           **Expected Result**

              No data is stored for the application

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Create instance specifier

           **Description**

              Create the instance specifier with the function ``insKvs1 = InstanceSpecifier::Create("KeyValueStorage1")``

           **Expected Result**

              Operation is successful


      - Scenario 1: Open KVS, call ``SyncToStorage()`` once, check if changes are persisted

        The intention of this test is to check that after opening a KVS, modifying data in it and calling SyncToStorage(), changes are persisted accordingly in the underlying
        storage, including any configured redundancy.
        Requirement ID : SWS_PER_00494

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "KeyValueStorage1"

           **Description**

              Create the required shared handle with the function ``kvs1Res = OpenKeyValueStorage(*insKvs1)``

           **Expected Result**

              Valid shared handle is returned

        #. Get the content of the original master file

           **Description**

              Read the file with non-ara::per functionality

           **Expected Result**

              Function returns the content of the original master file

        #. Change data in "KeyValueStorage1"

           **Description**

              Call ``kvs1->SetValue<std::int8_t>("Key1_i8", 100)``

           **Expected Result**

              Operation is successful

        #. Call SyncToStorage

           **Description**

              Call ``kvs1->SyncToStorage()``

           **Expected Result**

              Operation is successful

        #. Check that the original master file and the modified master file have different content

           **Description**

              Check that the content of the original master file doesn't match the content of the modified master file.

           **Expected Result**

              The content of the original master file doesn't match the content of the modified master file.

        #. Check that the modified master file and all redundant files exist and have the same contents

           **Description**

              Check that the contents of the modified master file match the contents of each redundant copy using non-ara::per functionality.

           **Expected Result**

              Modified master file and all redundant copies exist and the contents of each file are identical to one another.


      - Scenario 2: Open KVS, call ``SyncToStorage()`` twice, check if changes are persisted

        The intention of this test is to check that after opening a KVS, modifying data in it and calling SyncToStorage(), then modifying data in it and calling SyncToStorage(), changes are
        persisted accordingly in the underlying storage, including any configured redundancy.
        Requirement ID : SWS_PER_00494

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "KeyValueStorage1"

           **Description**

              Create the required shared handle with the function ``kvs1Res = OpenKeyValueStorage(*insKvs1)``

           **Expected Result**

              Valid shared handle is returned

        #. Change data in "KeyValueStorage1"

           **Description**

              Call ``kvs1->SetValue<std::int8_t>("Key1_i8", 104)``

           **Expected Result**

              Operation is successful

        #. Call SyncToStorage

           **Description**

              Call ``kvs1->SyncToStorage()``

           **Expected Result**

              Operation is successful

        #. Get the content of the original master file

           **Description**

              Read the file with non-ara::per functionality

           **Expected Result**

              Function returns the content of the original master file

        #. Change data in "KeyValueStorage1"

           **Description**

              Call ``kvs1->SetValue<std::int8_t>("Key1_i8", 108)``

           **Expected Result**

              Operation is successful

        #. Call SyncToStorage

           **Description**

              Call ``kvs1->SyncToStorage()``

           **Expected Result**

              Operation is successful

        #. Check that the original master file and the modified master file have different content

           **Description**

              Check that the content of the original master file dosen't match the content of the modified master file.

           **Expected Result**

              The content of the original master file doesn't match the content of the modified master file.

        #. Check that the modified master file and all redundant files exist and have the same contents

           **Description**

              Check that the contents of the modified master file match the contents of each redundant copy using non-ara::per functionality.

           **Expected Result**

              Modified master file and all redundant copies exist and the contents of each file are identical to one another.


      - Scenario 3: Open KVS, call ``DiscardPendingChanges()``, check if changes are undone

        The intention of this test is to check that after opening a KVS, modifying data in it and calling DiscardPendingChanges(), changes are undone accordingly in the underlying
        storage, including any configured redundancy.
        Requirement ID : SWS_PER_00495

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "KeyValueStorage1"

           **Description**

              Create the required shared handle with the function ``kvs1Res = OpenKeyValueStorage(*insKvs1)``

           **Expected Result**

              Valid shared handle is returned

        #. Get the content of the original master file

           **Description**

              Read the file with non-ara::per functionality

           **Expected Result**

              Function returns the content of the original master file

        #. Change data in "KeyValueStorage1"

           **Description**

              Call ``kvs1->SetValue<std::int8_t>("Key1_i8", 112)``

           **Expected Result**

              Operation is successful

        #. Call DiscardPendingChanges

           **Description**

              Call ``kvs1->DiscardPendingChanges()``

           **Expected Result**

              Operation is successful

        #. Check that the original master file and the recent master file have the same content

           **Description**

              Check that the content of the original master file matches the content of the recent master file.

           **Expected Result**

              The content of the original master file matches the content of the recent master file.

        #. Check that the recent master file and all redundant files exist and have the same contents

           **Description**

              Check that the contents of the recent master file match the contents of each redundant copy using non-ara::per functionality.

           **Expected Result**

              Recent master file and all redundant copies exist and the contents of each file are identical to one another.


      - Scenario 4: Open KVS, call ``SyncToStorage()``, call ``DiscardPendingChanges()``, check if changes are undone

        The intention of this test is to check that after opening a KVS, modifying data in it and calling SyncToStorage(), then modifying data in it and calling DiscardPendingChanges(),
        changes are undone accordingly in the underlying storage, including any configured redundancy.
        Requirement ID : SWS_PER_00495

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "KeyValueStorage1"

           **Description**

              Create the required shared handle with the function ``kvs1Res = OpenKeyValueStorage(*insKvs1)``

           **Expected Result**

              Valid shared handle is returned

        #. Change data in "KeyValueStorage1"

           **Description**

              Call ``kvs1->SetValue<std::int8_t>("Key1_i8", 116)``

           **Expected Result**

              Operation is successful

        #. Call SyncToStorage

           **Description**

              Call ``kvs1->SyncToStorage()``

           **Expected Result**

              Operation is successful

        #. Get the content of the original master file

           **Description**

              Read the file with non-ara::per functionality

           **Expected Result**

              Function returns the content of the original master file

        #. Change data in "KeyValueStorage1"

           **Description**

              Call ``kvs1->SetValue<std::int16_t>("Key1_i16", 120)``

           **Expected Result**

              Operation is successful

        #. Call DiscardPendingChanges

           **Description**

              Call ``kvs1->DiscardPendingChanges()``

           **Expected Result**

              Operation is successful

        #. Check that the original master file and the recent master file have the same content

           **Description**

              Check that the content of the original master file matches the content of the recent master file.

           **Expected Result**

              The content of the original master file matches the content of the recent master file.

        #. Check that the recent master file and all redundant files exist and have the same contents

           **Description**

              Check that the contents of the recent master file match the contents of each redundant copy using non-ara::per functionality.

           **Expected Result**

              Recent master file and all redundant copies exist and the contents of each file are identical to one another.


      - Scenario 5: Open KVS, modify content, close KVS, check if changes are not persisted

        The intention of this test is to check that after opening a KVS, modifying data in it and closing it, changes are undone accordingly in the underlying
        storage, including any configured redundancy.
        Requirement ID : SWS_PER_00331

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "KeyValueStorage1"

           **Description**

              Create the required shared handle with the function ``kvs1Res = OpenKeyValueStorage(*insKvs1)``

           **Expected Result**

              Valid shared handle is returned

        #. Get the content of the original master file

           **Description**

              Read the file with non-ara::per functionality

           **Expected Result**

              Function returns the content of the original master file

        #. Change data in "KeyValueStorage1"

           **Description**

              Call ``kvs1->SetValue<std::int8_t>("Key1_i8", 124)``

           **Expected Result**

              Operation is successful

        #. Close "KeyValueStorage1"

           **Description**

              Leaving the local scope closes "KeyValueStorage1"

           **Expected Result**

              Operation is successful

        #. Check that the original master file and the recent master file have the same content

           **Description**

              Check that the content of the original master file matches the content of the recent master file.

           **Expected Result**

              The content of the original master file matches the content of the recent master file.

        #. Check that the recent master file and all redundant files exist and have the same contents

           **Description**

              Check that the contents of the recent master file match the contents of each redundant copy using non-ara::per functionality.

           **Expected Result**

              Recent master file and all redundant copies exist and the contents of each file are identical to one another.


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtKvsUnderlyingStorage`` and execute ``BtKvsUnderlyingStorage``

         **Expected Result**

            - Output: ``Execution of the binary './BtKvsUnderlyingStorage' with filter '*' was successful``
            - File ``BtKvsUnderlyingStorage.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtKvsUnderlyingStorage_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 5 tests.``
