.. test_spec:: Verify_Successful_StateTransition/0
   :id: TS_COMPONENT_CM_VERIFY_SUCCESSFUL_STATETRANSITION_KOFF
   :status: accepted
   :tests: SC_STM_CM,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
           SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST

.. test_spec:: Verify_Successful_StateTransition/1
   :id: TS_COMPONENT_CM_VERIFY_SUCCESSFUL_STATETRANSITION_KON
   :status: accepted
   :tests: SC_STM_CM,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
           SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST

.. test_spec:: Verify_Successful_StateTransition/2
   :id: TS_COMPONENT_CM_VERIFY_SUCCESSFUL_STATETRANSITION_KUPDATE
   :status: accepted
   :tests: SC_STM_CM,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
           SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST

.. test_spec:: Verify_Successful_StateTransition/3
   :id: TS_COMPONENT_CM_VERIFY_SUCCESSFUL_STATETRANSITION_KMEMORY_TEST
   :status: accepted
   :tests: SC_STM_CM,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
           SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST

.. test_spec:: Verify_CM_State_Failed/0
   :id: TS_COMPONENT_CM_VERIFY_CM_STATE_FAILED_REJECTED
   :status: accepted
   :tests: SC_STM_CM,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
           SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST

.. test_spec:: Verify_CM_State_Failed/1
   :id: TS_COMPONENT_CM_VERIFY_CM_STATE_FAILED_GENERAL_ERROR
   :status: accepted
   :tests: SC_STM_CM,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
           SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST

.. test_spec:: Verify_CM_State_Failed/2
   :id: TS_COMPONENT_CM_VERIFY_CM_STATE_FAILED_INVALID
   :status: accepted
   :tests: SC_STM_CM,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
           SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
           SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST



   **Test Design**

      This test validates the state transition of component manager and the common functionality of component manager.
      An important part of these tests is also covering the Plugin Manager functionality of loading and unloading plugins. 

   **Test Details**

      | For details about the individual test case please look at the description in cm_CT.cpp
      | For the latest test cases: https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/tests/VRTE_CT/cm_CT/cm_CT.cpp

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
