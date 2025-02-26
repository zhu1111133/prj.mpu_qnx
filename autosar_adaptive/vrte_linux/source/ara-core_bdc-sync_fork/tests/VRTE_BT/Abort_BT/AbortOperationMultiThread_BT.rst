#################################
Abort - Multithreaded Binary Test
#################################

.. test_spec:: Abort_BT
    :id: TS_BINARY_ABORTOPERATIONMULTITHREAD
    :status: accepted
    :tags: BT
    :tests: SWS_CORE_12407, SB_CORE-TYPES-LIB

    **Test Scope**

     | Thread-safety of explicit operation abortion.
     | When a call to ara::core::Abort is in progress, other calls to this function shall block the calling threads.

    **Test Design**

     | ara::core::Abort is called by two threads. A global counter is used to check if SIGABRT is raised.
     | When one of the thread is running the counter is incremented. While the other thread is blocked
     | and never raises SIGABRT in a defined timeout. This ensures that only one thread can
     | call Abort at an instant time. To keep the program away from terminating abnormally a signal
     | handler is defined with certain sleep time. Hence, lock on the first thread is never released
     | keeping the second thread in waiting state.

    **Expected Result**

     | All test-cases must pass successfully, without any errors reported.


    Test cases
    ==========

    **Test case: CustomAbortHandler_AbortOperationMultiThread**

    Verifies:
        - [:need:`SWS_CORE_12407`] Thread-safety of Explicit Operation Abortion

    While a call to ara::core::Abort is in progress, other calls to this function blocks the calling threads.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     GTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "./AbortOperationMultiThread_BT"                          reported
    ========= ===================================================================== ============================================================
