.. test_spec:: FGM_FunctionGroupList_isEmpty
   :id: TS_COMPONENT_CONFIGMANAGER_FGLIST_EMPTY
   :status: accepted
   :tests: SC_STM_ECUCFG

.. test_spec:: FGM_FunctionGroupList_isNotEmpty
   :id: TS_COMPONENT_CONFIGMANAGER_FGLIST_NOT_EMPTY
   :status: accepted
   :tests: SC_STM_ECUCFG

.. test_spec:: SOTA_VerifyUpdate_ConfigFGList_isEmpty
   :id: TS_COMPONENT_CONFIGMANAGER_VERIFY_FGLIST_EMPTY
   :status: accepted
   :tests: SC_STM_ECUCFG

.. test_spec:: SOTA_VerifyUpdate_ConfigFGList_isNotEmpty_Invalid_RequestFGList
   :id: TS_COMPONENT_CONFIGMANAGER_VERIFY_FGLIST_NOT_EMPTY_INVALID
   :status: accepted
   :tests: SC_STM_ECUCFG

.. test_spec:: SOTA_VerifyUpdate_ConfigFGList_isNotEmpty_Valid_RequestFGList
   :id: TS_COMPONENT_CONFIGMANAGER_VERIFY_FGLIST_NOT_EMPTY_VALID
   :status: accepted
   :tests: SC_STM_ECUCFG



   **Test Design**

      This test verifies that startup order, SOTA sequences are influenced depending of configured information.

   **Test Details**

      | For details about the individual test case please look at the description in configmanager_CT.cpp
      | For the latest test cases: https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/tests/VRTE_CT/configmanager_CT/configmanager_CT.cpp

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
