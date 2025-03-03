.. test_spec:: BtKeyExistsAndRemoveKey
   :id: TS_BINARY_KEY_EXISTS_REMOVE_KEY
   :status: accepted
   :tests: SWS_PER_00043, SWS_PER_00047, SWS_PER_00502, SWS_PER_00504, SWS_PER_00535, SB_LIB_RB_PER, TPS_MANI_01000, TPS_MANI_01019, TPS_MANI_01020, TPS_MANI_01065, TPS_MANI_01079
   :satisfied_by: TR_BINARY_KEY_EXISTS_REMOVE_KEY

   **Test Design**

      The following test scenarios verifies if ``KeyExists()`` and ``RemoveKey()`` behaves as specified in the requirement.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``KeyExists()`` is called with non existing key
      - Scenario 2: ``KeyExists()`` is called with existing keys
      - Scenario 3: ``RemoveKey()`` is called with non existing key
      - Scenario 4: ``RemoveKey()`` is called with already deleted key
      - Scenario 5: ``RemoveKey()`` is called with existing keys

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

           **Expected Result**

              Operation is successful

        #. Create key value storage shared handle

           **Description**

              Create the required shared handle with the function ``kvs1 = OpenKeyValueStorage(insKvs1)``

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


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtKeyExistsAndRemoveKey`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtKeyExistsAndRemoveKey' with filter '*' was successful``
            - File ``BtKeyExistsAndRemoveKey.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtKeyExistsAndRemoveKey_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 5 tests.``
