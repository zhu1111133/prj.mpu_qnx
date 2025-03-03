.. test_spec:: Verify_FgStateChangeRequestIsRejected_whenInitialMachineStateNotReached
   :id: TS_COMPONENT_FGM_FMEA_VERIFY_FGSTATECHANGEREQUESTISREJECTED_WHENINITIALMACHINESTATENOTREACHED
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface, test_fault_inj
   :tests: SC_STM_EH,
           SC_STM_FGM,
           SWS_SM_00401,
           SWS_SM_00400


   **Test Design**

      | This test validates the state transition of function groups and blocking of state changes due to certain situations
      | StateClient interface is mocked.
      | StateManagement is started and therefore waiting for MachineFG to reach startup state. GetInitialMachineStatate is simulated to fail, then state change for DefaultFG is requested
      | FGM will receive request to change state of DefaultFG while GetInitialMachineStatate failed
      | Expected Result: FGM should block request and EXM should not recieve SetState request for DefaultFG

   **Test Details**

      .. uml:: ../../../tests/VRTE_CT/fgm_fmea_CT/docs/Verify_FgStateChangeRequestIsRejected_whenInitialMachineStateNotReached.puml


.. test_spec:: Verify_FgStateChangeRequestNotBlocked_afterInitialMachineStateReached
   :id: TS_COMPONENT_FGM_FMEA_VERIFY_FGSTATECHANGEREQUESTNOTBLOCKED_AFTERINITIALMACHINESTATEREACHED
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_EH,
           SC_STM_FGM,
           SWS_SM_00401,
           SWS_SM_00400


   **Test Design**

      | This test validates the state transition of function groups after MachineFG::Startup is successfully reached
      | StateClient interface is mocked.
      | StateManagement is started and therefore waiting for MachineFG to reach startup state,  after it is reached, the state change for DefaultFG is requested
      | Expected result: ExM will receive request to change state of DefaultFG after GetInitialMachineStatate passed, thus request is accepted

   **Test Details**

      .. uml:: ../../../tests/VRTE_CT/fgm_fmea_CT/docs/Verify_FgStateChangeRequestNotBlocked_whenInitialMachineStateReached.puml


