.. test_spec:: BtGetCurrentKeyValueStorageSize
   :id: TS_BINARY_GET_CURRENT_KEY_VALUE_STORAGE_SIZE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00405, SWS_PER_00472, SWS_PER_00491, SB_LIB_RB_PER,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020,
           PER_TPS_MANI_01065, PER_TPS_MANI_01079, PER_TPS_MANI_01138, PER_TPS_MANI_01139, PER_TPS_MANI_01140,
           PER_TPS_MANI_01205, PER_TPS_MANI_01206, PER_TPS_MANI_01321, PER_TPS_MANI_01322, PER_TPS_MANI_01160
   :satisfied_by: TR_BINARY_GET_CURRENT_KEY_VALUE_STORAGE_SIZE_S1_S7,
                  TR_BINARY_GET_CURRENT_KEY_VALUE_STORAGE_SIZE_S8_P1,
                  TR_BINARY_GET_CURRENT_KEY_VALUE_STORAGE_SIZE_S8_P2,
                  TR_BINARY_GET_CURRENT_KEY_VALUE_STORAGE_SIZE_S8_P3
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if ``GetCurrentKeyValueStorageSize()`` correctly determines the size of the KeyValueStorage.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``GetCurrentKeyValueStorageSize()`` is called on a not existing KeyValueStorage that is not defined in manifest
      - Scenario 2: ``GetCurrentKeyValueStorageSize()`` is called on a not existing KeyValueStorage that is defined in manifest
      - Scenario 3: ``GetCurrentKeyValueStorageSize()`` is called on an empty KeyValueStorage
      - Scenario 4: ``GetCurrentKeyValueStorageSize()`` is called on a filled and open KeyValueStorage (no redundancy, no CRC)
      - Scenario 5: ``GetCurrentKeyValueStorageSize()`` is called on a filled and open KeyValueStorage (no redundancy, CRC)
      - Scenario 6: ``GetCurrentKeyValueStorageSize()`` is called on a filled and open KeyValueStorage (redundancy, CRC)
      - Scenario 7: ``GetCurrentKeyValueStorageSize()`` is called on a filled and open KeyValueStorage (redundancy, no CRC)
      - Scenario 8: ``GetCurrentKeyValueStorageSize()`` is called on a filled and open KeyValueStorage with an existing backup

      .. warning::
         This test can only be executed in the specified order.

         Reason:

         - KVS cannot be deleted once they are created as Deinitialize and Initialize can only be called once.
         - Running an update needs a Deinitialize/Initialize sequence to load the new configuration.


      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing

      This test is written differently than the other tests as the test steps have to be repeated with different input data.
      To not duplicate a lot of text and make it hardly possible to see the differences, this approach was chosen.

      The part of the test that needs to be done multiple times is started with a table that holds the variables and the possible
      values. These are then referenced in the text with ``{{param.<name>}}``.


   **Test Details**

      - Test Preparation

        #. Manifest creation

           **Description**

              Create manifests with following content:

              - Manifest 1:

                - KVS

                  - Name: KeyValueStorage1

                     Redundancy: none

                     CRC: none

                     MinimumSustainedSize: 0

                     Path: ``/opt/vrte/apps/BtGetCurrentKeyValueStorageSize/var/kvs1``

                     Storage.version: 1.0.0-0

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-only

                     No key value pairs are specified in the KeyValueStorage


                  - Parametrized KeyValueStorages

                     The following KeyValueStorages have to be created:

                     ================  ========  =====================  =========
                     KvsName           KvsShort  Redundancy             CRC
                     ================  ========  =====================  =========
                     KeyValueStorage2  kvs2      none                   none
                     KeyValueStorage3  kvs3      none                   CRC_J1850
                     KeyValueStorage4  kvs4      M-out-of-N (M=2, N=3)  CRC_J1850
                     KeyValueStorage5  kvs5      M-out-of-N (M=2, N=3)  none
                     ================  ========  =====================  =========

                     - Name: {{param.KvsName}}

                        Redundancy: {{param.Redundancy}}

                        CRC: {{param.CRC}}

                        MinimumSustainedSize: 0

                        Path: ``/opt/vrte/apps/BtGetCurrentKeyValueStorageSize/var/{{param.KvsShort}}``

                        Storage.version: 1.0.0-0

                        UpdateStrategy: KEEP_EXISTING

                        Port type: Read-write

                        ============  ================  ==============
                        Name          Value             UpdateStrategy
                        ============  ================  ==============
                        Key1_i8       -127              KEEP_EXISTING
                        Key2_i16      -32767            KEEP_EXISTING
                        Key3_i32      -100000           KEEP_EXISTING
                        Key7_float    100.23456         KEEP_EXISTING
                        Key8_double   400.345647368568  KEEP_EXISTING
                        Key9_bool     true              KEEP_EXISTING
                        Key10_string  "Prenom Nom"      KEEP_EXISTING
                        ============  ================  ==============


              - Manifest 2:

                This manifest is needed as, when it is loaded after the first manifest it updates KeyValueStorage2 (SWC-version is higher).
                During the update a backup is created which is needed for the test.

                - KVS

                  - Name: KeyValueStorage2

                     Redundancy: none

                     CRC: none

                     MinimumSustainedSize: 0

                     Path: ``/opt/vrte/apps/BtGetCurrentKeyValueStorageSize/var/kvs2``

                     Storage.version: 2.0.0-0

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-only

                     ============  ================  ==============
                     Name          Value             UpdateStrategy
                     ============  ================  ==============
                     Key1_i8       -127              KEEP_EXISTING
                     Key2_i16      -32767            KEEP_EXISTING
                     Key3_i32      -100000           KEEP_EXISTING
                     Key7_float    100.23456         KEEP_EXISTING
                     Key8_double   400.345647368568  KEEP_EXISTING
                     Key9_bool     true              KEEP_EXISTING
                     Key10_string  "Prenom Nom"      KEEP_EXISTING
                     ============  ================  ==============

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtGetCurrentKeyValueStorageSize/var``

           **Expected Result**

              No data is stored for the application


        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful


      - Scenario 1: ``GetCurrentKeyValueStorageSize()`` is called on a not existing KeyValueStorage that is not defined in manifest

        #. Create instance specifier

           **Description**

              Create the required instance specifier with ``insKvsNotThere = InstanceSpecifier::Create("KeyValueStorageNotThere")``

           **Expected Result**

              Function is successful


        #. Get the size of a non-existing KeyValueStorage

           **Description**

              Call ``GetCurrentKeyValueStorageSize(insKvsNotThere)``

           **Expected Result**

              Function returns error ``kStorageNotFound``


      - Scenario 2: ``GetCurrentKeyValueStorageSize()`` is called on a not existing KeyValueStorage that is defined in manifest

        #. Create instance specifier

           **Description**

              Create the required instance specifier with ``insKvs = InstanceSpecifier::Create("KeyValueStorage2")``

           **Expected Result**

              Function is successful


        #. Get the size of KeyValueStorage2

           **Description**

              Call ``GetCurrentKeyValueStorageSize(insKvs)``

              Use KeyValueStorage2 as its size shall not be 0 when it is installed.

           **Expected Result**

              Function is successful and returns the size ``0``


      - Scenario 3: ``GetCurrentKeyValueStorageSize()`` is called on an empty KeyValueStorage

        #. Create instance specifier

           **Description**

              Create the required instance specifiers with ``insKvs<n> = InstanceSpecifier::("KeyValueStorage<n>")`` for
              ``<n>`` in ``{1, 2, 3, 4, 5}``

           **Expected Result**

              Functions are successful (failure will throw an exception, causing the test to fail)


        #. Check the size of KeyValueStorage1 before installing it

           **Description**

              Call ``GetCurrentKeyValueStorageSize(insKvs1)``

           **Expected Result**

              Function is successful and returns the size ``0``


        #. Install all storages defined in the manifest

           **Description**

              Call ``OpenKeyValueStorage(insKvs<n>)`` with ``<n>`` in ``{1, 2, 3, 4, 5}``

           **Expected Result**

              KeyValueStorages have been created and filled with the defined key value pairs.

              Files in the filesystem:

              - ``/opt/vrte/apps/BtGetCurrentKeyValueStorageSize/var/kvs1``
              - ``/opt/vrte/apps/BtGetCurrentKeyValueStorageSize/var/kvs2``
              - ``/opt/vrte/apps/BtGetCurrentKeyValueStorageSize/var/kvs3``
              - ``/opt/vrte/apps/BtGetCurrentKeyValueStorageSize/var/kvs4``
              - ``/opt/vrte/apps/BtGetCurrentKeyValueStorageSize/var/kvs5``

              Content of the KeyValueStorage2 to KeyValueStorage5 (check with ``GetValue(<key>)``):

              - Key1_i8 = -127
              - Key2_i16 = -32767
              - Key3_i32 = -100000
              - Key7_float = 100.23456
              - Key8_double = 400.345647368568
              - Key9_bool = true
              - Key10_string = "Prenom Nom"


        #. Check the size of KeyValueStorage1 after installation

           **Description**

              Call ``GetCurrentKeyValueStorageSize(insKvs1)``

           **Expected Result**

              Function is successful and returns the size ``8192`` (the size consists of the storage directory [4096] and user data directory [4096])


      - Parametrized Scenarios

        The following Scenario has to be run multiple times with the given parameters

        ==========  ================  ========  =====================  =========
        Scenario    KeyValueStorage   KvsShort  Redundancy             CRC
        ==========  ================  ========  =====================  =========
        Scenario 4  KeyValueStorage2  Kvs2      none                   none
        Scenario 5  KeyValueStorage3  Kvs3      none                   CRC_J1850
        Scenario 6  KeyValueStorage4  Kvs4      M-out-of-N (M=2, N=3)  CRC_J1850
        Scenario 7  KeyValueStorage5  Kvs5      M-out-of-N (M=2, N=3)  none
        ==========  ================  ========  =====================  =========

        - {{param.Scenario}}: ``GetCurrentKeyValueStorageSize()`` is called on a filled KeyValueStorage (Redundancy: {{param.Redundancy}}, CRC: {{param.CRC}})

          #. Create instance specifier

             **Description**

                Create the required instance specifier with ``insKvs = InstanceSpecifier::Create({{param.KeyValueStorage}})``

             **Expected Result**

                Function is successful


          #. Get the size of the KeyValueStorage

             **Description**

                Call ``GetCurrentKeyValueStorageSize(insKvs)``

             **Expected Result**

                Function is successful and returns the size:

                - Scenario4:  ``12288``
                - Scenario5:  ``12296``
                - Scenario6:  ``24584``
                - Scenario7:  ``24576``


          #. Open KeyValueStorage

             **Description**

                Call ``OpenKeyValueStorage(insKvs)``

             **Expected Result**

                Function is successful


          #. Get the size of the opened KeyValueStorage

             **Description**

                Call ``GetCurrentKeyValueStorageSize(insKvs)``

             **Expected Result**

                Function is successful and returns the size:

                - Scenario4:  ``12288``
                - Scenario5:  ``12296``
                - Scenario6:  ``24584``
                - Scenario7:  ``24576``


          #. Modify Key content

             **Description**

                Call ``SetValue("Key10_string", "This is now a longer string!")`` (28 chars)

                Call ``SyncToStorage()``

             **Expected Result**

                Functions are successful

                ``GetValue("Key10_string")`` returns "This is now a longer string!"


          #. Get the size of KeyValueStorage

             **Description**

                Call ``GetCurrentKeyValueStorageSize({{param.InstanceSpecifier}})``

             **Expected Result**

                Function is successful and returns the size:

                - Scenario4:  ``12288``
                - Scenario5:  ``12296``
                - Scenario6:  ``24584``
                - Scenario7:  ``24576``


          #. Add new Keys

             **Description**

               Call ``SetValue("Key11_string", "Cupidatat dolore labore anim consequat duis ullamco.")`` (52 chars)
               Call ``SetValue("Key12_string", "Sunt amet enim ullamco est do minim laboris incididunt occaecat fugiat labore ut nostrud amet.")`` (94 chars)
               Call ``SetValue("Key12_string", "Irure cillum non ullamco laborum Lorem ea occaecat est aliqua tempor cillum.")`` (76 chars)

               Call ``SyncToStorage()``

             **Expected Result**

                Functions are successful

                ``GetValue()`` with the newly added keys returns the expected text


          #. Get the size of KeyValueStorage

             **Description**

                Call ``GetCurrentKeyValueStorageSize({{param.InstanceSpecifier}})``

             **Expected Result**

                Function is successful and returns the size:

                - Scenario4:  ``12288``
                - Scenario5:  ``12296``
                - Scenario6:  ``24584``
                - Scenario7:  ``24576``


      - Scenario 8: ``GetCurrentKeyValueStorageSize()`` is called on a filled KeyValueStorage with an existing backup

        #. Create instance specifier

           **Description**

              Create the required instance specifier with ``insKvs = InstanceSpecifier::Create("KeyValueStorage2")``

           **Expected Result**

              Function is successful


        #. Check that KeyValueStorage2 is not yet installed

           **Description**

              Call ``GetCurrentKeyValueStorageSize(insKvs)``

           **Expected Result**

              Function is successful and returns the size ``0``


        #. Close the application

           **Description**

              Exit the application

           **Expected Result**

              Application ended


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


        #. Create instance specifier

           **Description**

              Create the required instance specifier with ``insKvs = InstanceSpecifier::Create("KeyValueStorage2")``

           **Expected Result**

              Function is successful


        #. Verify the size of KeyValueStorage2 before opening it again

           **Description**

              Call ``GetCurrentKeyValueStorageSize(insKvs)``

           **Expected Result**

              Function is successful and returns the size ``12288``

              .. note::
                 The size was calculated by getting the sum of the following:

                 - Storage directory (4096)
                 - User data directory (4096)
                 - KeyValueStorage2 master file (4096)


        #. Install the new manifest, creating the backup

           **Description**

              Call ``OpenKeyValueStorage(insKvs)``

           **Expected Result**

              KeyValueStorage is opened correctly

              Backup of the old data has been created in "/opt/vrte/apps/BtGetCurrentKeyValueStorageSize/var/kvs2/backup"

              The key-value pairs were installed correctly with the values:

              - Key1_i8 = -127
              - Key2_i16 = -32767
              - Key3_i32 = -100000
              - Key7_float = 100.23456
              - Key8_double = 400.345647368568
              - Key9_bool = true
              - Key10_string = "Prenom Nom"


        #. Check the size of KeyValueStorage2 after the backup has been created

           **Description**

              Call ``GetCurrentKeyValueStorageSize(insKvs)``

           **Expected Result**

              Function is successful and returns the size ``20480``

              .. note::
                 The size was calculated by getting the sum of the following:

                 - Storage directory (4096)
                 - User data directory (4096)
                 - Backup directory (4096)
                   - Backup of KeyValueStorage2 master file (4096)
                 - KeyValueStorage2 master file (4096)


        #. Close the application

           **Description**

              Exit the application

           **Expected Result**

              Application ended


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


        #. Create instance specifier

           **Description**

              Create the required instance specifier with ``insKvs = InstanceSpecifier::Create("KeyValueStorage2")``

           **Expected Result**

              Function is successful


        #. Verify the size of KeyValueStorage2 before opening it again

           **Description**

              Call ``GetCurrentKeyValueStorageSize(insKvs)``

           **Expected Result**

              Function is successful and returns the size ``20480``

              .. note::
                 The size was calculated by getting the sum of the following:

                 - Storage directory (4096)
                 - User data directory (4096)
                 - Backup directory (4096)
                   - Backup of KeyValueStorage2 master file (4096)
                 - KeyValueStorage2 master file (4096)


        #. Reopen KeyValueStorage2, removing the backup

           **Description**

              Call ``OpenKeyValueStorage(insKvs)``

           **Expected Result**

              KeyValueStorage is opened correctly


        #. Check the size of KeyValueStorage2 after the backup has been removed

           **Description**

              Call ``GetCurrentKeyValueStorageSize(insKvs)``

           **Expected Result**

              Function is successful and returns the size ``12288``

              .. note::
                 The size was calculated by getting the sum of the following:

                 - Storage directory (4096)
                 - User data directory (4096)
                 - KeyValueStorage2 master file (4096)

   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/GetCurrentKeyValueStorageSize`` and execute ``run.sh``

         **Expected Result**

            - Output:

              .. code::

                 Execution of the binary 'BtGetCurrentKeyValueStorageSize' with filter 'S1_to_S7' was successful
                 Execution of the binary 'BtGetCurrentKeyValueStorageSize' with filter 'S8Part1' was successful
                 Execution of the binary 'BtGetCurrentKeyValueStorageSize' with filter 'S8Part2' was successful
                 Execution of the binary 'BtGetCurrentKeyValueStorageSize' with filter 'S8Part3' was successful

            - File ``BtGetCurrentKeyValueStorageSize_S1_to_S7.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetCurrentKeyValueStorageSize_S8Part1.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetCurrentKeyValueStorageSize_S8Part2.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetCurrentKeyValueStorageSize_S8Part3.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)

            - File ``BtGetCurrentKeyValueStorageSize_S1_to_S7_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 7 tests.``
            - File ``BtGetCurrentKeyValueStorageSize_S8Part1_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtGetCurrentKeyValueStorageSize_S8Part2_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
            - File ``BtGetCurrentKeyValueStorageSize_S8Part3_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 1 tests.``
