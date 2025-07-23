Component Test - Flatcfg
========================

Tests the retrieval of the cluster name and loading the flatcfg configuration using flatcfg.
This functionality is part of :need:`SB_LOG-FRAMEWORK-CORE`.

Setup
-----

.. test_spec:: VRTE_SCT.flatcfg_SCT.test_flatcfg
   :id: TS_COMPONENT_FLATCFG
   :status: accepted
   :tests: SC_LOG_CORE, DD_CONFIGURATION_MODULE, SC_LOG_ADAPTER_DLT

   **Test Scope**

   Tests the cluster name and configuration reading with flatcfg.

   **Test Design**

   The cases and expectations are defined using the GoogleTest Framework.

   **Expected Result**

   All test cases must pass successfully, with no errors reported.
