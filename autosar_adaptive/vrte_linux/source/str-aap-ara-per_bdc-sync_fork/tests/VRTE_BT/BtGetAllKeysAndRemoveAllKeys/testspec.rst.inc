.. test_spec:: BtGetAllKeysAndRemoveAllKeys
   :id: TS_BINARY_GET_ALL_KEYS_REMOVE_ALL_KEYS
   :status: accepted
   :tests: SWS_PER_00042, SWS_PER_00048, SWS_PER_00503, SWS_PER_00505, SB_LIB_RB_PER, TPS_MANI_01000, TPS_MANI_01019, TPS_MANI_01020, TPS_MANI_01065, TPS_MANI_01079
   :satisfied_by: TR_BINARY_GET_ALL_KEYS_REMOVE_ALL_KEYS

   **Test Design**

      The following test scenarios verifies if ``GetAllKeys()`` and ``RemoveAllKeys()`` behaves as specified in the requirement.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``GetAllKeys()`` is called with existing keys
      - Scenario 2: ``GetAllKeys()`` is called on a storage with no keys
      - Scenario 3: ``RemoveAllKeys()`` is called with existing keys
      - Scenario 4: ``RemoveAllKeys()`` is called on a storage with no keys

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

                  ============  ================  ==============
                  Name          Value             UpdateStrategy
                  ============  ================  ==============
                  Key1_i8       -127              KEEP_EXISTING
                  Key2_i16      -32767            KEEP_EXISTING
                  Key3_i32      -100000           KEEP_EXISTING
                  Key4_u8                         DELETE
                  Key5_u16                        DELETE
                  Key6_u32                        DELETE
                  Key7_float    100.23456         OVERWRITE
                  Key8_double   400.345647368568  OVERWRITE
                  Key9_bool     true              OVERWRITE
                  Key10_string  "Prenom Nom"
                  ============  ================  ==============

                - Name: KeyValueStorage2

                  UpdateStrategy: KEEP_EXISTING

                  This storage contains no initial key-value pairs.

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtGetAllKeysAndRemoveAllKeys/var``

           **Expected Result**

              No data is stored for the application

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Create instance specifiers

           **Description**

              Create the instance specifiers:
              - ``insKvs1 = InstanceSpecifier::Create("KeyValueStorage1")``
              - ``insKvs2 = InstanceSpecifier::Create("KeyValueStorage2")``

           **Expected Result**

              Operations are successful

        #. Create key value storage shared handles

           **Description**

              Create the required shared handles:
              - ``kvs1 = OpenKeyValueStorage(insKvs1)``
              - ``kvs2 = OpenKeyValueStorage(insKvs2)``

           **Expected Result**

              Operations are successful


      - Scenario 1: ``GetAllKeys()`` is called with existing keys

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call GetAllKeys

           **Description**

              Call ``kvs1->GetAllKeys()``

           **Expected Result**

              Function returns a vector with the following strings:

              - Key1_i8
              - Key2_i16
              - Key3_i32
              - Key7_float
              - Key8_double
              - Key9_bool
              - Key10_string


      - Scenario 2: ``GetAllKeys()`` is called on a storage with no keys

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call GetAllKeys

           **Description**

              Call ``kvs2->GetAllKeys()``

           **Expected Result**

              Function returns an empty vector


      - Scenario 3: ``RemoveAllKeys()`` is called with existing keys

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call RemoveAllKeys

           **Description**

              Call ``kvs1->RemoveAllKeys()``

           **Expected Result**

              Function returns successfully

        #. Verify that all keys are removed

           **Description**

              Call ``kvs1->GetAllKeys()``

           **Expected Result**

              Function returns an empty vector


      - Scenario 4: ``RemoveAllKeys()`` is called on a storage with no keys

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call RemoveAllKeys

           **Description**

              Call ``kvs2->RemoveAllKeys()``

           **Expected Result**

              Function returns successfully

        #. Verify that there are no keys in storage

           **Description**

              Call ``kvs2->GetAllKeys()``

           **Expected Result**

              Function returns an empty vector

   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtGetAllKeysAndRemoveAllKeys`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtGetAllKeysAndRemoveAllKeys' with filter '*' was successful``
            - File ``BtGetAllKeysAndRemoveAllKeys.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetAllKeysAndRemoveAllKeys_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 4 tests.``
