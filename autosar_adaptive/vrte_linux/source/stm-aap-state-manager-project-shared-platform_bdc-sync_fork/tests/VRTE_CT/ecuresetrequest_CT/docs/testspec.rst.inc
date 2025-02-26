.. test_spec:: DisableRapidShutdownBroadcastingEvent
   :id: TS_COMPONENT_ECURESETREQUEST_DISABLE_RAPID_SHUTDOWN
   :status: accepted
   :tests: SC_STM_SEH_RR,
           SC_PLUGIN_INTERFACE_ECURESET_REQUEST

.. test_spec:: EnableRapidShutdownBroadcastingEvent
   :id: TS_COMPONENT_ECURESETREQUEST_ENABLE_RAPID_SHUTDOWN
   :status: accepted
   :tests: SC_STM_SEH_RR,
           SC_PLUGIN_INTERFACE_ECURESET_REQUEST

.. test_spec:: SendResetRequestError
   :id: TS_COMPONENT_ECURESETREQUEST_RESET_REQUEST_PASS
   :status: accepted
   :tests: SC_STM_SEH_RR,
           SC_PLUGIN_INTERFACE_ECURESET_REQUEST

.. test_spec:: SendResetRequestSuccess
   :id: TS_COMPONENT_ECURESETREQUEST_RESET_REQUEST_FAIL
   :status: accepted
   :tests: SC_STM_SEH_RR,
           SC_PLUGIN_INTERFACE_ECURESET_REQUEST



   **Test Design**

      This test covers the 2-way communication between EcuResetRequest and Fsmmanagerosm using eventhandler. 
      This test also covers the persistency part for the EnableRapidShutdown feature.

   **Test Details**

      | For details about the individual test case please look at the description in ecuresetrequest_CT.cpp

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
