Component Test - CORE - Fifo interaction
========================================

Tests the usage of OS fifos which is part of :need:`SB_LOG-FRAMEWORK-CORE`.

Setup
-----

.. test_spec:: VRTE_SCT.core_fifo_SCT.test_core_fifo
   :id: TS_COMPONENT_CORE_FIFO
   :tests: SB_LOG-FRAMEWORK-CORE, DD_LOG_IPC_FIFO, SC_LOG_ADAPTER_DLT

   **Test Scope**

   Tests the fifo usage from :need:`SB_LOG-FRAMEWORK-CORE`.

   **Test Design**

   The cases and expectations are defined in gtest.
