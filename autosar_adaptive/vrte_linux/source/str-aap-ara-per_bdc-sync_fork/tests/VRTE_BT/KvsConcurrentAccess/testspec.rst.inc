.. test_spec:: KvsConcurrentAccess
   :id: TS_BINARY_KVS_CONCURRENT_ACCESS
   :tags: needs_rework
   :status: accepted
   :tests: SWS_PER_00042, SWS_PER_00043, SWS_PER_00046, SWS_PER_00047, SWS_PER_00048, SWS_PER_00049,
           SWS_PER_00309, SWS_PER_00332, SWS_PER_00365

   **Test Design**

      This test checks if concurrent access to the KVS APIs is possible and has no impact on data integrity and program functionality.

      The following scenarios have been identified and will be tested:

      - Scenario 1: Operations on single key-value-pair: Add, Get, Remove and Check existence of key-value-pair
      - Scenario 2: Operations on all key-value-pairs: GetAllKeys and RemoveAllKeys
      - Scenario 3: Save to storage and discarding of pending changes

      .. note::
         Several threads are required to test concurrent access the to FS.
         The exact behavior depends on many factors like scheduling policy, CPU utilization caused by programs running on the test device an so on.
         It is not possible to exactly predict the program behavior and construct the test script in order to test concurrency in a pre-defined way.

         For testing, several threads are running in parallel with the same priority.
         Preemptive scheduling (Round robin) will make sure that the tested functionality will be concurrently accessed.
         Tests cases shall be implemented in a way that they can run infinitely and duration is configurable.

      Used Methods to determine the test content:

      - Requirement based Test
      - Scenario testing


   **Test Details**

      - Scenario 1: Operations on single key-value-pair

         #. Preparation

            **Description**

               Create manifest file with the following settings:

               - KVS

                  Name: DB1_R_PORT

                  Redundancy: disabled

                  Path: ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1``

                  UpdateStrategy: KEEP_EXISTING

                  No initial content is defined

            **Expected Result**

               Manifest file is created


         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent``

            **Expected Result**

               No data is stored for the application


         #. Spawn threads

            **Description**

               Spawn six threads. All threads are running at same priority. Each two threads are executing the same code.

            **Expected Result**

               All six threads are running.


         #. All threads: OpenKeyValueStorage

            **Description**

               On start of each thread the KVS shall be opened with ``OpenKeyValueStorage(DB1_R_PORT)``

            **Expected Result**

               Operation succeeds, valid shared handle is returned


         #. Thread1 and Thread2 (Repeat until test is stopped)

            =======================================================================  ====================================================================
            Description                                                              Expected Result
            =======================================================================  ====================================================================
            Generate random number X in range of 1..10                               Random number is available
            Add key-value-pair with Key=KeyX, Value=X (eg. ``SetValue("Key3", 3)``)  Operation is successful
            =======================================================================  ====================================================================


         #. Thread3 and Thread4 (Repeat until test is stopped)

            =======================================================================  ====================================================================
            Description                                                              Expected Result
            =======================================================================  ====================================================================
            Generate random number X in range of 1..10                               Random number is available
            Check if KeyX exists by calling ``KeyExists()``                          Operation is successful
            If KeyX exists, remove it by calling ``RemoveKey()``                     Operation is successful
            =======================================================================  ====================================================================


         #. Thread5 and Thread6 (Repeat until test is stopped)

            =======================================================================  ====================================================================
            Description                                                              Expected Result
            =======================================================================  ====================================================================
            Generate random number X in range of 1..10                               Random number is available
            Get the value of KeyX by calling ``GetValue()``                          value == x if the key exists, otherwise ``kKeyNotFound`` is returned
            =======================================================================  ====================================================================


      - Scenario 2: Operations on all key-value-pairs

         #. Preparation

            **Description**

               Create manifest file with the following settings:

               - KVS

                  Name: DB1_R_PORT

                  Redundancy: disabled

                  Path: ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1``

                  UpdateStrategy: KEEP_EXISTING

                  No initial content is defined

            **Expected Result**

               Manifest file is created


         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent``

            **Expected Result**

               No data is stored for the application


         #. Spawn threads

            **Description**

               Spawn eight threads. All threads are running at same priority. Each two threads are executing the same code.

            **Expected Result**

               All eight threads are running.


         #. All threads: OpenKeyValueStorage

            **Description**

               On start of each thread the KVS shall be opened with ``OpenKeyValueStorage(DB1_R_PORT)``

            **Expected Result**

               Operation succeeds, valid shared handle is returned


         #. Thread1 and Thread2 (Repeat until test is stopped)

            **Description**

               Add 100 key-value-pairs (One by one).

               Follow the schema Key=KeyX, Value=X, X=1..100

               Example: ``SetValue("Key53", 53)``

            **Expected Result**

               Operation is successful


         #. Thread3 and Thread4 (Repeat until test is stopped)

            **Description**

               Get all key-value-pairs by calling ``GetAllKeys()``

            **Expected Result**

               Operation successful and size of the returned vector is <= 100


         #. Thread5 and Thread6 (Repeat until test is stopped)

            =========================================================  ====================================================================
            Description                                                Expected Result
            =========================================================  ====================================================================
            Pause (sleep)  execution by 2 seconds (no busy wait!)      Operation is successful
            Remove all key-value-pairs by calling ``RemoveAllKeys()``  Operation is successful
            =========================================================  ====================================================================


         #. Thread7 and Thread8 (Repeat until test is stopped)

            =========================================================  ====================================================================
            Description                                                Expected Result
            =========================================================  ====================================================================
            Generate random number X in range of 1..100                Random number is available
            Get the value of KeyX by calling ``GetValue()``            value == x if the key exists, otherwise ``kKeyNotFound`` is returned
            =========================================================  ====================================================================


      - Scenario 3: Save to storage and discarding of pending changes

         #. Preparation

            **Description**

               Create manifest file with the following settings:

               - FS

                  Name: DB1_R_PORT

                  Redundancy: disabled

                  Path: ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1``

                  UpdateStrategy: KEEP_EXISTING

                  No initial content is defined

            **Expected Result**

               Manifest file is created


         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent``

            **Expected Result**

               No data is stored for the application


         #. Spawn threads

            **Description**

               Spawn eight threads. All threads are running at same priority. Each two threads are executing the same code.

            **Expected Result**

               All eight threads are running.


         #. All threads: OpenKeyValueStorage

            **Description**

               On start of each thread the KVS shall be opened with ``OpenKeyValueStorage(DB1_R_PORT)``

            **Expected Result**

               Operation succeeds, valid shared handle is returned


         #. Thread1 and Thread2 (Repeat until test is stopped)

            +-----------------------------------------------------------+-------------------------+
            | Description                                               | Expected Result         |
            +===========================================================+=========================+
            | Add 1000 key-value pairs (One by one)                     | Operation is successful |
            |                                                           |                         |
            | Follow the schema Key=KeyX, Value=X, X=1..1000            |                         |
            |                                                           |                         |
            | Example: SetValue("Key723", 723)                          |                         |
            +-----------------------------------------------------------+-------------------------+
            | Remove all key value pairs by calling ``RemoveAllKeys()`` | Operation is successful |
            +-----------------------------------------------------------+-------------------------+
            | Persistently store changes by calling ``SyncToStorage()`` | Operation is successful |
            +-----------------------------------------------------------+-------------------------+


         #. Thread3 and Thread4 (Repeat until test is stopped)

            **Description**

               Persistently store changes by calling ``SyncToStorage()``

            **Expected Result**

               Operation successful


         #. Thread5 and Thread6 (Repeat until test is stopped)

            **Description**

               Discard pending changes by calling ``DiscardPendingChanges()``

            **Expected Result**

               Operation successful


         #. Thread7 and Thread8 (Repeat until test is stopped)

            +-------------------------------------------------+----------------------------------------------------------------------+
            | Description                                     | Expected Result                                                      |
            +=================================================+======================================================================+
            | Generate random number X in range of 1..100     | Random number is available                                           |
            +-------------------------------------------------+----------------------------------------------------------------------+
            | Get the value of KeyX by calling ``GetValue()`` | value == x if the key exists, otherwise ``kKeyNotFound`` is returned |
            +-------------------------------------------------+----------------------------------------------------------------------+


   **Test Execution**

      #. **Description**

            <What shall be done in this step>

         **Expected Result**

            <What is the expected outcome>


      #. **Description**

            <What shall be done in this step>

         **Expected Result**

            <What is the expected outcome>
