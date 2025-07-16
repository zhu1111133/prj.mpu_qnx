CreateLogger() API Binary-Test
==============================

- Tests the :cpp:func:`ara::log::CreateLogger` API offered by :need:`SB_LOG-FRAMEWORK-IF`.

Setup
-----

.. uml::

   () fifo_control
   () fifo_data
   package "process" {
    [BT] - [librb-aralog-if.so] : uses
    [librb-aralog-if.so] - [librb-aralog-core.so] : uses
    fifo_control --> [librb-aralog-core.so]
    [librb-aralog-core.so] <<under test>>
    [librb-aralog-core.so] --> fifo_data
   }


Test Specification
------------------

.. test_spec:: VRTE_BT.CreateLogger_BT.test_create_logger
    :id: TS_BT_CREATELOGGER
    :status: accepted
    :tests: SWS_LOG_00005, SWS_LOG_00006, SWS_LOG_00021, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SB_LOG-FRAMEWORK-CORE,
            SB_LOG-FRAMEWORK-IF, PUB_ARA_LOG_LOGGING, DD_LOG_DLT_CONTEXT
    :satisfied_by: BT_TESTFILE_CREATELOGGER
    :tags: test_req_based, test_interface, test_boundary, no_test_equi_class, no_test_fault_inj

    Test Environment
    """"""""""""""""

    A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
    onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
    :need:`SB_LOG-FRAMEWORK-IF`) are copied. The test is then executed remotely using the pytatoo test framework, post
    which the resulting test report and log files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - This test validates the usage of the :cpp:func:`ara::log::CreateLogger` API in different stages of the process lifecycle.
    - Execute the ``CreateLogger()`` call before, after and inside the test ``main()`` function.
    - Inside main, it will also be called before and after ``ara::core::Initialize()`` and ``ara::core::Deinitialize()``.
    - Verify the behavior of the API with & without the creation of the Log Message FIFO file.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface testing is adopted to verify the correctness and usability of the logging API :cpp:func:`ara::log::CreateLogger`

    Test Steps
    """"""""""

    - The ``CreateLogger()`` API and its overloads are called with different input values, and the created Logger objects
      are validated against the supplied inputs.
    - The function should not block indefinitely with or without an existing backend FIFO connection.

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here as all inputs produce the desired output, so there is no need for equivalence class test strategy.
    2. Fault injection when using the CreateLogger API via configuration is covered by separate/dedicated BTs, and is hence excluded from the scope of testing here.


Test Results
------------

.. test-file:: CreateLogger_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_CREATELOGGER
   :tags: BT
   :auto_suites:
   :auto_cases:
