Sync Tests
==========

.. test_spec:: VRTE_BT.Sync_BT.test_sync
    :id: TS_BINARY_SYNC_CONSOLE
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10001, PUB_LOG_SYNC_INTERFACE, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF

    **Test Scope**

    | This test is meant to verify that the `ara::log::Sync()` function call blocks as expected
    | in an application that uses console logging. The test will ensure that the `Sync()` function
    | blocks until all log messages have been written to the console output.

    **Test Design**

    | The test sets up a logger with console logging and generates `5000` log messages.
    | It then starts a thread that calls the `Sync()` function after a delay, and waits for the `Sync()`
    | function to finish executing. The test then verifies that the `Sync()` function was blocked for at
    | least a certain minimum time.

    **Expected Result**

    | The test should pass if the following conditions are met:
    |
    | 1. The `Sync()` function blocks until all log messages have been written to the console output.
    | 2. The `Sync()` function was blocked for at least the specified minimum time.
    | 3. The test does not timeout while waiting for the `Sync()` function to finish executing.
    | 4. A random log messages selected by pytest should appear on console.


    Test cases
    ==========

    **Test case: Sync_Blocks_ConsoleMode**

    Verifies:
        - [:need:`SWS_AUTOSAR_LOGANDTRACE_EXT_10001`] Synchronization of log messages with console logging

    The application shall ensure that log messages are synchronized with console logging by blocking until all log messages are written to the console output.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/Sync_BT/                          reported.
              test_sync.py::test_sync_console"
    ========= ===================================================================== ============================================================

.. test_spec:: VRTE_BT.Sync_BT.test_sync
    :id: TS_BINARY_SYNC_NETWORK
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10002, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF

    **Test Scope**

    | This test is designed to verify that the `ara::log::Sync()` call in network mode is non-blocking and
    | and doesn't wait until all log messages have been streamed to network.

    **Test Design**

    | The test sets up a logger with remote logging and generates `10000` log messages.
    | It then starts a thread that calls the `Sync()` function after a delay, and waits for the `Sync()`
    | function to finish executing. The test then verifies that the `Sync()` function will not block for at
    | least a certain minimum time.

    **Expected Result**

    | The test should pass if the following conditions are met:
    |
    | 1. The `Sync()` function does not block until all log messages have been streamed to network.
    | 2. The `Sync()` function will be executed in less than specified minimum time.
    | 3. A random log messages selected by pytest should streamed to network.


    Test cases
    ==========

    **Test case: Sync_NonBlocking_NetworkMode**

    Verifies:
        - [:need:`SWS_AUTOSAR_LOGANDTRACE_EXT_10002`] Synchronization of log messages with network logging

    The application shall ensure that `ara::log::Sync()` call will not block for network only configured applications

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/Sync_BT/                          reported.
              test_sync.py::test_sync_network"
    ========= ===================================================================== ============================================================

.. test_spec:: VRTE_BT.Sync_BT.test_sync
    :id: TS_BINARY_SYNC_ORDER
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10001, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF

    **Test Scope**

    | This test is designed to verify that the `ara::log::Sync()` call waits until all the
    | log messages in internal buffer are streamed to console.

    **Test Design**

    | The test application is designed to perform following operations:
    |
    | 1. Initially `50` messages are streamed to console.
    | 2. Calls `ara::log::Sync()` and streams a delimiter string.
    | 3. Another `50` messages are streamed.
    |
    | Pytest framework is used to verify that `50` log messages are streamed before and after the `ara::log::Sync()` call.

    **Expected Result**

    | The test should pass if the following conditions are met:

    | 1. The number of log messages streamed before and after delimiter should be `50`.
    | 2. Any selected random message before and after the delimiter should appear on the console.

    Test cases
    ==========

    **Test case: Sync_BlocksUntilAllMessagesAreStreamed_ConsoleMode**

    Verifies:
        - [:need:`SWS_AUTOSAR_LOGANDTRACE_EXT_10001`] Synchronization of log messages with console logging

    The application shall ensure that `ara::log::Sync()` call should block untill all messages streamed before `Sync()` appear on console.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/Sync_BT/                          reported.
              test_sync.py::test_sync_order"
    ========= ===================================================================== ============================================================
