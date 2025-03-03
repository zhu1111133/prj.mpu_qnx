CreateLogger Tests
===================

Tests the `ara::log::CreateLogger` API feature of
:need:`SB_LOG-FRAMEWORK-IF`.

Setup
-----

.. uml::

   () fifo_control
   () fifo_data
   package "process" {
    [BT] - [librb-aralog-if.so] : uses
    [librb-aralog-if.so] - [librb-aralog-core.so] : uses
    fifo_control --> [librb-aralog-core.so]
    [librb-aralog-core.so] <<under test>>
    [librb-aralog-core.so] --> fifo_data
   }


.. test_spec:: VRTE_BT.CreateLogger_BT.test_create_logger
   :id: TS_BINARY_CREATELOGGER
   :status: accepted
   :tests: SWS_LOG_00122, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, PUB_LOG_LOGGING_INTERFACE_R21-11

   **Test Scope**

   Use of the `ara::log::CreateLogger` API in different stages of the process lifecycle.


   **Test Design**

   Execute the `CreateLogger` call before, after and in main.
   Inside main it will also be called before and after `ara::core::Initialize` and
   `ara::core::Deinitialize`.


   **Expected Result**

   The functions should not block indefinitely with or without an existing backend
   FIFO.
