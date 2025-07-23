.. test_spec:: KvsOperations
   :id: TS_BINARY_KVS_OPERATIONS
   :tags: needs_rework
   :status: accepted
   :tests: SWS_PER_00042, SWS_PER_00043, SWS_PER_00046, SWS_PER_00047, SWS_PER_00048, SWS_PER_00302,
           SWS_PER_00303, SWS_PER_00304, SWS_PER_00332, SWS_PER_00496, SWS_PER_00498, SWS_PER_00534,
           SWS_PER_00501, SWS_PER_00503, SWS_PER_00504, SWS_PER_00505, SWS_AUTOSAR_PERSISTENCY_EXT_00002

   **Test Design**

      This test checks if the operations on key-value-pairs are working as specified.

      This includes:

      - Removing of one key-value-pair
      - Removing of all key-value-pairs
      - Adding key-value-pairs with different data types
      - Reading value for one keys
      - Reading values for all keys
      - Testing presence of a key

      The following scenarios have been identified and will be tested:

      - Scenario 1: Adding, reading, removing and testing presence of key-value-pairs with simple data type:
        bool, i8, ui8, i16, ui16, i32, ui32, i64, ui64, float, double, string
      - Scenario 2: Adding, reading, removing and testing presence of key-value-pairs with complex data type:
        vector of [bool, i8, ui8, i16, ui16, i32, ui32, i64, ui64, float, double, ara::core::Byte]

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Scenario 1: Adding, reading, removing and testing presence of key-value-pairs with simple data type

         #. Preparation

            **Description**

               Create Manifest file which contains an empty KeyValue Storage

            **Expected Result**

               Manifest is available


         #. Open KVS

            **Description**

               Call ``OpenKeyValueStorage()``

            **Expected Result**

               Valid handle to an empty KVS is returned


         #. Populate KVS

            **Description**

               Add key-value-pairs with the following types and values (names are not important) by calling ``SetValue()``

               - bool

                  - true
                  - false

               - i8

                  - -128
                  - 0
                  - 127

               - ui8

                  - 0
                  - 255

               - i16

                  - -32768
                  - 0
                  - 32767

               - ui16

                  - 0
                  - 32767
                  - 65535

               - i32

                  - -2147483648
                  - 0
                  - 2147483647

               - ui32

                  - 0
                  - 2147483647
                  - 4294967296

               - i64

                  - -9223372036854775808
                  - 0
                  - 9223372036854775807

               - ui64

                  - 0
                  - 9223372036854775807
                  - 18446744073709551615

               - float

                  - ``std::numeric_limits<float>::min()``
                  - 0.0
                  - ``std::numeric_limits<float>::max()``

               - double

                  - ``std::numeric_limits<double>::min()``
                  - 0.0
                  - ``std::numeric_limits<double>::max()``

               - string

                  - "a"
                  - "Hello World!"
                  - "This is a long string.\nAnd it contains a newline!"

            **Expected Result**

               Pairs were added to the KVS (``SetValue()`` returned positive result for each call)


         #. Get the key-value-pairs

            **Description**

               Call ``GetValue()`` for all the keys created in the last step

            **Expected Result**

               For each key the value specified in the last step is returned


         #. Try to get non-existing key-value-pair

            **Description**

               Call ``GetValue()`` for a not existing key

            **Expected Result**

               Error "KeyNotFound" is returned


         #. Check if key is in the KVS

            **Description**

               Call ``KeyExists()`` for all keys

            **Expected Result**

               For each key ``true`` is returned


         #. Check if key is not in the KVS

            **Description**

               Call ``KeyExists()`` for a not existing key

            **Expected Result**

               ``KeyExists()`` returns ``false``


         #. Get all keys at once

            **Description**

               Call ``GetAllKeys()``

            **Expected Result**

               A vector containing all the keys is returned


         #. Remove all key-value-pairs

            **Description**

               Call ``RemoveKey()`` for all keys

            **Expected Result**

               For each key ``true`` is returned


         #. Get all keys at once

            **Description**

               Call ``GetAllKeys()``

            **Expected Result**

               An empty vector is returned

        #. Exceed key length

            **Description**

               Call ``SetValue()`` and ``GetValue()`` with a key longer than 65535 characters

            **Expected Result**

               API calls return ``false``


      - Scenario 2: Adding, reading, removing and testing presence of key-value-pairs with complex data type

         #. Preparation

            **Description**

               Create Manifest file which contains an empty KeyValue Storage

            **Expected Result**

               Manifest is available


         #. Open KVS

            **Description**

               Call ``OpenKeyValueStorage()``

            **Expected Result**

               Valid handle to an empty KVS is returned


         #. Populate KVS

            **Description**

               Add key-value-pairs with the following types and values (names are not important) by calling ``SetValue()``

               - Vector of bool

                  - true
                  - true
                  - true
                  - false
                  - false
                  - true
                  - false
                  - false

               - Vector of i8

                  - -128
                  - -128 / 2
                  - -128 / 5
                  - -128 / 11
                  - -128 / 17
                  - -128 / 23
                  - 0
                  - 127 / 29
                  - 127 / 19
                  - 127 / 13
                  - 127 / 7
                  - 127 / 3
                  - 127
                  - -111
                  - 122

               - Vector of ui8

                  - 0
                  - 255 / 29
                  - 255 / 23
                  - 255 / 19
                  - 255 / 17
                  - 255 / 13
                  - 255 / 11
                  - 255 / 7
                  - 255 / 5
                  - 255 / 3
                  - 255 / 2
                  - 255
                  - 115

               - Vector of i16

                  - -32768
                  - -32768 / 2
                  - -32768 / 5
                  - -32768 / 11
                  - -32768 / 17
                  - -32768 / 23
                  - 0
                  - 32767 / 29
                  - 32767 / 19
                  - 32767 / 13
                  - 32767 / 7
                  - 32767 / 3
                  - 32767
                  - -7237
                  - 6189

               - Vector of ui16

                  - 0
                  - 65535 / 29
                  - 65535 / 23
                  - 65535 / 19
                  - 65535 / 17
                  - 65535 / 13
                  - 65535 / 11
                  - 65535 / 7
                  - 65535 / 5
                  - 65535 / 3
                  - 65535 / 2
                  - 65535
                  - 2365

               - Vector of i32

                  - -2147483648
                  - -2147483648 / 2
                  - -2147483648 / 5
                  - -2147483648 / 11
                  - -2147483648 / 17
                  - -2147483648 / 23
                  - 0
                  - 2147483647 / 29
                  - 2147483647 / 19
                  - 2147483647 / 13
                  - 2147483647 / 7
                  - 2147483647 / 3
                  - 2147483647
                  - -558625671
                  - 94356968

               - Vector of ui32

                  - 0
                  - 4294967296 / 29
                  - 4294967296 / 23
                  - 4294967296 / 19
                  - 4294967296 / 17
                  - 4294967296 / 13
                  - 4294967296 / 11
                  - 4294967296 / 7
                  - 4294967296 / 5
                  - 4294967296 / 3
                  - 4294967296 / 2
                  - 4294967296
                  - 166636366

               - Vector of i64

                  - -9223372036854775808 / 2
                  - -9223372036854775808 / 5
                  - -9223372036854775808 / 11
                  - -9223372036854775808 / 17
                  - -9223372036854775808 / 23
                  - 0
                  - 9223372036854775807 / 29
                  - 9223372036854775807 / 19
                  - 9223372036854775807 / 13
                  - 9223372036854775807 / 7
                  - 9223372036854775807 / 3
                  - 9223372036854775807
                  - -52032165389227
                  - 16785979897710

               - Vector of ui64

                  - 0
                  - 18446744073709551615 / 29
                  - 18446744073709551615 / 23
                  - 18446744073709551615 / 19
                  - 18446744073709551615 / 17
                  - 18446744073709551615 / 13
                  - 18446744073709551615 / 11
                  - 18446744073709551615 / 7
                  - 18446744073709551615 / 5
                  - 18446744073709551615 / 3
                  - 18446744073709551615 / 2
                  - 18446744073709551615
                  - 190625898099646

               - Vector of float

                  - std::numeric_limits<float>::min()
                  - std::numeric_limits<float>::min() / 2
                  - std::numeric_limits<float>::min() / 5
                  - std::numeric_limits<float>::min() / 11
                  - std::numeric_limits<float>::min() / 17
                  - std::numeric_limits<float>::min() / 23
                  - 0.0
                  - std::numeric_limits<float>::max() / 29
                  - std::numeric_limits<float>::max() / 19
                  - std::numeric_limits<float>::max() / 13
                  - std::numeric_limits<float>::max() / 7
                  - std::numeric_limits<float>::max() / 3
                  - std::numeric_limits<float>::max()
                  - -74378.24344138304749
                  - 20379.78053108356141

               - Vector of double

                  - std::numeric_limits<double>::min()
                  - std::numeric_limits<double>::min() / 2
                  - std::numeric_limits<double>::min() / 5
                  - std::numeric_limits<double>::min() / 11
                  - std::numeric_limits<double>::min() / 17
                  - std::numeric_limits<double>::min() / 23
                  - 0.0
                  - std::numeric_limits<double>::max() / 29
                  - std::numeric_limits<double>::max() / 19
                  - std::numeric_limits<double>::max() / 13
                  - std::numeric_limits<double>::max() / 7
                  - std::numeric_limits<double>::max() / 3
                  - std::numeric_limits<double>::max()
                  - -855784.1313873380568136799768116129
                  - 629396.87485567005686526462465316176

               - Vector of ara::core::Byte

                  - 0
                  - 255 / 29
                  - 255 / 23
                  - 255 / 19
                  - 255 / 17
                  - 255 / 13
                  - 255 / 11
                  - 255 / 7
                  - 255 / 5
                  - 255 / 3
                  - 255 / 2
                  - 255
                  - 115

            **Expected Result**

               Pairs were added to the KVS (``SetValue()`` returned positive result for each call)


         #. Get the key-value-pairs

            **Description**

               Call ``GetValue()`` for all the keys created in the last step

            **Expected Result**

               For each key the value specified in the last step is returned


         #. Try to get non-existing key-value-pair

            **Description**

               Call ``GetValue()`` for a not existing key

            **Expected Result**

               Error "KeyNotFound" is returned


         #. Check if key is in the KVS

            **Description**

               Call ``KeyExists()`` for all keys

            **Expected Result**

               For each key ``true`` is returned


         #. Check if key is not in the KVS

            **Description**

               Call ``KeyExists()`` for a not existing key

            **Expected Result**

               ``KeyExists()`` returns ``false``


         #. Get all keys at once

            **Description**

               Call ``GetAllKeys()``

            **Expected Result**

               A vector containing all the keys is returned


         #. Remove all key-value-pairs

            **Description**

               Call ``RemoveKey()`` for all keys

            **Expected Result**

               For each key ``true`` is returned


         #. Get all keys at once

            **Description**

               Call ``GetAllKeys()``

            **Expected Result**

               An empty vector is returned


   **Test Execution**

      #. **Description**

            Create folder ``/test/qt/kvs_functionality_QT`` on the target

         **Expected Result**

            Folder exists


      #. **Description**

            Copy the node structure file from

            ``/_dep_QNX_x86_64/etc/config/ar-20-11/STR_nodeStructure.ecucfg`` to the target

            into the folder ``opt/vrte/etc/config/ar-20-11/STR_nodeStructure.ecucfg`` and

            the generated node data ecucfg from

            ``/_build_qnx_x86_64/tests/VRTE_CT/gen/swcl_1/STR_persistency_demo__SWCL_1_nodeData.ecucfg``

            to the target into the folder

            ``/opt/vrte/apps/persistency_demo/etc/ecu-cfg/ar-20-11/STR_persistency_demo__SWCL_1_nodeData.ecucfg``

         **Expected Result**

            ecucfg available


      #. **Description**

            Copy the test binary from ``/_build_qnx_x86_64/tests/VRTE_QT/kvs_functionality_QT/kvs_functionality_QT``
            to the target into the folder ``/test/qt/kvs_functionality_QT``

         **Expected Result**

            Binary available


      #. **Description**

            Create folder ``/opt/vrte/share/demo/str-aap-ara-per/dbfiles`` on the target

         **Expected Result**

            Folder exists


      #. **Description**

            Set the environment variable ``PROCESSIDENTIFIER`` to ``persistency_demo`` on the target

         **Expected Result**

            environment variable is set


      #. **Description**

            Execute the test with ``/test/qt/kvs_functionality_QT/kvs_functionality_QT``

         **Expected Result**

            Output of the test (runtime varies)

            .. code::

               [==========] Running 2 tests from 1 test case.
               [----------] Global test environment set-up.
               [----------] 2 tests from kvs_functionality_QT
               [ RUN      ] kvs_functionality_QT.ComplexDataApis
               [       OK ] kvs_functionality_QT.ComplexDataApis (788 ms)
               [ RUN      ] kvs_functionality_QT.SimpleDataApis
               [       OK ] kvs_functionality_QT.SimpleDataApis (488 ms)
               [----------] 2 tests from kvs_functionality_QT (1280 ms total)

               [----------] Global test environment tear-down
               [==========] 2 tests from 1 test case ran. (1286 ms total)
               [  PASSED  ] 2 tests.
