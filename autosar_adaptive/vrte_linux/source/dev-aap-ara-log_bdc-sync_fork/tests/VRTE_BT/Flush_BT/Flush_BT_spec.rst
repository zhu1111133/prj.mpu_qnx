Flush Test
==========

.. test_spec:: VRTE_BT.Flush_BT.test_flush
    :id: TS_BINARY_FLUSH
    :status: accepted
    :tests: SWS_LOG_00039, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF

    **Test Scope**

    | Log buffer is sent to the logging framework and a new stream is initialized.

    **Test Design**

    | Flush() is called after few log messages are streamed with LogStream object.
    | All these log messages are sent to internal buffer with Flush() call.
    | Another log message after Flush() is streamed as new message. The application
    | uses Pytest framework to verify that expected logs appear on the console.

    **Expected Result**

    | The application should execute successfully, without any errors reported.
    | The regular expression comparison against the set of regex patterns mentioned
    | in the test_flush.py file must succeed, after being captured on the console.


    Test cases
    ==========

    **Test case: Flush_SendBufferSuccessfullyAndInitializeNewStream**

    Verifies:
        - sends the buffer successfully to logging framework

    A call to Flush() sends out the current log buffer to logging framework immediately
    and initiates a new message stream

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/Flush_BT/"                        reported
    ========= ===================================================================== ============================================================
