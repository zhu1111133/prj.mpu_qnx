Abort raises SIGABRT - Binary-Test
==================================

Test Specification
------------------

.. test_spec:: Abort_BT
   :id: TS_BT_ABORTSIGNALISRAISED
   :status: accepted
   :satisfied_by: BT_TC_ABORTSIGNALISRAISED
   :tests: SWS_CORE_00052, SB_CORE-TYPES-LIB, PUB_CORE_ABORT_INTERFACE
   :tags: test_req_based, test_interface, test_fault_inj

   **Test Scope:**

       - :cpp:func:`ara::core::Abort` API provides functionality to handle non-recoverable errors via abnormal process termination.
       - When :cpp:func:`ara::core::Abort` is invoked, it in turn calls :cpp:func:`ara::core::SetAbortHandler` which is used
         to install a custom handler, following which a ``SIGABRT`` signal is raised by the OS.

   **Test Design:**

       - Set a custom handler using ara::core::SetAbortHandler and define a signal_handler.
       - Before calling :cpp:func:`ara::core::Abort`, the current execution context is saved in a buffer.
       - When :cpp:func:`ara::core::Abort` is invoked, the custom handler is executed first.
       - Then ``std::abort()`` invocation raises ``SIGABRT`` signal and uses the buffer to jump to earlier saved execution context.
       - This approach will keep the program away from terminating abnormally.

   **Expected Result:**

       - All test-cases must pass successfully, without any errors reported.

   Test-Cases
   ^^^^^^^^^^

   **Test-Case:** *CustomAbortHandler_AbortSignalIsRaised*

   **Verifies:**
        - [:need:`SWS_CORE_00052`] ``ara::core::Abort()`` API

   Check to verify that the ``SIGABRT`` signal is raised upon invocation of the :cpp:func:`ara::core::Abort` API

   ========= ===================================================================== ============================================================
   Test Step         Description                                                   Expected Result
   ========= ===================================================================== ============================================================
       1     GTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
             Run command "./AbortOperationSignalIsRaised_BT"                       reported
   ========= ===================================================================== ============================================================


Test Results
------------

.. test-file:: AbortSignalIsRaised_BT test-results
   :id: BT_TC_ABORTSIGNALISRAISED
   :file: _test_reports/bt_reports/AbortSignalIsRaised_BT_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT

Test Execution Log
------------------

.. include:: ../../../_test_reports/bt_reports/AbortSignalIsRaised_BT_report.xml
   :literal:
