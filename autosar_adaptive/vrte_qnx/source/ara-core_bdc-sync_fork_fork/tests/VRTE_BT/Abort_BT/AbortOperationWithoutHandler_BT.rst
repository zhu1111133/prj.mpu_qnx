Abort without Custom Handler Binary-Test
========================================

Test Specification
------------------

.. test_spec:: Abort_BT
    :id: TS_BT_ABORTOPERATIONWITHOUTHANDLER
    :status: accepted
    :satisfied_by: BT_TC_ABORTOPERATIONWITHOUTHANDLER
    :tests: SWS_CORE_12405, SB_CORE-TYPES-LIB, PUB_CORE_ABORT_INTERFACE
    :tags: test_req_based, test_interface, test_fault_inj

    **Test Scope:**

        - Verify final action of the Abort API without AbortHandler invocation.
        - A call to :cpp:func:`ara::core::Abort` shall call ``std::abort()`` after log message being output to process's standard error stream.

    **Test Design:**

        - Set a custom handler using :cpp:func:`ara::core::SetAbortHandler` API and define a signal_handler.
        - Before calling :cpp:func:`ara::core::Abort`, the current execution context is saved in a buffer.
        - A custom handler is not defined so implementation of ``ara::core::Abort()`` will call ``std::abort()``.
        - This raises a ``SIGABRT`` signal and uses the buffer to jump back to an earlier saved execution context.
        - This approach will prevent the test program from actually terminating abnormally, helping run it to completion.

    **Expected Result:**

        - All test-cases must pass successfully, without any errors reported.

    Test-Cases
    ^^^^^^^^^^

    **Test Case:** *CustomAbortHandler_AbortOperationWithoutHandler*

    **Verifies:**
        - [:need:`SWS_CORE_12405`] Final Action without AbortHandler invocation

    If there is no custom ``ara::core::AbortHandler`` that has been installed by calling ``ara::core::SetAbortHandler()``,
    then the implementation of ``ara::core::Abort()`` shall call ``std::abort()``

    ========= ===================================================================== ============================================================
    Test Step Description                                                           Expected Result
    ========= ===================================================================== ============================================================
        1     GoogleTest framework is used to implement tests.                      All test-cases must pass successfully, without any errors
              Run command "./AbortOperationWithoutHandler_BT"                       reported
    ========= ===================================================================== ============================================================


Test Results
------------

.. test-file:: AbortOperationWithoutHandler_BT test-results
   :id: BT_TC_ABORTOPERATIONWITHOUTHANDLER
   :file: _test_reports/bt_reports/AbortOperationWithoutHandler_BT_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT

Test Execution Log
------------------

.. include:: ../../../_test_reports/bt_reports/AbortOperationWithoutHandler_BT_report.xml
   :literal:
