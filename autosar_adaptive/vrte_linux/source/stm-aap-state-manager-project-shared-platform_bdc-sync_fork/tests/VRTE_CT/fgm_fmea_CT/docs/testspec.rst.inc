.. test_spec:: Verify_FgStateChangeRequestIsRejected_whenInitialMachineStateNotReached
   :id: TS_COMPONENT_FGM_FMEA_VERIFY_FGSTATECHANGEREQUESTISREJECTED_WHENINITIALMACHINESTATENOTREACHED
   :status: accepted
   :tests: SC_STM_FGM

.. test_spec:: Verify_FgStateChangeRequestNotBlocked_whenInitialMachineStateReached
   :id: TS_COMPONENT_FGM_FMEA_VERIFY_FGSTATECHANGEREQUESTNOTBLOCKED_WHENINITIALMACHINESTATEREACHED
   :status: accepted
   :tests: SC_STM_FGM

.. test_spec:: Verify_FgStateChangeRequestIsRejected_whenFgIsUnderUpdate
   :id: TS_COMPONENT_FGM_FMEA_VERIFY_FGSTATECHANGEREQUESTISREJECTED_WHENFGISUNDERUPDATE
   :status: accepted
   :tests: SC_STM_FGM
   
.. test_spec:: Verify_FgStateChangeRequestFromNetworkManagerIsRejected_whenInitialMachineStateNotReached
   :id: TS_COMPONENT_FGM_FMEA_VERIFY_FGSTATECHANGEREQUESTFROMNETWORKMANAGERISREJECTED_WHENINITIALMACHINESTATENOTREACHED
   :status: accepted
   :tests: SC_STM_FGM

.. test_spec:: Verify_FgStateChangeRequestFromNetworkManagerIsRejected_whenFgIsUnderUpdate
   :id: TS_COMPONENT_FGM_FMEA_VERIFY_FGSTATECHANGEREQUESTFROMNETWORKMANAGERISREJECTED_WHENFGISUNDERUPDATE
   :status: accepted
   :tests: SC_STM_FGM

.. test_spec:: Verify_FgStateChangeRequestIsRejected_whenFgIsPersistedAsVerifiedUpdateFgBeforeMachineReset
   :id: TS_COMPONENT_FGM_FMEA_VERIFY_FGSTATECHANGEREQUESTISREJECTED_WHENFGISPERSISTEDASVERIFIEDUPDATEFGBEFOREMACHINERESET
   :status: accepted
   :tests: SC_STM_FGM

   **Test Design**

      This test validates the incoming  state transition request for function groups are blocked when they arrive in an inappropriate state
      A state request for a function group is blocked if:
         1) Machine initial state transition has not been completed
         2) The function group is under update

   **Test Details**

      | For details about the individual test case please look at the description in fgm_fmea_CT.cpp
      | For the latest test cases: https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/tests/VRTE_CT/fgm_fmea_CT/fgm_fmea_CT.cpp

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