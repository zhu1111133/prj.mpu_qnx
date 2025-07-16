#################
Abort Binary Test
#################

.. test_spec:: Abort_BT
    :id: TS_BINARY_ABORTOPERATION
    :status: accepted
    :tags: BT
    :tests: SWS_CORE_12402, SWS_CORE_12403, SWS_CORE_12404, SWS_CORE_12406, SB_CORE-TYPES-LIB

    **Test Scope**

     | Final action with a returning AbortHandler invocation.
     | A call to ara::core::Abort shall invoke AbortHandler and std::abort() after log message being
     | output to process's standard error stream.

    **Test Design**

     | Set a custom handler using ara::core::SetAbortHandler and define a signal_handler.
     | Before calling ara::core::Abort, the current execution context is saved in a buffer.
     | When ara::core::Abort() is invoked, the custom handler is executed first. Then std::abort()
     | invocation raises SIGABRT signal and uses the buffer to jump to earlier saved execution context.
     | This approach will keep the program away from terminating abnormally. The log message from the
     | error stream is redirected to a stringstream for verification.

    **Expected Result**

     | All test-cases must pass successfully, without any errors reported.

    Test cases
    ==========

    **Test case: CustomAbortHandler_AbortOperation**

    Verifies:
        - [:need:`SWS_CORE_12403`] Logging of Explicit Operation Abortion
        - [:need:`SWS_CORE_12404`] AbortHandler invocation
        - [:need:`SWS_CORE_12406`] Final action with a returning AbortHandler

    ara::core::Abort accepts a string as argument which results in a log message being output to error stream.
    Then custom signal handler if set by SetAbortHandler is invoked and std::abort() is called.


    **Test case: CustomAbortHandler_AbortReturnsVoid**

    Verifies:
        - [:need:`SWS_CORE_12402`] “Noreturn” property for Abort

    ara::core::Abort has a void return type.


    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     GTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "./AbortOperation_BT"                                     reported
    ========= ===================================================================== ============================================================
