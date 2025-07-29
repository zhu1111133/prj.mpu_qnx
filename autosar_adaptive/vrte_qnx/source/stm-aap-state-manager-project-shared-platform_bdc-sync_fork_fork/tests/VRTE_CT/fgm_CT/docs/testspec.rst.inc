.. test_spec:: Verify_Successful_TwoStateTransitions
   :id: TS_COMPONENT_VERIFY_SUCCESSFUL_TWOSTATETRANSITIONS
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_EH,
           SC_STM_FGM,
           SWS_SM_00401,
           SWS_SM_00400


   **Test Design**

      | This test validates the state transition of function groups and the common functionality of function group manager.
      | StateClient interface is mocked.
      | State changes for  DefaultFG from On->Off->On are requested.
      | Expected result: ExM will receive request to change state of DefaultFG to On state and later to Off state and then to On state again
      | Test Startup:  
      
      .. uml:: ../../../tests/VRTE_CT/fgm_CT/docs/fgm_CT_startup.puml

   **Test Steps**

      .. uml:: ../../../tests/VRTE_CT/fgm_CT/docs/Verify_Successful_TwoStateTransitions.puml


.. test_spec:: Verify_DefaultFG_Failed_StateTransition
   :id: TS_COMPONENT_FGM_VERIFY_DEFAULTFG_FAILED_STATETRANSITION
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface, test_fault_inj
   :tests: SC_STM_EH,
           SC_STM_FGM,
           SWS_SM_00401,
           SWS_SM_00400


   **Test Design**

      | This test covers common functionality from the FGM under the scenario of a failed FunctionGroup state transition.
      | StateClient interface is mocked.
      | A state change request for DefaultFG is simulated to fail
      | Expected results: SetState returns an error; GetExecutionError is automatically requested by FGM and gets the return value 1 as default value.
      Test Startup:  
      
      .. uml:: ../../../tests/VRTE_CT/fgm_CT/docs/fgm_CT_startup.puml

   **Test Details**

      .. uml:: ../../../tests/VRTE_CT/fgm_CT/docs/Verify_DefaultFG_Failed_StateTransition.puml

.. test_spec:: Verify_StateTransition
   :id: TS_COMPONENT_FGM_VERIFY_STATETRANSITION
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface, test_fault_inj
   :tests: SC_STM_EH,
           SC_STM_FGM,
           SWS_SM_00401,
           SWS_SM_00400


   **Test Design**

      | Verify that new requests coming to FGM from different parts of the code are processed by FGM.
      | Expected results: If the SetState operation is successful, a success response is correctly returned to the other components in STM, indicating that the FG has changed its state.
      Test Startup:  
      
      .. uml:: ../../../tests/VRTE_CT/fgm_CT/docs/fgm_CT_startup.puml

   **Test Details**

      .. uml:: ../../../tests/VRTE_CT/fgm_CT/docs/Verify_StateTransition.puml

