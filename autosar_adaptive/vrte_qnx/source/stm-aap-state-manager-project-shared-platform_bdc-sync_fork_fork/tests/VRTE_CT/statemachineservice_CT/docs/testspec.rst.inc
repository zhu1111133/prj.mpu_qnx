.. test_spec:: testSMSSendEventAndReceiveSuccess
   :id: TS_COMPONENT_STATE_MACHINE_SERVICE_SUCCESSFULL_TRANSITION
   :status: accepted
   :tests: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE
   :tags: test_equi_class

   **Test Environment**

      **Description**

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

   **Test Design**
      This test covers the 2-way communication between StateMachineService and a helper class which sends the events that StateMachineManager would send back to the SMS using eventhandler. 
      
      Description: Test Receive Success

      Expected result: Expect SMS to send EV_EH_SET_SM_STATE event and receive Success response

   **Test Steps**

   .. uml:: ../../../tests/VRTE_CT/statemachineservice_CT/docs/testSMSSendEventAndReceiveSuccess.puml

.. test_spec:: testSMSSendEventAndReceiveFailedInvalidValue
   :id: TS_COMPONENT_STATE_MACHINE_SERVICE_INVALID_VALUE
   :status: accepted
   :tests: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE
   :tags: test_equi_class

   **Test Environment**

      **Description**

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

   **Test Design**
      This test covers the 2-way communication between StateMachineService and a helper class which sends the events that StateMachineManager would send back to the SMS using eventhandler. 
      
      Description: Test Receive Failed Invalid Value

      Expected result: Expect SMS to send EV_EH_SET_SM_STATE event and receive Failed Invalid Value response

   **Test Steps**

   .. uml:: ../../../tests/VRTE_CT/statemachineservice_CT/docs/testSMSSendEventAndReceiveFailedInvalidValue.puml

.. test_spec:: testSMSSendEventAndReceiveFailedTransitionNotAllowed
   :id: TS_COMPONENT_STATE_MACHINE_SERVICE_TRANSITION_NOT_ALLOWED
   :status: accepted
   :tests: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE
   :tags: test_equi_class

   **Test Environment**

      **Description**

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

   **Test Design**
      This test covers the 2-way communication between StateMachineService and a helper class which sends the events that StateMachineManager would send back to the SMS using eventhandler. 
      
      Description: Test Receive Failed Transitiom Not Allowed

      Expected result: Expect SMS to send EV_EH_SET_SM_STATE event and receive Failed Transition Not Allowed response

   **Test Steps**

   .. uml:: ../../../tests/VRTE_CT/statemachineservice_CT/docs/testSMSSendEventAndReceiveFailedTransitionNotAllowed.puml

.. test_spec:: testSMSSendEventAndReceiveFailedRecoveryOngoing
   :id: TS_COMPONENT_STATE_MACHINE_SERVICE_RECOVERY_ONGOING
   :status: accepted
   :tests: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE
   :tags: test_equi_class

   **Test Environment**

      **Description**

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

   **Test Design**
      This test covers the 2-way communication between StateMachineService and a helper class which sends the events that StateMachineManager would send back to the SMS using eventhandler. 
      
      Description: Test Receive Failed Recovery Ongoing

      Expected result: Expect SMS to send EV_EH_SET_SM_STATE event and receive Failed Recovery Ongoing response

   **Test Steps**

   .. uml:: ../../../tests/VRTE_CT/statemachineservice_CT/docs/testSMSSendEventAndReceiveFailedRecoveryOngoing.puml

.. test_spec:: testSMSSendEventAndReceiveFailedTransitionFailed
   :id: TS_COMPONENT_STATE_MACHINE_SERVICE_TRANSITION_FAILED
   :status: accepted
   :tests: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE
   :tags: test_equi_class

   **Test Environment**

      **Description**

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

   **Test Design**
      This test covers the 2-way communication between StateMachineService and a helper class which sends the events that StateMachineManager would send back to the SMS using eventhandler. 
      
      Description: Test Receive Failed Transition Failed

      Expected result: Expect SMS to send EV_EH_SET_SM_STATE event and receive Failed Transition Failed response

   **Test Steps**

   .. uml:: ../../../tests/VRTE_CT/statemachineservice_CT/docs/testSMSSendEventAndReceiveFailedTransitionFailed.puml
      

.. test_spec:: testSMSSendEventAndReceiveFailedCanceled
   :id: TS_COMPONENT_STATE_MACHINE_SERVICE_CANCELED
   :status: accepted
   :tests: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE
   :tags: test_equi_class

   **Test Environment**

      **Description**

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

   **Test Design**
      This test covers the 2-way communication between StateMachineService and a helper class which sends the events that StateMachineManager would send back to the SMS using eventhandler. 
      
      Description: Test Receive Failed Canceled

      Expected result: Expect SMS to send EV_EH_SET_SM_STATE event and receive Failed Canceled response

   **Test Steps**

   .. uml:: ../../../tests/VRTE_CT/statemachineservice_CT/docs/testSMSSendEventAndReceiveFailedCanceled.puml

.. test_spec:: testSMSSendEventAndReceiveStopSM
   :id: TS_COMPONENT_STATE_MACHINE_SERVICE_STOP_RESPONSE
   :status: accepted
   :tests: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE
   :tags: test_equi_class

   **Test Environment**

      **Description**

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

   **Test Design**
      This test covers the 2-way communication between StateMachineService and a helper class which sends the events that StateMachineManager would send back to the SMS using eventhandler. 
      
      Description: Test Receive Stop State Machine

      Expected result: Expect SMS to send EV_EH_SET_SM_STATE event and receive Stop SM response

   **Test Steps**

   .. uml:: ../../../tests/VRTE_CT/statemachineservice_CT/docs/testSMSSendEventAndReceiveStopSM.puml
      