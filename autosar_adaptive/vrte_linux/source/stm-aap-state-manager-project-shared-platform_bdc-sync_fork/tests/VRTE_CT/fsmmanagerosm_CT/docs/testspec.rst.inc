.. test_spec:: AfterRunTimerOnBroadcastingEventRestart
   :id: TS_COMPONENT_OSM_MANAGER_AFTERRUNTIMERONBROADCASTINGEVENTRESTART
   :status: accepted
   :tests: SWS_SM_00106,
           SWS_SM_00107, 
           SC_STM_OSM, 
           SC_PLUGIN_INTERFACE_DIAGNOSTIC_CONVERSATION,
           SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER,
           SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST

.. test_spec:: AfterRunTimerOffBroadcastingEventRestart
   :id: TS_COMPONENT_OSM_MANAGER_AFTERRUNTIMEROFFBROADCASTINGEVENTRESTART
   :status: accepted
   :tests: SWS_SM_00106,
           SWS_SM_00107, 
           SC_STM_OSM, 
           SC_PLUGIN_INTERFACE_DIAGNOSTIC_CONVERSATION,
           SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER,
           SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST

.. test_spec:: AfterRunTimerOffWrongTypeBroadcastingEventRestart
   :id: TS_COMPONENT_OSM_MANAGER_AFTERRUNTIMEROFFWRONGTYPEBROADCASTINGEVENTRESTART
   :status: accepted
   :tests: SWS_SM_00106,
           SWS_SM_00107, 
           SC_STM_OSM, 
           SC_PLUGIN_INTERFACE_DIAGNOSTIC_CONVERSATION,
           SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER,
           SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST

.. test_spec:: AfterRunTimerOnBroadcastingEventShutdown
   :id: TS_COMPONENT_OSM_MANAGER_AFTERRUNTIMERONBROADCASTINGEVENTSHUTDOWN
   :status: accepted
   :tests: SWS_SM_00106,
           SWS_SM_00107, 
           SC_STM_OSM, 
           SC_PLUGIN_INTERFACE_DIAGNOSTIC_CONVERSATION,
           SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER,
           SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST

.. test_spec:: AfterRunTimerOffBroadcastingEventShutdown
   :id: TS_COMPONENT_OSM_MANAGER_AFTERRUNTIMEROFFBROADCASTINGEVENTSHUTDOWN
   :status: accepted
   :tests: SWS_SM_00106,
           SWS_SM_00107, 
           SC_STM_OSM, 
           SC_PLUGIN_INTERFACE_DIAGNOSTIC_CONVERSATION,
           SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER,
           SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST

.. test_spec:: AfterRunTimerOffWrongTypeBroadcastingEventShutdown
   :id: TS_COMPONENT_OSM_MANAGER_AFTERRUNTIMEROFFWRONGTYPEBROADCASTINGEVENTSHUTDOWN
   :status: accepted
   :tests: SWS_SM_00106,
           SWS_SM_00107, 
           SC_STM_OSM, 
           SC_PLUGIN_INTERFACE_DIAGNOSTIC_CONVERSATION,
           SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER,
           SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST

   **Test Design**

      This tests cover the logic for the enable rapid shutdown feature where we verify that the after run delay is or is not considered based on 
      the value of enable rapid shutdown.
      The interaction between UpdateRequestIF and OSM will be verified by sota_CT.

   **Test Details**

      | For details about the individual test case please look at the description in fsmmanagerosm_CT.cpp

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
