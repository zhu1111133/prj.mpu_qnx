LibQueueSize SDG Binary-Test
============================

Test Specification
------------------

.. test_spec:: VRTE_BT.LibQueueSize_BT.test_lib_queue_size
    :id: TS_BT_LIBQUEUESIZE_LARGE
    :status: accepted
    :tests: SWS_LOG_00001, SWS_LOG_00095, SWS_AUTOSAR_LOGANDTRACE_EXT_10004, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_LOGSTREAM, SB_LOG-FRAMEWORK-CORE, CFG_LOG_PROCESS
    :satisfied_by: BT_TESTFILE_LIBQUEUESIZE_LARGE
    :tags: test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - Test configuration flatbuffers binary files such as :need:`CFG_LOG_DAEMON`, :need:`CFG_LOG_PROCESS`, and :need:`CFG_LOG_MACHINE` are also copied.
    - The test is then executed remotely using the pytatoo test framework, post
      which the resulting test report and log files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - Invoke ``CreateLogger()`` before ``ara::core::Initialize()`` and send an initial set of log messages.
    - Verify that some of the logs are not received due to the default ringbuffer size being smaller than the number of
      log messages sent.
    - Configure a large value (> default size) as the ringbuffer size using the modelled ``libQueueSize`` ecucfg SDG parameter.
    - Invoke ``ara::core::Initialize()`` to trigger the configuration read, including ``libQueueSize``.
    - This allows the ringbuffer to be resized to the configured large value.
    - Verify that sending the same set of initial log messages again results in all messages being successfully received,
      since the ringbuffer was now resized to a large value greater than the original default value.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs together with the configuration parameter under test.

    Test Steps
    """"""""""

    All test-cases must pass successfully, without any errors reported.

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply calling the LOG public APIs to validate a configuration parameter. As such, we do not use fault injection test strategy.


Test Specification
------------------

.. test_spec:: VRTE_BT.LibQueueSize_BT.test_lib_queue_size
    :id: TS_BT_LIBQUEUESIZE_SMALL
    :status: accepted
    :tests: SWS_LOG_00001, SWS_LOG_00095, SWS_AUTOSAR_LOGANDTRACE_EXT_10004, SB_LOG-FRAMEWORK-CORE
    :satisfied_by: BT_TESTFILE_LIBQUEUESIZE_SMALL
    :tags: test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""
    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - The test is then executed remotely using the pytatoo test framework, post
      which the resulting test report and log files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - Invoke ``CreateLogger()`` before ``ara::core::Initialize()`` and send an initial set of log messages.
    - Verify that some of the logs are not received due to the default ringbuffer size being smaller than the number of
      log messages sent.
    - Configure a small value (< default size) as the ringbuffer size using the modelled ``libQueueSize`` ecucfg SDG parameter.
    - Invoke ``ara::core::Initialize()`` to trigger the configuration read, including ``libQueueSize``.
    - This allows the ringbuffer to be resized to the configured small value.
    - Verify that sending the same set of initial log messages once again results in some messages being lost, since the
      ringbuffer was now resized to a value lesser than the original default value.

    Test Preparation
    """"""""""""""""
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the logging interface provided by ara::log::CreateLogger() and other interfaces provided by ara::core::Initialize(), ara::core::Deinitialize() and ara::log::Sync().

    Test Steps
    """"""""""

      All test-cases must pass successfully, without any errors reported.

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""
    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply calling CreateLogger() and other interfaces (ara::core::Initialize(), ara::core::Deinitialize() and ara::log::Sync(). As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: LibQueueSize_Large_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_LIBQUEUESIZE_LARGE
   :tags: BT
   :auto_suites:
   :auto_cases:

.. test-file:: LibQueueSize_Small_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_LIBQUEUESIZE_SMALL
   :tags: BT
   :auto_suites:
   :auto_cases:
