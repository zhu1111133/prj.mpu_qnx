.. test_spec:: BtGetValueAndSetValue
   :id: TS_BINARY_GET_VALUE_SET_VALUE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00046, SWS_PER_00302, SWS_PER_00303, SWS_PER_00332,
           SWS_PER_00496, SWS_PER_00497, SWS_PER_00498, SWS_PER_00499,
           SWS_PER_00501, SWS_PER_00506, SWS_PER_00534, SB_LIB_RB_PER,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01079,
           PER_TPS_MANI_01138, PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01144, PER_TPS_MANI_01146, PER_TPS_MANI_01160,
           PER_TPS_MANI_01205,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_GET_VALUE_SET_VALUE
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      The following test scenarios verifies if ``GetValue()`` and ``SetValue()`` behaves as specified in the requirement.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``GetValue()`` is called for non existing key
      - Scenario 2: ``GetValue()`` is called with incorrect data type for an existing key
      - Scenario 3: ``SetValue()`` is called for non-existing key
      - Scenario 4: ``SetValue()`` is called for existing key
      - Scenario 5: ``SetValue()`` is called with incorrect data type for an existing key
      - Scenario 6: ``SetValue()`` and ``GetValue()`` are called for a variety of key-value pairs
      - Scenario 7: ``SetValue()`` is called, and ``GetValue()`` is called in another thread
      - Scenario 8: ``SetValue()`` is called on a read-only KeyValueStorage
      - Scenario 9: Create and insert a key from an array using a struct with arrays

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

                  =======  =====  ==============
                  Name     Value  UpdateStrategy
                  =======  =====  ==============
                  Key1_i8  -127   KEEP_EXISTING
                  =======  =====  ==============

                - Name: KeyValueStorage2

                  UpdateStrategy: KEEP_EXISTING

                  Port type: Read-only

                  =======  =====  ==============
                  Name     Value  UpdateStrategy
                  =======  =====  ==============
                  Key1_i8  -127   KEEP_EXISTING
                  =======  =====  ==============

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtGetValueAndSetValue/var``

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


      - Scenario 1: ``GetValue()`` is called for non existing keys

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call GetValue for non existing key

           **Description**

              Call ``kvs1->GetValue<std::int8_t>("non_existing_key")``

           **Expected Result**

              Function returns error ``PerErrc::kKeyNotFound``


      - Scenario 2: ``GetValue()`` is called with incorrect data type for an existing key

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call GetValue with incorrect data type for "Key1_i8"

           **Description**

              Call ``kvs1->GetValue<std::int16_t>("Key1_i8")``

           **Expected Result**

              Function returns error ``PerErrc::kDataTypeMismatch``


      - Scenario 3: ``SetValue()`` is called for non-existing key

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call SetValue for the non-existing key

           **Description**

              Call ``kvs1->SetValue<std::int8_t>("key_new", 123)``

           **Expected Result**

              Function returns successfully

        #. Call GetValue for the non-existing key

           **Description**

              Call ``kvs1->GetValue<std::int8_t>("key_new")``

           **Expected Result**

              Function returns the value 123


      - Scenario 4: ``SetValue()`` is called for existing key

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call GetValue for the key to get the initial value

           **Description**

              Call ``kvs1->GetValue<std::int8_t>("Key1_i8")``

           **Expected Result**

              Function returns the value -127

        #. Call SetValue for the existing key

           **Description**

              Call ``kvs1->SetValue<std::int8_t>("Key1_i8", 123)``

           **Expected Result**

              Function returns successfully

        #. Call GetValue for the existing key

           **Description**

              Call ``kvs1->GetValue<std::int8_t>("Key1_i8")``

           **Expected Result**

              Function returns the value 123

      - Scenario 5: ``SetValue()`` is called with incorrect data type for an existing key

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call SetValue with incorrect data type for "Key1_i8"

           **Description**

              Call ``kvs1->SetValue<float>("Key1_i8", 123.456)``

           **Expected Result**

              Function returns error ``PerErrc::kDataTypeMismatch``


      - Scenario 6: ``SetValue()`` and ``GetValue()`` are called for a variety of key-value pairs

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Set the value of a variety of key-value pairs

           **Description**

              Call ``kvs1->SetValue<T>(<key>, <value>)`` to update the value of all existing keys

              =============  ==========================  ==========================
              T              Key                         Value
              =============  ==========================  ==========================
              std::int8_t    Key_i8_lower                INT8_MIN
              std::int8_t    Key_i8_mid                  0
              std::int8_t    Key_i8_upper                INT8_MAX
              std::int16_t   Key_i16_lower               INT16_MIN
              std::int16_t   Key_i16_mid                 0
              std::int16_t   Key_i16_upper               INT16_MAX
              std::int32_t   Key_i32_lower               INT32_MIN
              std::int32_t   Key_i32_mid                 0
              std::int32_t   Key_i32_upper               INT32_MAX
              std::int64_t   Key_i64_lower               INT64_MIN
              std::int64_t   Key_i64_mid                 0
              std::int64_t   Key_i64_upper               INT64_MAX
              std::uint8_t   Key_u8_lower                0
              std::uint8_t   Key_u8_mid                  127
              std::uint8_t   Key_u8_upper                UINT8_MAX
              std::uint16_t  Key_u16_lower               0
              std::uint16_t  Key_u16_mid                 32767
              std::uint16_t  Key_u16_upper               UINT16_MAX
              std::uint32_t  Key_u32_lower               0
              std::uint32_t  Key_u32_mid                 2147483647
              std::uint32_t  Key_u32_upper               UINT32_MAX
              std::uint64_t  Key_u64_lower               0
              std::uint64_t  Key_u64_mid                 9223372036854775807
              std::uint64_t  Key_u64_upper               UINT64_MAX
              float          Key_float_lower             FLT_MIN
              float          Key_float_mid               0
              float          Key_float_upper             FLT_MAX
              double         Key_double_lower            DBL_MIN
              double         Key_double_mid              0
              double         Key_double_upper            DBL_MAX
              bool           Key_bool_lower              false
              bool           Key_bool_upper              true
              String         Key_string_empty            ""
              String         Key_string_null_terminator  "\0"
              String         Key_string_text             "Test String"
              Vector<Byte>   Key_byte_vector             {0, 1, 127, 128, 254, 255}
              =============  ==========================  ==========================

              - ``kvs1->SetValue<T>(key, value)`` is called with T = {{param.T}}, key ={{param.Key}} & value = {{param.Value}}

           **Expected Result**

              Function ``SetValue(<key>, <value>)`` returns successfully for all the existing keys

        #. Get the value of the key-value pairs

           **Description**

              Call ``kvs1->GetValue<T>(<key>)`` for all existing keys

              =============  ==========================
              T              Key
              =============  ==========================
              std::int8_t    Key_i8_lower
              std::int8_t    Key_i8_mid
              std::int8_t    Key_i8_upper
              std::int16_t   Key_i16_lower
              std::int16_t   Key_i16_mid
              std::int16_t   Key_i16_upper
              std::int32_t   Key_i32_lower
              std::int32_t   Key_i32_mid
              std::int32_t   Key_i32_upper
              std::int64_t   Key_i64_lower
              std::int64_t   Key_i64_mid
              std::int64_t   Key_i64_upper
              std::uint8_t   Key_u8_lower
              std::uint8_t   Key_u8_mid
              std::uint8_t   Key_u8_upper
              std::uint16_t  Key_u16_lower
              std::uint16_t  Key_u16_mid
              std::uint16_t  Key_u16_upper
              std::uint32_t  Key_u32_lower
              std::uint32_t  Key_u32_mid
              std::uint32_t  Key_u32_upper
              std::uint64_t  Key_u64_lower
              std::uint64_t  Key_u64_mid
              std::uint64_t  Key_u64_upper
              float          Key_float_lower
              float          Key_float_mid
              float          Key_float_upper
              double         Key_double_lower
              double         Key_double_mid
              double         Key_double_upper
              bool           Key_bool_lower
              bool           Key_bool_upper
              String         Key_string_empty
              String         Key_string_text
              String         Key_string_null_terminator
              Vector<Byte>   Key_byte_vector
              =============  ==========================

              - ``kvs1->GetValue<T>(key)`` is called with T = {{param.T}} & key = {{param.Key}}

           **Expected Result**

              Function ``GetValue(<key>)`` returns corresponding value for all existing keys

              ==========================  ==========================
              Key                         Value
              ==========================  ==========================
              Key_i8_lower                INT8_MIN
              Key_i8_mid                  0
              Key_i8_upper                INT8_MAX
              Key_i16_lower               INT16_MIN
              Key_i16_mid                 0
              Key_i16_upper               INT16_MAX
              Key_i32_lower               INT32_MIN
              Key_i32_mid                 0
              Key_i32_upper               INT32_MAX
              Key_i64_lower               INT64_MIN
              Key_i64_mid                 0
              Key_i64_upper               INT64_MAX
              Key_u8_lower                0
              Key_u8_mid                  127
              Key_u8_upper                UINT8_MAX
              Key_u16_lower               0
              Key_u16_mid                 32767
              Key_u16_upper               UINT16_MAX
              Key_u32_lower               0
              Key_u32_mid                 2147483647
              Key_u32_upper               UINT32_MAX
              Key_u64_lower               0
              Key_u64_mid                 9223372036854775807
              Key_u64_upper               UINT64_MAX
              Key_float_lower             FLT_MIN
              Key_float_mid               0
              Key_float_upper             FLT_MAX
              Key_double_lower            DBL_MIN
              Key_double_mid              0
              Key_double_upper            DBL_MAX
              Key_bool_lower              false
              Key_bool_upper              true
              Key_string_empty            ""
              Key_string_null_terminator  "\0"
              Key_string_text             "Test String"
              Key_byte_vector             {0, 1, 127, 128, 254, 255}
              ==========================  ==========================


      - Scenario 7: ``SetValue()`` is called, and ``GetValue()`` is called in another thread

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call SetValue to set a value for key "Key0"

           **Description**

              Call ``kvs1->SetValue<std::int8_t>("Key0", 123)``

           **Expected Result**

              Function returns successfully for all the existing keys

        #. Call GetValue in another thread for the key "Key0"

           **Description**

              Call ``kvs1->GetValue<std::int8_t>("Key0")``

           **Expected Result**

              Function returns the value ``123``

      - Scenario 8: ``SetValue()`` is called on a read-only KeyValueStorage

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Call SetValue on a read-only KeyValueStorage for "Key1_i8"

           **Description**

              Call ``kvs2->SetValue<std::int8_t>("Key1_i8", 123)``

           **Expected Result**

              Function returns error ``PerErrc::kIllegalWriteAccess``

      - Scenario 9: Create and insert a key from an array using a struct with arrays
 
        #. Create test data and key to be inserted
 
           **Description**
 
              Assemble the key form an array which is a member of a struct
 
           **Expected Result**
 
              Key is created successfully
 
        #. Call SetValue with the previously created key
 
           **Description**
 
              Call ``kvs1->SetValue<std::int8_t>(key, 123)``
 
           **Expected Result**
 
              Function was executed successfully
 
        #. Retrieve all keys
 
           **Description**
 
              Call ``kvs1->GetAllKeys()``
 
           **Expected Result**
 
              Function was executed successfully
 
        #. Check if the key was inserted correctly
 
           **Description**
 
              Search for inserted key in the set of keys retrieved in the previous step
 
           **Expected Result**
 
              Search was successful, key was found


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtGetValueAndSetValue`` and execute ``BtGetValueAndSetValue``

         **Expected Result**

            - Output: ``Execution of the binary './BtGetValueAndSetValue' with filter '*' was successful``
            - File ``BtGetValueAndSetValue.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetValueAndSetValue_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 9 tests.``
