Abort Binary Test
=================

Test Specification
------------------

.. test_spec:: Abort_BT
    :id: TS_BT_ABORTOPERATION
    :status: accepted
    :satisfied_by: BT_TC_ABORTOPERATION
    :tests: SWS_CORE_00051, SWS_CORE_12402, SWS_CORE_12403, SWS_CORE_12404, SWS_CORE_12406, SB_CORE-TYPES-LIB, PUB_CORE_ABORT_INTERFACE
    :tags: test_req_based, test_interface

    **Test Scope:**

        - Validate a returning AbortHandler invocation.
        - A call to :cpp:func:`ara::core::Abort` shall trigger the registered handler function
        - Before invocation of ``std::abort()``, the user provided log message is output to the process's standard error stream.

    **Test Design:**

        - Set a custom handler using :cpp:func:`ara::core::SetAbortHandler` and define a ``signal_handler()``.
        - The current execution context is saved in a buffer, as a reference point for the program to return to.
        - When ``ara::core::Abort()`` is invoked, the custom handler is first executed.
        - ``std::abort()`` invocation raises SIGABRT signal and uses the buffer to jump to earlier saved execution context.
        - This approach will keep the program away from terminating abnormally.
        - The log message from the error stream is redirected to a stringstream for verification.

    **Expected Result:**

        - All test-cases defined below must pass successfully, without any errors reported.

    Test-Cases
    ^^^^^^^^^^

    **Test Case:** *CustomAbortHandler_AbortOperation*

    **Verifies:**
        - [:need:`SWS_CORE_00051`] Invocation of a custom abort handler function
        - [:need:`SWS_CORE_12403`] Logging of Explicit Operation Abortion
        - [:need:`SWS_CORE_12404`] AbortHandler invocation
        - [:need:`SWS_CORE_12406`] Final action with a returning AbortHandler

    ``ara::core::Abort()`` accepts a string as argument which results in a log message being output to the standard error stream.
    Then the custom signal handler set by ``SetAbortHandler()`` is invoked and since it returns - ``std::abort()`` is called.

    **Test Case:** *CustomAbortHandler_AbortReturnsVoid*

    **Verifies:**
        - [:need:`SWS_CORE_12402`] ``noreturn`` property of Abort

    When ``ara::core::Abort()`` has been called, control does not return to the caller and the program is terminated.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     GoogleTest framework is used to implement tests.                      All test-cases must pass successfully, without any errors
              Run command "./AbortOperation_BT"                                     reported
    ========= ===================================================================== ============================================================


Test Results
------------

.. test-file:: AbortOperation_BT test-results
   :id: BT_TC_ABORTOPERATION
   :file: _test_reports/bt_reports/AbortOperation_BT_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT

Test Execution Log
------------------

.. include:: ../../../_test_reports/bt_reports/AbortOperation_BT_report.xml
   :literal:
