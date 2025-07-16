.. test_spec:: BtOpenKeyValueStorage
   :id: TS_BINARY_OPEN_KEY_VALUE_STORAGE
   :status: accepted
   :tests: SWS_PER_00052, SWS_PER_00252, SWS_PER_00253, SWS_PER_00254, SWS_PER_00383, SWS_PER_00384, SB_LIB_RB_PER,
           TPS_MANI_01000, TPS_MANI_01020, TPS_MANI_01065, TPS_MANI_01079, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_OPEN_KEY_VALUE_STORAGE

   **Test Design**

      This test verifies that the ``OpenKeyValueStorage()`` function behaves as expected

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Call ``OpenKeyValueStorage()`` with valid KeyValueStorages
      - Scenario 2: Call ``OpenKeyValueStorage()`` with a valid FileStorage
      - Scenario 3: Call ``OpenKeyValueStorage()`` with a non-existent KeyValueStorage
      - Scenario 4: Call ``OpenKeyValueStorage()`` with a KeyValueStorage URI with "service:db:csv:" prefix and a ".csv" file ending

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing

      .. note::

         This test only partially tests [:need:`SWS_PER_00252`] by verifying that the file is created after installation.
         The testing of the file being created on update shall be tested in a test intended for updates.

         This test does not cover ``PerErrc::kIntegrityCorrupted``, ``PerErrc::kValidationFailed`` or
         ``PerErrc::kPhysicalStorageFailure`` error return values, because they are either not errors returned
         by ``OpenKeyValueStorage`` or impossible to implement in a binary test.


   **Test Details**

      - Test Preparation: Create the manifest
        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with following content:

              - AppDesign

                - FS

                  - Name: FileStorage1

                    Path: ``/opt/vrte/apps/BtOpenKeyValueStorage/var/fs1``

                    UpdateStrategy: KEEP_EXISTING

                    Port type: Read-write

                    ========  ========================================================  ================  ==============
                    Filename  Initial content file path                                 Initial contents  UpdateStrategy
                    ========  ========================================================  ================  ==============
                    File1     /opt/vrte/apps/BtOpenKeyValueStorage/per/initFiles/init1  Some content      KEEP_EXISTING
                    ========  ========================================================  ================  ==============

                - KVS

                  - Name: KeyValueStorage1

                    MinimumSustainedSize: 0

                    Path: ``/opt/vrte/apps/BtOpenKeyValueStorage/var/kvs1``

                    UpdateStrategy: KEEP_EXISTING

                    ============  ============  ==============
                    Name          Value         UpdateStrategy
                    ============  ============  ==============
                    Key1_i8                     DELETE
                    Key2_i16                    DELETE
                    Key3_i32                    DELETE
                    Key7_float    100.23456     KEEP_EXISTING
                    Key8_double   0             KEEP_EXISTING
                    Key9_bool     false         KEEP_EXISTING
                    Key10_string  "First Last"  KEEP_EXISTING
                    ============  ============  ==============

                  - Name: KeyValueStorage2

                    MinimumSustainedSize: 0

                    Path: ``/opt/vrte/apps/BtOpenKeyValueStorage/var/kvs2``

                    UpdateStrategy: KEEP_EXISTING

                    ============  =========  ==============
                    Name          Value      UpdateStrategy
                    ============  =========  ==============
                    Key4_u8       250        OVERWRITE
                    Key5_u16      65000      OVERWRITE
                    Key6_u32      100000     OVERWRITE
                    Key11_vector  <1 .. 10>  OVERWRITE
                    ============  =========  ==============

              - DeploymentData

                - FS

                  - Name: FileStorage1

                    Path: ``/opt/vrte/apps/BtOpenKeyValueStorage/var/fs1``

                    UpdateStrategy: KEEP_EXISTING

                    Port type: Read-write

                - KVS

                  - Name: KeyValueStorage1

                    MinimumSustainedSize: 0

                    Path: ``/opt/vrte/apps/BtOpenKeyValueStorage/var/kvs1``

                    UpdateStrategy: KEEP_EXISTING

                    ============  ================  ==============
                    Name          Value             UpdateStrategy
                    ============  ================  ==============
                    Key4_u8       255               KEEP_EXISTING
                    Key5_u16      65535             KEEP_EXISTING
                    Key6_u32      4294967294        KEEP_EXISTING
                    Key8_double   400.345647368568  KEEP_EXISTING
                    Key9_bool     true              KEEP_EXISTING
                    ============  ================  ==============

                  - Name: KeyValueStorage2

                    MinimumSustainedSize: 0

                    Path: ``/opt/vrte/apps/BtOpenKeyValueStorage/var/kvs2``

                    UpdateStrategy: KEEP_EXISTING


           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtOpenKeyValueStorage/var``

           **Expected Result**

              No data is stored for the application

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful


      - Scenario 1: Call ``OpenKeyValueStorage()`` with valid KeyValueStorages

        The intention of this test is to check that ``OpenKeyValueStorage()`` will succeed when called with valid KeyValueStorages,
        and that the key-value pairs defined in their manifests are installed according to the requirements SWS_PER_00252, SWS_PER_00253,
        SWS_PER_00254, SWS_PER_00383 and SWS_PER_00384. The expected results are as below:

        KeyValueStorage1

        +--------------+----------------+----------------------+---------------------------+------------------+
        | Key          | UpdateStrategy | AppDesign init value | DeploymentData init value | Installed value  |
        +==============+================+======================+===========================+==================+
        | Key1_i8      | DELETE         |                      |                           |                  |
        +--------------+----------------+----------------------+---------------------------+------------------+
        | Key2_i16     | DELETE         |                      |                           |                  |
        +--------------+----------------+----------------------+---------------------------+------------------+
        | Key3_i32     | DELETE         |                      |                           |                  |
        +--------------+----------------+----------------------+---------------------------+------------------+
        | Key4_u8      | KEEP_EXISTING  |                      | 255                       | 255              |
        +--------------+----------------+----------------------+---------------------------+------------------+
        | Key5_u16     | KEEP_EXISTING  |                      | 65535                     | 65535            |
        +--------------+----------------+----------------------+---------------------------+------------------+
        | Key6_u32     | KEEP_EXISTING  |                      | 4294967294                | 4294967294       |
        +--------------+----------------+----------------------+---------------------------+------------------+
        | Key7_float   | KEEP_EXISTING  | 100.23456            |                           | 100.23456        |
        +--------------+----------------+----------------------+---------------------------+------------------+
        | Key8_double  | KEEP_EXISTING  | 0                    | 400.345647368568          | 400.345647368568 |
        +--------------+----------------+----------------------+---------------------------+------------------+
        | Key9_bool    | KEEP_EXISTING  | false                | true                      | true             |
        +--------------+----------------+----------------------+---------------------------+------------------+
        | Key10_string | KEEP_EXISTING  | "First Last"         |                           | "First Last"     |
        +--------------+----------------+----------------------+---------------------------+------------------+

        KeyValueStorage2

        +--------------+----------------+----------------------+-----------------+
        | Key          | UpdateStrategy | AppDesign init value | Installed value |
        +==============+================+======================+=================+
        | Key4_u8      | OVERWRITE      | 250                  | 250             |
        +--------------+----------------+----------------------+-----------------+
        | Key5_u16     | OVERWRITE      | 65000                | 65000           |
        +--------------+----------------+----------------------+-----------------+
        | Key6_u32     | OVERWRITE      | 100000               | 100000          |
        +--------------+----------------+----------------------+-----------------+
        | Key11_vector | OVERWRITE      | <1 .. 10>            | <1 .. 10>       |
        +--------------+----------------+----------------------+-----------------+

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create instance specifiers for ``KeyValueStorage1`` and ``KeyValueStorage2``

           **Description**

              Create the instance specifiers with the following functions:

              -  ``insKvs1 = InstanceSpecifier::Create("KeyValueStorage1")``
              -  ``insKvs2 = InstanceSpecifier::Create("KeyValueStorage2")``

           **Expected Result**

              Functions are successful

        #. Open KeyValueStorage1 (Install manifest)

           **Description**

              Call ``OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Folders and files have been created and filled with initial content:

              - File: ``/opt/vrte/apps/BtOpenKeyValueStorage/var/kvs1/master`` exists

                - KeyValueStorage1 contains the following keys and their values (check with ``GetValue(<key>)``):

                  - Key4_u8 = 255
                  - Key5_u16 = 65535
                  - Key6_u32 = 4294967294
                  - Key7_float = 100.23456
                  - Key8_double = 400.345647368568
                  - Key9_bool = true
                  - Key10_string = "First Last"

                - KeyValueStorage1 does not contain the following keys (check with ``GetValue(<key>)``):
                  - Key1_i8
                  - Key2_i16
                  - Key3_i32


        #. Open KeyValueStorage2

           **Description**

              Call ``OpenKeyValueStorage(insKvs2)``

           **Expected Result**

              Folders and files have been created and filled with initial content:

              - File: ``/opt/vrte/apps/BtOpenKeyValueStorage/var/kvs2/master`` exists

                - KeyValueStorage2 contains the following keys and their values
                  (check with ``GetValue(<key>)``):

                  - Key4_u8 = 250
                  - Key5_u16 = 65000
                  - Key6_u32 = 100000
                  - Key11_vector = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}


      - Scenario 2: Call ``OpenKeyValueStorage()`` with a valid FileStorage

        The intention of this test is to check that ``OpenKeyValueStorage()`` will fail with ``kStorageNotFound`` when called
        incorrectly with a FileStorage.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create an instance specifier for ``FileStorage1``

           **Description**

              Create the instance specifier with the following function:

              -  ``instanceSpecifier = InstanceSpecifier::Create("FileStorage1")``

           **Expected Result**

              Function is successful

        #. Check that FileStorage1 is a valid storage

           **Description**

              Call ``OpenFileStorage(instanceSpecifier)``

           **Expected Result**

              Function is successful

        #. Try to open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(instanceSpecifier)``

           **Expected Result**

              Function returns error ``kStorageNotFound``


      - Scenario 3: Call ``OpenKeyValueStorage()`` with a non-existent KeyValueStorage

        The intention of this test is to check that ``OpenKeyValueStorage()`` will fail with ``kStorageNotFound`` when called
        on a non-existent KeyValueStorage.

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create an instance specifier for a non-existent KeyValueStorage

           **Description**

              Create the instance specifier with the following function:

              -  ``instanceSpecifier = InstanceSpecifier::Create("ImaginaryKeyValueStorage")``

           **Expected Result**

              Function is successful

        #. Try to open KeyValueStorage

           **Description**

              Call ``OpenKeyValueStorage(instanceSpecifier)``

           **Expected Result**

              Function returns error ``kStorageNotFound``

      - Scenario 4: Call ``OpenKeyValueStorage()`` with a KeyValueStorage URI with "service:db:csv:" prefix and a ".csv" file ending

        The intention of this test is to check that ``OpenKeyValueStorage()`` will succeed when called with a KeyValueStorage that has an old,
        R22-06 style URI with a ``service:db:csv:`` prefix, and a ``.csv`` file ending for backwards compatibility. The expected results are as below:

        KeyValueStorage3

        +--------------+----------------+----------------------+---------------------------+------------------+
        | Key          | UpdateStrategy | AppDesign init value | DeploymentData init value | Installed value  |
        +==============+================+======================+===========================+==================+
        | Key1_i8      | KEEP_EXISTING  | 123                  | 123                       | 123              |
        +--------------+----------------+----------------------+---------------------------+------------------+

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Create an instance specifier for ``KeyValueStorage3``

           **Description**

              Create the instance specifier with the following function:

              -  ``insKvs = InstanceSpecifier::Create("KeyValueStorage3")``

           **Expected Result**

              Function is successful

        #. Open KeyValueStorage3 (Install manifest)

           **Description**

              Call ``kvsHandle = OpenKeyValueStorage(insKvs)``

           **Expected Result**

              Folders and files have been created and filled with initial content:

              - File: ``/opt/vrte/apps/BtOpenKeyValueStorage/var/kvs3.csv/master`` exists

                - ``kvsHandle->GetValue<int8_t>("Key1_i8")`` returns 123


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtOpenKeyValueStorage`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtOpenKeyValueStorage' with filter '*' was successful``
            - File ``BtOpenKeyValueStorage.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtOpenKeyValueStorage_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 4 tests.``
