.. test_spec:: NetworkManagerProject_StartupFlatCfgParsing
   :id: TS_COMPONENT_NM_STARTUPFLATCFGPARSING
   :status: accepted
   :tests: SC_STM_NM,
           SC_PLUGIN_INTERFACE_NETWORK_STATE

.. test_spec:: NetworkManagerProject_Bradcasting_events_to_EH
   :id: TS_COMPONENT_NM_BROADCASTING_VALID_EVENT
   :status: accepted
   :tests: SC_STM_NM,
           SC_PLUGIN_INTERFACE_NETWORK_STATE

.. test_spec:: NetworkManagerProject_Bradcasting_invalid_event_to_EH
   :id: TS_COMPONENT_NM_BROADCASTING_INVALID_EVENT
   :status: accepted
   :tests: SC_STM_NM,
           SC_PLUGIN_INTERFACE_NETWORK_STATE


   **Test Design**

      This test covers the configuration settings for the NM subcomponent

   **Test Details**

      | For details about the individual test case please look at the description in networkstate_CT.cpp

   **Test Execution**

      #. **Description**

            Set needed env vars
               ``export VARIANT_ID="prp_class1_qnx_qemu_x86" && export DOMAIN="VRTEonQNX" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (QNX)
               ``export VARIANT_ID="prp_class1_linux_qemu_x86" && export DOMAIN="VRTEonLinux" && export VARIANTDATAPACKAGENAME="_sys_variants"`` (Linux)
            Build unit tests and all artifacts for testing
               ``conan build tests/VRTE_CT/conanfile.py``
            Run component tests
               ``cd _ct`` & ``python3 -u ct_run.py``

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!
