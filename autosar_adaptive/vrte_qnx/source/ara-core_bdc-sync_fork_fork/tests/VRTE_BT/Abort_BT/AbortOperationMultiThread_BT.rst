Abort - Multithreaded Binary-Test
=================================

Test Specification
------------------

.. test_spec:: Abort_BT
    :id: TS_BT_ABORTOPERATIONMULTITHREAD
    :status: accepted
    :satisfied_by: BT_TC_ABORTOPERATIONMULTITHREAD
    :tests: SWS_CORE_12407, SB_CORE-TYPES-LIB, PUB_CORE_ABORT_INTERFACE
    :tags: test_req_based, test_interface, test_boundary

    **Test Scope:**

        - Thread-safety of explicit operation abortion.
        - When a call to :cpp:func:`ara::core::Abort` is in progress, other calls to this function shall block the calling threads.

    **Test Design:**

        - :cpp:func:`ara::core::Abort` is called by 2 threads. A global counter is used to check if SIGABRT is raised.
        - When one of the threads is running, the counter is incremented.
        - The other thread is blocked and never raises SIGABRT in a defined timeout.
        - This ensures that only one thread can call the ``ara::core::Abort()`` API at any instant.
        - To keep the program away from terminating abnormally, a signal handler is defined with certain sleep time.
        - Hence, lock on the first thread is never released - keeping the second thread in waiting state.

    **Expected Result:**

        - All test-cases must pass successfully, without any errors reported.

    Test-Cases
    ^^^^^^^^^^

    **Test Case:** *CustomAbortHandler_AbortOperationMultiThread*

    **Verifies:**
        - [:need:`SWS_CORE_12407`] Thread-safety of Explicit Operation Abortion

    While a call to ``ara::core::Abort()`` is in progress, other calls to this function block the respective calling threads. ensuring multi-thread safety.

    ========= ===================================================================== ============================================================
    Test Step Description                                                           Expected Result
    ========= ===================================================================== ============================================================
        1     GoogleTest framework is used to implement tests.                      All test-cases must pass successfully, without any errors
              Run command "./AbortOperationMultiThread_BT"                          reported
    ========= ===================================================================== ============================================================


Test Results
------------

.. test-file:: AbortOperationMultiThread_BT test-results
   :id: BT_TC_ABORTOPERATIONMULTITHREAD
   :file: _test_reports/bt_reports/AbortOperationMultiThread_BT_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT

Test Execution Log
------------------

.. include:: ../../../_test_reports/bt_reports/AbortOperationMultiThread_BT_report.xml
   :literal:
