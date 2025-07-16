Concurrency Tests
==================

.. test_spec:: VRTE_BT.Concurrency_BT.test_concurrency
     :id: TS_BINARY_CONCURRENCY
     :status: accepted
     :tests: SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF

     **Test Design**

     A thread per context is spawned to verify that the ring buffer does not cause any deadlocks.
     Different messages are logged from multiple contexts and output is verified.

     **Test Scope**

     Test will access the logging API concurrently. Multi-threaded message logging support is tested.

     **Expected Result**

     Test must pass successfully, without any errors reported. Process should return exit code 0 within 2s.
