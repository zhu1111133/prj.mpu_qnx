####################################
Abort() raises SIGABRT - Binary Test
####################################

.. test_spec:: Abort_BT
    :id: TS_BINARY_ABORTSIGNALISRAISED
    :status: accepted
    :tags: BT
    :tests: SWS_CORE_00052, SB_CORE-TYPES-LIB, PUB_CORE_ABNORMAL_PROCESS_TERMINATION_INTERFACE

    **Test Scope**

     | Abort provides functionally to terminate a process abnormally.
     | When ara::core::Abort() is invoked it in turn calls ara::core::SetAbortHandler which
     | is used to install a custom handler. A SIGABRT signal is raised.

    **Test Design**

     | Set a custom handler using ara::core::SetAbortHandler and define a signal_handler.
     | Before calling ara::core::Abort, the current execution context is saved in a buffer.
     | When ara::core::Abort() is invoked, the custom handler is executed first. Then std::abort()
     | invocation raises SIGABRT signal and uses the buffer to jump to earlier saved execution context.
     | This approach will keep the program away from terminating abnormally.

    **Expected Result**

     | All test-cases must pass successfully, without any errors reported.


    Test cases
    =============

    **Test case: CustomAbortHandler_AbortSignalIsRaised**

    Verifies:
        - [:need:`SWS_CORE_00052`] ara::core::Abort

    SIGABRT signal is rasied on calling ara::core::Abort


    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     GTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "./AbortOperationSignalIsRaised_BT"                       reported
    ========= ===================================================================== ============================================================
