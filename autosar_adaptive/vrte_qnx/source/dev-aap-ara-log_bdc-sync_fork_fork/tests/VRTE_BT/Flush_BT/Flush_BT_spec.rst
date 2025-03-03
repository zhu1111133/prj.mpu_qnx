Flush() API Binary-Test
=======================

Test Specification
------------------

.. test_spec:: VRTE_BT.Flush_BT.test_flush
    :id: TS_BT_FLUSH
    :status: accepted
    :tests: SWS_LOG_00039, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_LOGSTREAM, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF
    :satisfied_by: BT_TESTFILE_FLUSH
    :tags: test_interface, test_req_based, no_test_equi_class, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - The test is then executed remotely using the pytatoo test framework, post
      which the resulting test report and log files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - :cpp:func:`ara::log::LogStream::Flush` is called after few log messages are streamed using a LogStream object.
    - All these test messages are dispatched to the logging framework.
    - A new stream buffer is now available, and a new test log message is now created.
    - ``Flush()`` is called once again to verify that this test log is streamed out as a new message.
    - The test application uses the pytatoo testing framework to verify that expected logs appear on the console.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the ``Flush()`` API.

    Test Steps
    """"""""""

    - The application should execute successfully, without any errors reported.
    - The regular expression comparison against the set of regex patterns mentioned in the ``test_flush.py`` file must
      succeed, after being captured on the console.

    Test Cases
    ==========

    **Test Case: Flush_SendBufferSuccessfullyAndInitializeNewStream**

    *Verifies:*
    
    - A call to ``Flush()`` sends out the current log buffer to logging framework immediately and initiates a new message stream.
    - The new message stream is then used to log a new message, which is then dispatched to the logging framework.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/Flush_BT/"                        reported
    ========= ===================================================================== ============================================================

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. There are no specific boundary conditions since the API does not take an input parameter, so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply calling the Logging public APIs. As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: Flush_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_FLUSH
   :tags: BT
   :auto_suites:
   :auto_cases:
