Sync() API Binary-Tests
=======================

Test Specifications
-------------------

.. test_spec:: VRTE_BT.Sync_BT.test_sync
    :id: TS_BT_SYNC_CONSOLE
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10001, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_SYNC, SB_LOG-FRAMEWORK-CORE,
            SB_LOG-FRAMEWORK-IF, DD_LOG_CONSOLE_SYNC, CFG_LOG_PROCESS
    :satisfied_by: BT_TESTFILE_SYNC_API
    :tags: test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together
      with :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - Test configuration flatbuffers binary file :need:`CFG_LOG_PROCESS` is copied for the test app.
    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log
      files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - This test is meant to verify that the :cpp:func:`ara::log::Sync` function call blocks as expected
      in an application that uses console logging. The test will ensure that the ``Sync()`` function
      blocks until all log messages have been written to the console output.
    - The test sets up a logger with console logging and generates `5000` log messages.
    - It then starts a thread that calls the ``Sync()`` function after a delay, and waits for the ``Sync()``
      function to finish executing. The test then verifies that the ``Sync()`` function was blocked for at
      least a certain minimum time.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG API i.e ``Sync()``

    Test Steps
    """"""""""

    - The test should pass if the following conditions are met:

        - The ``Sync()`` function blocks until all log messages have been written to the console output.
        - The ``Sync()`` function was blocked for at least the specified minimum time.
        - The test does not timeout while waiting for the ``Sync()`` function to finish executing.
        - A random log messages selected by pytest should appear on console.

    Test Cases
    """"""""""

    **Test Case: Sync_Blocks_ConsoleMode**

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

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. The ``Sync()`` API takes no input values, hence we do not use equivalence class & boundary value based test strategy.
    2. The test does not introduce any faults as we are simply calling the LOG public API ``Sync()``. As such, we do not use fault injection test strategy.



.. test_spec:: VRTE_BT.Sync_BT.test_sync
    :id: TS_BT_SYNC_NETWORK
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10002, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_SYNC, SB_LOG-FRAMEWORK-CORE,
            SB_LOG-FRAMEWORK-IF, DD_LOG_CONSOLE_SYNC, CFG_LOG_PROCESS
    :satisfied_by: BT_TESTFILE_SYNC_API
    :tags: test_req_based, test_interface, test_boundary, no_test_equi_class, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together
      with :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - Test configuration flatbuffers binary file :need:`CFG_LOG_PROCESS` is copied for the test app.
    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log
      files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - This test is designed to verify that the :cpp:func:`ara::log::Sync` call in network mode is non-blocking and
      and doesn't wait until all log messages have been streamed to network.
    - The test sets up a logger with remote logging and generates `10000` log messages.
    - It then starts a thread that calls the ``Sync()`` function after a delay, and waits for the ``Sync()``
      function to finish executing. The test then verifies that the ``Sync()`` function will not block for at
      least a certain minimum time.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the ``Sync()`` API together with the test flat-configuration file.
    3. Boundary value based test strategy is adopted as ``Sync()`` is only expected to take effect for console logging.
       **We purposely only configure network logging to prove it has no effect here.**

    Test Steps
    """"""""""

    - The test should pass if the following conditions are met:

        - The ``Sync()`` function simply returns upon invocation and has no effect.
        - A random log message selected by pytest should not be streamed to network and received on the client side.

    Test Cases
    """"""""""

    **Test Case: Sync_NonBlocking_NetworkMode**

    Verifies:
        - [:need:`SWS_AUTOSAR_LOGANDTRACE_EXT_10002`] Synchronization of log messages with network logging

    The application shall ensure that ``ara::log::Sync()`` call will not block for network only configured applications

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/Sync_BT/                          reported.
              test_sync.py::test_sync_network"
    ========= ===================================================================== ============================================================

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test does not introduce any faults as we are simply calling the ``Sync()`` API. As such, we do not use fault injection test strategy.



.. test_spec:: VRTE_BT.Sync_BT.test_sync
    :id: TS_BT_SYNC_ORDER
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10001, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_SYNC, SB_LOG-FRAMEWORK-CORE,
            SB_LOG-FRAMEWORK-IF, DD_LOG_CONSOLE_SYNC
    :satisfied_by: BT_TESTFILE_SYNC_API
    :tags: test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together
      with :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - Test configuration flatbuffers binary file :need:`CFG_LOG_PROCESS` is copied for the test app.
    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log
      files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - This test is designed to verify that the ``ara::log::Sync()`` call waits until all the
      log messages in internal ringbuffer are streamed to console.
    - The test application is designed to perform following operations:

        - Initially `50` messages are streamed to console.
        - Calls `ara::log::Sync()` and streams a delimiter string.
        - Another `50` messages are streamed.

    - pytatoo framework is used to verify that `50` log messages are streamed before and after the ``ara::log::Sync()`` call.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the ``Sync()`` API.

    Test Steps
    """"""""""

    - The test should pass if the following conditions are met:

        - The number of log messages streamed before and after delimiter should be `50`.
        - Any selected random message before and after the delimiter should appear on the console.

    Test Cases
    """"""""""

    **Test Case: Sync_BlocksUntilAllMessagesAreStreamed_ConsoleMode**

    Verifies:
        - [:need:`SWS_AUTOSAR_LOGANDTRACE_EXT_10001`] Synchronization of log messages with console logging

    The application shall ensure that ``ara::log::Sync()`` should block until all messages streamed before the API call appear on console.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/Sync_BT/                          reported.
              test_sync.py::test_sync_order"
    ========= ===================================================================== ============================================================

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The ``Sync()`` API takes no input values, hence we do not use equivalence class & boundary value based test strategy.
    3. The test does not introduce any faults as we are simply calling the ``Sync()`` API. As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: Sync_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_SYNC_API
   :tags: BT
   :auto_suites:
   :auto_cases:
