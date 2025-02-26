Component Test - CORE - Flatcfg
===============================

Tests the retrieval of the manifest values using flatcfg.
This functionality is part of :need:`SB_LOG-FRAMEWORK-CORE`.

Setup
-----

.. test_spec:: VRTE_SCT.core_flatcfg_SCT.test_core_flatcfg
   :id: TS_COMPONENT_CORE_FLATCFG
   :status: accepted
   :tests: SC_LOG_CORE, DD_CONFIGURATION_MODULE

   **Test Scope**

   Tests the configuration reading with flatcfg.

   **Test Design**

   The cases and expectations are defined using the GoogleTest Framework.

   **Expected Result**

   All test cases must pass successfully, with no errors reported.
