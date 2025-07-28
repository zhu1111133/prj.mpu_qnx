.. test_spec:: BtKeyExistsAndRemoveKey
   :id: TS_BINARY_KEY_EXISTS_REMOVE_KEY
   :status: accepted
   :tests: BP_ARA_PER, SB_LIB_RB_PER,
           SWS_PER_00043, SWS_PER_00047, SWS_PER_00472, SWS_PER_00502, SWS_PER_00504,
           SWS_PER_00535,
           SWS_AUTOSAR_PERSISTENCY_EXT_00002,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01079,
           PER_TPS_MANI_01138, PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01144, PER_TPS_MANI_01146, PER_TPS_MANI_01160,
           PER_TPS_MANI_01205,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_KEY_EXISTS_REMOVE_KEY
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      The following test scenarios verifies if ``KeyExists()`` and ``RemoveKey()`` behaves as specified in the requirement.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``KeyExists()`` is called with non existing key
      - Scenario 2: ``KeyExists()`` is called with existing keys
      - Scenario 3: ``RemoveKey()`` is called with non existing key
      - Scenario 4: ``RemoveKey()`` is called with already deleted key
      - Scenario 5: ``RemoveKey()`` is called with existing keys
      - Scenario 6: ``RemoveKey()`` is called with a key in a read-only KVS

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

                  Port type: Read-only

                  ============  ================  ==============
                  Name          Value             UpdateStrategy
                  ============  ================  ==============
                  Key1_i8       -127              KEEP_EXISTING
                  ============  ================  ==============

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtKeyExistsAndRemoveKey/var``

           **Expected Result**

              No data is stored for the application

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Create instance specifiers

           **Description**

              Create the instance specifier with the function ``insKvs1 = InstanceSpecifier::Create("KeyValueStorage1")``
              Create the instance specifier with the function ``insKvs1 = InstanceSpecifier::Create("KeyValueStorage2")``

           **Expected Result**

              Operation is successful

        #. Create key value storage shared handle

           **Description**

              Create the required shared handle with the function ``kvs1 = OpenKeyValueStorage(insKvs1)``
              Create the required shared handle with the function ``kvs1 = OpenKeyValueStorage(insKvs2)``

           **Expected Result**

              Operation is successful


      - Scenario 1: ``KeyExists()`` is called with non existing key

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call KeyExists with non existing key

           **Description**

              Call ``kvs1->KeyExists("key_invalid")``

           **Expected Result**

              Function returns false


      - Scenario 2: ``KeyExists()`` is called with existing keys

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call KeyExists with existing keys

           **Description**

              Check if KeyExists returns true for all existing keys

           **Expected Result**

              Verify that ``KeyExists(<key>)`` returns true with following keys:

              - Key1_i8
              - Key2_i16
              - Key3_i32
              - Key7_float
              - Key8_double
              - Key9_bool
              - Key10_string


      - Scenario 3: ``RemoveKey()`` is called with non existing key

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call RemoveKey with non existing key

           **Description**

              Call ``kvs1->RemoveKey("key_invalid")``

           **Expected Result**

              Function returns error ``PerErrc::kKeyNotFound``


      - Scenario 4: ``RemoveKey()`` is called with already deleted key

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call RemoveKey with key "Key1_i8"

           **Description**

              Call ``kvs1->RemoveKey("Key1_i8")``

           **Expected Result**

              Function returns void value

        #. Call RemoveKey again with deleted key "Key1_i8"

           **Description**

              Call ``kvs1->RemoveKey("Key1_i8")``

           **Expected Result**

              Function returns error ``PerErrc::kKeyNotFound``


      - Scenario 5: ``RemoveKey()`` is called with existing keys

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call RemoveKey with existing keys

           **Description**

              Check if RemoveKey returns void value for existing keys

           **Expected Result**

              Verify that ``RemoveKey(<key>)`` returns void value with following keys:

              - Key2_i16
              - Key3_i32
              - Key7_float
              - Key8_double
              - Key9_bool
              - Key10_string

        #. Verify that keys were removed

           **Description**

              Check if KeyExists returns false for all removed keys

           **Expected Result**

              Verify that ``KeyExists(<key>)`` returns false for following keys:

              - Key2_i16
              - Key3_i32
              - Key7_float
              - Key8_double
              - Key9_bool
              - Key10_string


      - Scenario 6: ``RemoveKey()`` is called with a key in a read-only KVS

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Call ResetKey and check that the error code and the KeyValueStorage content is as expected

           **Description**

              Call RemoveKey for ``Key1_i8``

           **Expected Result**

              - Function returns error ``kIllegalWriteAccess``

              Verify that ``KeyExists(<key>)`` returns true with following key:

              - Key1_i8


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtKeyExistsAndRemoveKey`` and execute ``BtKeyExistsAndRemoveKey``

         **Expected Result**

            - Output: ``Execution of the binary './BtKeyExistsAndRemoveKey' with filter '*' was successful``
            - File ``BtKeyExistsAndRemoveKey.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtKeyExistsAndRemoveKey_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 6 tests.``
