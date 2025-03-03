.. test_spec:: Verify_SyncPointIsClearedWhenSettingPlatformFGStateSuccess
   :id: TS_CT_STARTUP_MANAGER_FG_PLATFORM_SUCCESS
   :status: accepted
   :tests: SC_STM_SM,
           SC_STM_LOGGING
 
   **Test Design**

      This test verifies that the function group sync point in SM is influenced trasition state of PlatformFG to On

   **Test Details**

      | For details about the individual test case please look at the description in startupmanager_CT.cpp
      | For the latest test cases: https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/tests/VRTE_CT/startupmanager_CT/startupmanager_CT.cpp


.. test_spec:: Verify_SyncPointIsUnClearedWhenNotReceivedSetFGState
   :id: TS_CT_STARTUP_MANAGER_STATE_NOT_REACHED
   :status: accepted
   :tests: SC_STM_SM,
           SC_STM_LOGGING

   **Test Design**

      This test verifies that the function group sync point in SM is influenced trasition state of PlatformFG to On

   **Test Details**

      | For details about the individual test case please look at the description in startupmanager_CT.cpp
      | For the latest test cases: https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/tests/VRTE_CT/startupmanager_CT/startupmanager_CT.cpp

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
