.. When rewriting please check SWS_PER_00452, SWS_PER_00453

.. test_spec:: KvsBestEffortRecovery
   :id: TS_BINARY_KVS_BEST_EFFORT_RECOVERY
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00333
   :tags: needs_rework, test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if as much as possible KVS data can be restored if data is corrupted.

      The following scenarios have been identified and will be tested:

      - Scenario 1: Operation of a big list of keys-value-pairs: add, save, destroy and recover of key-value-pair

      Used Methods to determine the test content:

      - Requirement based Test
      - Scenario testing

   **Test Details**

      - Scenario 1: Operation of a big list of keys-value-pairs

         #. Preparation

            **Description**

               Create manifest file with the following settings:

               - KVS

                  Name: DB1_R_PORT

                  Redundancy: CRC enabled

                  Path: ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1``

                  UpdateStrategy: KEEP_EXISTING

                  No initial content is defined

            **Expected Result**

               Manifest file is created

         #. Set internal counter ``N`` to 0

            **Description**

               Set a value so that in can be used over all tests as a counter

            **Expected Result**

               ``N`` is zero

         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent``

            **Expected Result**

               No data is stored for the application

         #. Create application data

            **Description**

               Create 100 Key Value Pairs.

            **Expected Result**

               100 keys are stored for the application

         #. Determine block number

            **Description**

               calculate from the file ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1`` the current number of blocks used

            **Expected Result**

               a number greater than 2

         #. Corrupt data in block ``N``

            **Description**

               change 1 byte in block number ``N`` of the file ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1``

            **Expected Result**

               file is corrupted

         #. Call ``KvsImpl::init()``

            **Description**

                Call ``KvsImpl::init()`` again to try to read in corrupted data

            **Expected Result**

                ``KvsImpl::init()`` fails with error

         #. Call ``RecoverKeyValueStorage`` to read the data

            **Description**

                Call ``RecoverKeyValueStorage`` to repair the data on disk.

            **Expected Result**

                Keys and values except that depends on block ``N`` should be rebuild

         #. Call ``KvsImpl::init()``

            **Description**

                Call ``KvsImpl::init()`` again to try to read in repaired data

            **Expected Result**

                ``KvsImpl::init()`` succeeded without error


         #. Call ``KvsImpl::GetAllKeys()``

            **Description**

                Call ``KvsImpl::GetAllKeys()`` to check how many keys could be read in

            **Expected Result**

                result must contain all keys except that keys that are corrupted by the missing block ``N``


         #. Increment ``N`` and redo test

            **Description**

                Increment ``N`` and redo this test scenario at the point **Delete application data** above if ``N`` is
                lower than the value calculated in **Determine block number**


      - Scenario 2: file header corrupted

         #. Preparation

            **Description**

               Create manifest file with the following settings:

               - KVS

                  Name: DB1_R_PORT

                  Redundancy: CRC enabled

                  Path: ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1``

                  UpdateStrategy: KEEP_EXISTING

                  No initial content is defined

            **Expected Result**

               Manifest file is created

         #. Create keys with magic value

            **Description**

               Create keys with vector<uint8_t> that contains a valid ``KvsMetaData`` with a valid magic.
               select for the key and value pair a size that the greatest common divisor of it and
               the value of ``pipeline::CBlockDriver::blockSize`` is as low as possible.
               Create a number of keys that two blocks are filled as much as possible.

            **Expected Result**

               two blocks filled with keys that contains a valid ``KvsMetaData`` as payload

         #. Corrupt data in block 0

            **Description**

               change 1 byte in block number 0 of the file ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1``

            **Expected Result**

                FileHeader is corrupted

         #. Call ``KvsImpl::init()``

            **Description**

                Call ``KvsImpl::init()`` again to try to read in corrupted data

            **Expected Result**

                ``KvsImpl::init()`` fails with error

         #. Call ``RecoverKeyValueStorage`` to read the data

            **Description**

                Call ``RecoverKeyValueStorage`` to repair the data on disk.

            **Expected Result**

                Keys and values of block 1 should be rebuild

         #. Call ``KvsImpl::init()``

            **Description**

                Call ``KvsImpl::init()`` again to try to read in repaired data

            **Expected Result**

                ``KvsImpl::init()`` succeeded without error

         #. Call ``KvsImpl::GetAllKeys()``

            **Description**

                Call ``KvsImpl::GetAllKeys()`` to check how many keys could be read in

            **Expected Result**

                result must contain all keys except that keys that are corrupted by the missing block 0

      - Scenario 3: magic in payload recovery

         #. Preparation

            **Description**

               Create manifest file with the following settings:

               - KVS

                  Name: DB1_R_PORT

                  Redundancy: CRC enabled

                  Path: ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1``

                  UpdateStrategy: KEEP_EXISTING

                  No initial content is defined

            **Expected Result**

               Manifest file is created

         #. Create keys with magic value

            **Description**

               Create keys with vector<uint8_t> that contains a valid ``KvsMetaData`` with a valid magic.
               select for the key and value pair a size that the greatest common divisor of it and
               the value of ``pipeline::CBlockDriver::blockSize`` is as low as possible.
               Create a number of keys that three blocks are filled as much as possible.

            **Expected Result**

               three blocks filled with keys that contains a valid ``KvsMetaData`` as payload

         #. Corrupt data in block 0

            **Description**

               change 1 byte in block number 1 of the file ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1``

            **Expected Result**

               FileHeader is not corrupted, but data in block 1 is not readable

         #. Call ``KvsImpl::init()``

            **Description**

                Call ``KvsImpl::init()`` again to try to read in corrupted data

            **Expected Result**

                ``KvsImpl::init()`` fails with error

         #. Call ``RecoverKeyValueStorage`` to read the data

            **Description**

                Call ``RecoverKeyValueStorage`` to repair the data on disk.

            **Expected Result**

                Keys and values of block 1 should be rebuild

         #. Call ``KvsImpl::init()``

            **Description**

                Call ``KvsImpl::init()`` again to try to read in repaired data

            **Expected Result**

                ``KvsImpl::init()`` succeeded without error

         #. Call ``KvsImpl::GetAllKeys()``

            **Description**

                Call ``KvsImpl::GetAllKeys()`` to check how many keys could be read in

            **Expected Result**

                result must contain all keys except that keys that are corrupted by the missing block 1

      - Scenario 4: file end corrupted

         #. Preparation

            **Description**

               Create manifest file with the following settings:

               - KVS

                  Name: DB1_R_PORT

                  Redundancy: CRC enabled

                  Path: ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1``

                  UpdateStrategy: KEEP_EXISTING

                  No initial content is defined

            **Expected Result**

               Manifest file is created

         #. Create keys with magic value

            **Description**

               Create keys with vector<uint8_t> that contains a valid ``KvsMetaData`` with a valid magic.
               select for the key and value pair a size that the greatest common divisor of it and
               the value of ``pipeline::CBlockDriver::blockSize`` is as low as possible.
               Create a number of keys that two blocks are filled as much as possible.

            **Expected Result**

               two blocks filled with keys that contains a valid ``KvsMetaData`` as payload

         #. Corrupt data in block 1

            **Description**

               change 1 byte in block number 1 of the file ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1``

            **Expected Result**

                FileHeader is corrupted

         #. Call ``KvsImpl::init()``

            **Description**

                Call ``KvsImpl::init()`` again to try to read in corrupted data

            **Expected Result**

                ``KvsImpl::init()`` fails with error

         #. Call ``RecoverKeyValueStorage`` to read the data

            **Description**

                Call ``RecoverKeyValueStorage`` to repair the data on disk.

            **Expected Result**

                Keys and values of block 0 should be rebuild

         #. Call ``KvsImpl::init()``

            **Description**

                Call ``KvsImpl::init()`` again to try to read in repaired data

            **Expected Result**

                ``KvsImpl::init()`` succeeded without error

         #. Call ``KvsImpl::GetAllKeys()``

            **Description**

                Call ``KvsImpl::GetAllKeys()`` to check how many keys could be read in

            **Expected Result**

                result must contain all keys except that keys that are corrupted by the missing block 1

   **Test Execution**

      #. **Description**

            Prepare the environment for running the test.

            Run from root folder of the git repo ``str-aap-ara-per``:

            - Windows: ``.\tools\vvc_ws\docker-str-run.bat``
            - Linux: ``.\tools\vvc_ws\docker-str-run.sh``

         **Expected Result**

            The docker is started with the required files preloaded into the image.


      #. **Description**

            Connect to the QNX image through SSH using ``ssh root@localhost -p 2210``

         **Expected Result**

            Connection is established and a shell inside the QNX-Image is open


      #. **Description**

            Run the test ``/tmp/qnx_test.sh test 1 EQU KvsBestEffortRecovery_QT``

         **Expected Result**

            .. code::

               Test Case:   KvsBestEffortRecovery.UC1               Passed
               Test Case:   KvsBestEffortRecovery.UC2               Passed
               Test Case:   KvsBestEffortRecovery.UC3               Passed
               Test Case:   KvsBestEffortRecovery.UC4               Passed
