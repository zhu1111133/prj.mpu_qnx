LOG Core Library - IPC Component Test
=====================================

- Tests the usage of OS FIFOs (named pipes) which are part of :need:`SB_LOG-FRAMEWORK-CORE`.
- Components under test are :need:`SC_LOG_MSG_HANDLER` and its interactions with :need:`SC_LOG_DLT_MGR`.

Test Specification
------------------

.. test_spec:: VRTE_CT.core_fifo_CT.test_core_fifo
   :id: TS_CT_CORE_FIFO
   :status: accepted
   :tests: SC_LOG_MSG_HANDLER, SC_LOG_DLT_MGR, DD_LOG_IPC_FIFO, TPS_MANI_02384
   :tags: test_interface, test_req_based

   **Test Scope:**

      Tests the FIFO usage between :need:`SB_LOG-FRAMEWORK-CORE` and :need:`SB_LOG-DLT-DAEMON`, specifically the interactions between:

      - The dequeueing of logs from the internal ringbuffer present as part of :need:`SC_LOG_MSG_HANDLER`
      - Handing them over to the ``RemoteSink`` interface of :need:`SC_LOG_DLT_MGR` by the ``ConsumerThread`` class.

   **Test Design:**

      The cases and expectations are defined using the GoogleTest Framework.

   **Expected Result:**

      All test cases must pass successfully, with no errors reported.


Test Results
------------

.. test-file:: core_fifo_CT Component-Test results
   :id: CT_TC_CORE_FIFO
   :file: _test_reports/_ct_reports/pytest_execution_report.xml
   :tags: CT
   :auto_suites:
   :auto_cases:
