ExM_ucm_trigger_QT
=================================================

.. test_spec:: ExM_ucm_trigger_QT
   :id: TS_QT_EXM_UCM_TRIGGER
   :status: accepted
   :tests: SWS_EM_EXT_100001, SWS_EM_EXT_100002

   **Test Case Design**

      The test shall check update in  configuration once ucm trigger received.

      Two set of configuration used:
         1. Before Ucm trigger(under folder arxm_A)
         2. After ucm trigger(under folder arxml_B)

      The processes used :
         * Process_A : reporting process, configured under arxm_B
         * Process_B : reporting process, configured under arxml_B
         * Process_C : reporting process, configured under arxml_A 
         * Instance_SM: reporting process, configured under arxm_A and arxm_B both

      arxml_A : Process_C under machineState restart and instance SM under machineState startup and restart.
      arxml_B : process_A and Process_B under the machineState restart and instance SM under machineState startup and restart.
 
   **Test Steps**

        1. Initiate an API request of StateClient::SetState to machineState::Restart.
            
        **Expected Result:** 
        
            * Ensure Process_C is running.

        2. Initiate an API request of StateClient::SetState to machineState::StartUp. Update the existing ecucfg (arxml_A) with new configuration(arxml_B).

        **Expected Result:** 
        
            * Verify the transition to startup is successful and configurations are updated.

        3. UCM trigger is called and initiate an API request of StateClient::SetState to machineState::Restart.

        **Expected Result:** 
        
            * Conguration reload happened with new ecucfg and Process_A & Process_B are running.

        