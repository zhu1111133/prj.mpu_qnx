.. test_spec:: BtNamespace
   :id: TS_BINARY_NAMESPACE
   :status: accepted
   :tests: SB_LIB_FLATCFG, VRTE_SWS_FLATCFG_00101
   :satisfied_by: TR_BINARY_NAMESPACE

   **Test Design**

      The following scenarios have been identified and will be tested:

      - Scenario 1: Check ``FlatCfg`` class is defined in ``flatcfg`` namespace

      Used methods to determine the test content:

      - Requirement based test

   **Test Details**

      - Scenario 1: Check ``FlatCfg`` class is defined in ``flatcfg`` namespace

         #. Use ``is_defined<T>`` trait

            **Description**

               Create ``is_defined<::flatcfg::FlatCfg>`` type.

            **Expected Result**

               Static member ``value`` on created type is ``true``.
