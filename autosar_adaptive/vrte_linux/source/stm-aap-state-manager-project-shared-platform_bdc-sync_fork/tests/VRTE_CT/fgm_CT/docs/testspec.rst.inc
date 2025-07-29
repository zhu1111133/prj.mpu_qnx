.. test_spec:: Verify_Successful_StateTransition/0
   :id: TS_COMPONENT_FGM_VERIFY_SUCCESSFUL_STATETRANSITION_DEFAULT_SUCCESS
   :status: accepted
   :tests: SC_STM_FGM, 
           SC_PLUGIN_INTERFACE_RECOVERY_ACTION,
           SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT,
           SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR,
           SC_STM_PLUGINMANAGER           

.. test_spec:: Verify_Successful_StateTransition/1
   :id: TS_COMPONENT_FGM_VERIFY_SUCCESSFUL_STATETRANSITION_DEFAULT_INVALID
   :status: accepted
   :tests: SC_STM_FGM, 
           SC_PLUGIN_INTERFACE_RECOVERY_ACTION,
           SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT,
           SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR,
           SC_STM_PLUGINMANAGER           

.. test_spec:: Verify_Successful_StateTransition/2
   :id: TS_COMPONENT_FGM_VERIFY_SUCCESSFUL_STATETRANSITION_MACHINE_RESTART_SUCCESS
   :status: accepted
   :tests: SC_STM_FGM, 
           SC_PLUGIN_INTERFACE_RECOVERY_ACTION,
           SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT,
           SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR,
           SC_STM_PLUGINMANAGER           

.. test_spec:: Verify_Successful_StateTransition/3
   :id: TS_COMPONENT_FGM_VERIFY_SUCCESSFUL_STATETRANSITION_MACHINE_SHUTDOWNOS_SUCCESS
   :status: accepted
   :tests: SC_STM_FGM, 
           SC_PLUGIN_INTERFACE_RECOVERY_ACTION,
           SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT,
           SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR,
           SC_STM_PLUGINMANAGER           

.. test_spec:: Verify_DefaultFG_Failed_StateTransition_GetExecutionError_does_not_work
   :id: TS_COMPONENT_FGM_VERIFY_DEFAULTFG_FAILED_STATETRANSITION_GETEXECUTIONERROR_DOES_NOT_WORK
   :status: accepted
   :tests: SC_STM_FGM, 
           SC_PLUGIN_INTERFACE_RECOVERY_ACTION,
           SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT,
           SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR,
           SC_STM_PLUGINMANAGER           

.. test_spec:: Verify_DefaultFG_Failed_StateTransition_GetExecutionError_works
   :id: TS_COMPONENT_FGM_VERIFY_DEFAULTFG_FAILED_STATETRANSITION_GETEXECUTIONERROR_WORKS
   :status: accepted
   :tests: SC_STM_FGM, 
           SC_PLUGIN_INTERFACE_RECOVERY_ACTION,
           SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT,
           SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR,
           SC_STM_PLUGINMANAGER         


   **Test Design**

      This test validates the state transition of function groups and the common functionality of function group manager.
      An important part of these tests is also covering the Plugin Manager functionality of loading and unloading plugins.

   **Test Details**

      | For details about the individual test case please look at the description in fgm_CT.cpp
      | For the latest test cases: https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/tests/VRTE_CT/fgm_CT/fgm_CT.cpp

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
