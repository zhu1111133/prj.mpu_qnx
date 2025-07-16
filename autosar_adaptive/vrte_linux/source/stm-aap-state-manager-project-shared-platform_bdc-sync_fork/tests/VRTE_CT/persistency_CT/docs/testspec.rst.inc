.. test_spec:: StartUpOrderVerification/0
   :id: TS_COMPONENT_PERSISTENCY_STARTUPORDERVERIFICATION_0
   :status: accepted
   :tests: SC_STM_SM, SC_STM_PH

.. test_spec:: StartUpOrderVerification/1
   :id: TS_COMPONENT_PERSISTENCY_STARTUPORDERVERIFICATION_1
   :status: accepted
   :tests: SC_STM_SM, SC_STM_PH

.. test_spec:: StartUpOrderVerification/2
   :id: TS_COMPONENT_PERSISTENCY_STARTUPORDERVERIFICATION_2
   :status: accepted
   :tests: SC_STM_SM, SC_STM_PH

.. test_spec:: StartUpOrderVerification/3
   :id: TS_COMPONENT_PERSISTENCY_STARTUPORDERVERIFICATION_3
   :status: accepted
   :tests: SC_STM_SM, SC_STM_PH

.. test_spec:: StartUpOrderVerification/4
   :id: TS_COMPONENT_PERSISTENCY_STARTUPORDERVERIFICATION_4
   :status: accepted
   :tests: SC_STM_SM, SC_STM_PH

.. test_spec:: StartUpOrderVerification/5
   :id: TS_COMPONENT_PERSISTENCY_STARTUPORDERVERIFICATION_5
   :status: accepted
   :tests: SC_STM_SM, SC_STM_PH

   **Test Design**

      This test verifies that startup order is influenced depending of persisted information.

   **Test Details**

      | For details about the individual test case please look at the description in persistency_CT.cpp
      | For the latest test cases: https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/tests/VRTE_CT/persistency_CT/persistency_CT.cpp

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
