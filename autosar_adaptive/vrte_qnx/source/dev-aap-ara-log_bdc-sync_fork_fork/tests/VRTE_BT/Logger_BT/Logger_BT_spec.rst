Logger Public APIs Binary-Test
==============================

Test Specification
------------------

.. test_spec:: LoggerTest
    :id: TS_BT_LOGGER
    :status: accepted
    :tests: SWS_LOG_00005, SWS_LOG_00007, SWS_LOG_00018, SWS_LOG_00019, SWS_LOG_00070, SWS_LOG_00098, SWS_AUTOSAR_LOGANDTRACE_EXT_10012,
            SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_LOGGER, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF
    :satisfied_by: BT_TESTFILE_LOGGER
    :tags: test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - Test configuration flatbuffers binary files such as :need:`CFG_LOG_DAEMON`, :need:`CFG_LOG_PROCESS`, and :need:`CFG_LOG_MACHINE`
      are also copied.
    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log
      files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - The GoogleTest Framework is used, to validate the behavior of the :cpp:func:`ara::log::CreateLogger` and
      :cpp:func:`ara::log::Logger::GetId` APIs.
    - A test Logger object is created via the ``CreateLogger()`` API with a specific context ID, which is then retrieved
      via the ``GetId()`` API and compared for equality.
    - Built-in operators for natively supported types are tested.
    - Finally, the loglevel configured for the created test Logger object is verified via the ``IsEnabled(ara::log::Loglevel)`` API

      - If the loglevel passed via the API is <= the configured loglevel, it returns ``TRUE``
      - Else, it returns ``FALSE``

    - The test is also instrumented using the Heap-Tracer library to verify that no heap allocations occur when any of
      the Logger APIs-under-test are invoked, which contributes to the product-level Freedom-From-Interference requirement
      for shared objects according to the Safety Concept.

    Test Preparation
    """"""""""""""""

    1. The binary test requires the ara-log and GoogleTest libraries as dependencies.
    2. The Test-Preparation steps are similar to the outlined description under Test-Environment above.
    3. Requirement based testing is adopted as there are dedicated requirements to be tested against for the behavior of each API.
    4. Interface test strategy is also used to verify the correctness and usability of the ``Logger`` class public APIs.

    Test Steps
    """"""""""

    - Post compilation, the test binary is executed remotely on the test image via the pytatoo/pytest framework.
    - All test-steps described below must pass successfully, without any errors reported.
    - In case any of the test-expectations/assertions don't hold, the GoogleTest runtime framework will automatically
      indicate a failure in the test-execution - this is also reflected in the test-execution log and test-results file.

    ========= ============================================================================ ==============================================================
    Test Step Description                                                                  Expected Result
    ========= ============================================================================ ==============================================================
        1     Verify that :cpp:enum:`ara::log::LogLevel`, :cpp:enum:`ara::log::LogMode`    The type-trait check must return TRUE, validating they are
              and :cpp:enum:`ara::log::ClientState` are enumeration types. Validate the    both enum types. An equality comparison between each enum
              full range of values supported by each enum class.                           value and its corresponding integer value must be TRUE.
        2     Create 3 test ``Logger`` objects using the CreateLogger() API by passing     The Context-ID parameter returned by the ``GetId()`` API
              different permutations of the Context-ID and Context-Description arguments.  must be the same as the test-supplied arguments to the
              Invoke the ``GetId()`` API on all 3 test Logger instances.                   CreateLogger() function.
        3     Create 2 more test ``Logger`` objects by passing different Loglevel values.  If the Loglevel passed to the  ``IsEnabled()`` API is greater
              Call the ``IsEnabled()`` API to check whether the Logger is able to log a    than the value used to create the Logger - FALSE must be the
              message with a particular loglevel enabled.                                  return value, else TRUE.
        4     For each value defined by :cpp:enum:`ara::log::LogMode`, verify that it      The result of the logical AND/OR of each enum value and the 
              can be logically compounded using the logical AND/OR operators.              sum of the values corresponding to the enum is TRUE.
    ========= ============================================================================ ==============================================================

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid input values are tested.
    2. There are no permissible out-of-range values for the input parameters of the APIs under test, so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we simply invoke the Logger class public APIs, hence we do not use fault-injection test strategy.


Test Results
------------

.. test-file:: Logger_BT test-results
   :file: _test_reports/_bt_reports/Logger_BT_report.xml
   :id: BT_TESTFILE_LOGGER
   :tags: BT
   :auto_suites:
   :auto_cases:


Test Execution Log
------------------

.. literalinclude:: ../../../_test_reports/_bt_reports/Logger_BT_report.xml
  :language: none
