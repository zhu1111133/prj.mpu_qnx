.. test_spec:: BtResetKey
   :id: TS_BINARY_RESET_KEY
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00426, SWS_PER_00477, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01079,
           PER_TPS_MANI_01138, PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01144, PER_TPS_MANI_01146, PER_TPS_MANI_01160,
           PER_TPS_MANI_01205,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_RESET_KEY
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if ``ResetKey()`` correctly resets the data of a key to its initial state defined in the manifest.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``ResetKey()`` is called with wrong key
      - Scenario 2: ``ResetKey()`` is called on modified keys (set new value or remove key)
      - Scenario 3: ``ResetKey()`` is called on non-modified keys
      - Scenario 4: ``ResetKey()`` is called with a key in a read-only KVS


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

              Delete any data stored for the application by removing all content in the folder `/opt/vrte/apps/ResetKey/var``

           **Expected Result**

              No data is stored for the application

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Create instance specifiers

           **Description**

              Create the required instance specifiers with the following function:

              - ``insKvs1 = InstanceSpecifier::Create("KeyValueStorage1")``
              - ``insKvs1 = InstanceSpecifier::Create("KeyValueStorage2")``

           **Expected Result**

              Function is successful


      - Scenario 1: ``ResetKey()`` is called with wrong key

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful


        #. Call ResetKey with wrong key

           **Description**

              Call ``ResetKey("randomKeyName")``

           **Expected Result**

              Function returns error ``kInitValueNotAvailable``


      - Scenario 2: ``ResetKey()`` is called on modified keys (set new value or remove key)

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful


        #. Update values

           **Description**

              Update the values of the keys with (``SetValue()``) as follows:

              - ``Key1_i8`` = 0
              - ``Key2_i16`` = 255
              - ``Key3_i32`` = 0

           **Expected Result**

              All operations are successful


        #. Remove keys

           **Description**

              Delete the following keys with (``RemoveKey()``):

              - ``Key7_float``
              - ``Key8_double``

           **Expected Result**

              All operations are successful


        #. Sync the changes

           **Description**

              Call ``SyncToStorage()``

           **Expected Result**

              Function is successful


        #. Close KeyValueStorage

           **Description**

              Close open KeyValueStorage by destructing the SharedHandle<KeyValueStorage> object

           **Expected Result**

              The KeyValueStorage is not open


        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful


        #. Call ResetKey and check that the KeyValueStorage content is as expected

           **Description**

              Call ResetKey for ``Key1_i8``, ``Key2_i16``, ``Key3_i32``, ``Key7_float``, ``Key8_double``, ``Key9_bool``, ``Key10_string``
              Check the key-value-pairs for valid content

           **Expected Result**

              - All ResetKey are successful

              - KeyValueStorage1 contains the following keys and their values
                (check with ``GetValue(<key>)``):

                 - Key1_i8 = -127
                 - Key2_i16 = -32767
                 - Key3_i32 = -100000
                 - Key7_float = 100.23456
                 - Key8_double = 400.345647368568
                 - Key9_bool = true
                 - Key10_string = "Prenom Nom"

              - KeyValueStorage1 does not contain the following keys with update strategy DELETE
                (check with ``GetValue(<key>)``):

                 - Key4_u8
                 - Key5_u16
                 - Key6_u32


        #. Sync the changes

           **Description**

              Call ``SyncToStorage()``

           **Expected Result**

              Function is successful


      - Scenario 3: ``ResetKey()`` is called on non-modified keys

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Function is successful


        #. Call ResetKey and check that the KeyValueStorage content is as expected

           **Description**

              Call ResetKey for ``Key1_i8``, ``Key2_i16``, ``Key3_i32``, ``Key7_float``, ``Key8_double``, ``Key9_bool``, ``Key10_string``
              Check the key-value-pairs for valid content

           **Expected Result**

              - All ResetKey are successful

              - KeyValueStorage1 contains the following keys and their values
                (check with ``GetValue(<key>)``):

                 - Key1_i8 = -127
                 - Key2_i16 = -32767
                 - Key3_i32 = -100000
                 - Key7_float = 100.23456
                 - Key8_double = 400.345647368568
                 - Key9_bool = true
                 - Key10_string = "Prenom Nom"

              - KeyValueStorage1 does not contain the following keys with update strategy DELETE
                (check with ``GetValue(<key>)``):

                 - Key4_u8
                 - Key5_u16
                 - Key6_u32


        #. Sync the changes

           **Description**

              Call ``SyncToStorage()``

           **Expected Result**

              Function is successful


      - Scenario 4: ``ResetKey()`` is called with a key in a read-only KVS

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully


        #. Open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(insKvs2)``

           **Expected Result**

              Function is successful


        #. Call ResetKey and check that the error code and the KeyValueStorage content is as expected

           **Description**

              Call ResetKey for ``Key1_i8``

           **Expected Result**

              - Function returns error ``kIllegalWriteAccess``

              - KeyValueStorage2 contains the following keys and their values
                (check with ``GetValue(<key>)``):

                 - Key1_i8 = -127


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtResetKey`` and execute ``BtResetKey``

         **Expected Result**

            - Output: ``Execution of the binary './BtResetKey' with filter '*' was successful``
            - File ``BtResetKey.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtResetKey_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 4 tests.``