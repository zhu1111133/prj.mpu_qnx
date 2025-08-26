##########################################
Abort without Custom Handler - Binary Test
##########################################

.. test_spec:: Abort_BT
    :id: TS_BINARY_ABORTOPERATIONWITHOUTHANDLER
    :status: accepted
    :tags: BT
    :tests: SWS_CORE_12405, SB_CORE-TYPES-LIB

    **Test Scope**

     | Final action without AbortHandler invocation.
     | A call to ara::core::Abort shall call std::abort() after log message being output to process's standard error stream.

    **Test Design**

     | Set a custom handler using ara::core::SetAbortHandler and define a signal_handler.
     | Before calling ara::core::Abort, the current execution context is saved in a buffer.
     | A custom handler is not defined so implementation of  ara::core::Abort will call std::abort()
     | which raises SIGABRT signal and uses the buffer to jump to earlier saved execution context.
     | This approach will keep the program away from terminating abnormally.

    **Expected Result**

     | All test-cases must pass successfully, without any errors reported.


    Test cases
    ==========

    **Test case: CustomAbortHandler_AbortOperationWithoutHandler**

    Verifies:
        - [:need:`SWS_CORE_12405`] Final Aaction without AbortHandler invocation.

    If there is no custom ara::core::AbortHandler that has been installed with ara::core::SetAbortHandler,
    then the implementation of ara::core::Abort shall call std::abort().

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     GTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "./AbortOperationWithoutHandler_BT"                       reported
    ========= ===================================================================== ============================================================
