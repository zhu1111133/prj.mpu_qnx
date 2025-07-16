.. test_spec:: validates_parallel_calls_to_function_groups
   :id: TS_BINARY_STATEMACHINE_PARALLEL_FG_STATE_CHANGE
   :status: accepted
   :tests: SB_EXE_STM, SWS_SM_00400, SWS_SM_00401, SWS_SM_00611, SWS_SM_00609 
   :tags: test_req_based

   **Test Design**
      
      This test shall verify that ActionListItems are processed parallely in the absence of SYNC ActionListItem by triggering Agent_02 to state S_Off and then state S_On. State Agent_02/S_0ff consists of 
      FG1/Off, FG2/Off and FG3/Off actionItems and state Agent_02/S_On consists of FG1/On, FG2/On and FG3/On actionItems. As there is no 'SYNC' actionItem, the RequestState actions are executed parallely [SWS_SM_00611].
      To verify parallel execution of setState request, Function Group FG1 reports set state success after 3 seconds, FG2 reports are 2 seconds and FG3 reports after 1 second.

      This test uses the configuration found in cfg001.

      :ref:`cfg001 configuration<cfg001_machine_configuration>`

   **Test Environment & Preparation:**

      .. literalinclude:: /tests/Readme.md

   **Test Steps**

      #. **Test step**

            # starting exm daemon and MachineFG::Startup.

            #. **Expected Result**
               * stm daemon in running. It starts the Controller in InitialMode.
               * Agent2 is created, its StateMachineService is offered. Following log has to be found "<EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_02;start>"
               * Verifying that Controller::InitialMode ActionList is succesfully processed with this log "Broadcasting <EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS>"

       #. **Test step**

            # Starting manually state_machine_one_shot_agent2_proxy_process process with trigger 2001 and service instance ID for Agent_02.  The trigger 2001 requests STM to set state S_Off for Agent_02

            #. **Expected Result**
               * Following log has to be found "Skeleton RequestState called for instanceID: 64553 with trigger: 2001"
               * Next log message to be found is, 'Processing requests for Agent_02 - S_On - 2001 - S_Off'. 
               * EXM terminates the processes included in FG1, FG2 and FG3. (Not to be tested)
               * Transition was successful with this log message 'Success processing requests for Agent_02 - S_Off - 2001' 
               

      #. **Test step**

            # RequestState S_On for Agent_02 by manually starting state_machine_one_shot_agent2_proxy_process process with trigger 2000 and service instance ID for Agent_02

            #. **Expected Result**
               * Following log has to be found "Skeleton RequestState called for instanceID: 64553 with trigger: 2000"
               * Expected a log message as 'Processing requests for Agent_02 - S_Off - 2000 - S_On'. 

      #. **Test step**

            # Testing SWS_SM_00400 and SWS_SM_00609. Request state change in Function Groups FG1, FG2 and FG3 with StateClientAPI.  

            #. **Expected Result**
               # This log message are expected as first log msg "StateClient->SetState("FG1", "On")"
               # This log message are expected as second log msg "StateClient->SetState("FG2", "On")"
               # This log message are expected as third log msg "StateClient->SetState("FG3", "On")"

      #. **Test step  

            # Testing SWS_SM_00401 and SWS_SM_00611. The ActionListItems for Agent_02/On state are processed parallely in the absence of 'SYNC'.

            #. **Expected Result**
               # This log message is received first 'Setting function group "FG3" to state "On" succeeded' 
               # This log message is received second 'Setting function group "FG2" to state "On" succeeded'
               # This log message is received third 'Setting function group "FG1" to state "On" succeeded.'
               
      #. **Test step**
            
            # Verifying successful state transition for Agent_02.

            # **Expected Result**
               # The following log is expected to verify successful state transition, "Success processing requests for Agent_02 - S_On - 2000".

      #. **Test step**
            
            # Controller state changed to S_Shutdown. 

            #. **Expected Result**
               # Controller transitions to S_Shutdown state.
               # These results are not tested as it is out of scope for this test specification.

   **Post Conditions**

      # Terminate any running processes that are running.


.. test_spec:: validates_parallel_calls_to_function_groups_with_two_FG_fails
   :id: TS_BINARY_STATEMACHINE_PARALLEL_FG_STATE_CHANGE_TWO_FAIL
   :status: accepted
   :tests: SB_EXE_STM, SWS_SM_CONSTR_00014, SWS_SM_00601, SWS_SM_00602, SWS_SM_00611
   :tags: test_req_based

   **Test Design**
   
   This test shall verify that ExecutionError is reported via SetState from StateClient. Manually requesting a state change for Agent_02 with trigger
   2000 from S_Off then S_On. After the request the processes mapped to Function Group FG1 and FG2 are unexpectedly terminated. 
   This causes transition fail error for FG1/On and FG2/On and returns an ExecutionError of corresponding included processes.[SWS_SM_00601][ SWS_SM_CONSTR_00014]
   This test uses the configuration found in cfg001.

   :ref:`cfg001 configuration<cfg001_machine_configuration>`

   **Test Environment & Preparation:**

      .. literalinclude:: /tests/Readme.md

   **Test Steps**

      #. **Test step**

            # starting exm daemon and MachineFG::Startup.

            #. **Expected Result**
               * stm daemon in running. It starts the Controller in InitialMode.
               * Agent2 is created, its StateMachineService is offered. Following log has to be found "<EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_02;start>"
               * Verifying that Controller::InitialMode ActionList is succesfully processed.

      #. **Test step**

            # Starting manually state_machine_one_shot_agent2_proxy_process process with trigger 2001 and service instance ID for Agent_02.  The trigger 2001 requests STM to set state S_Off for Agent_02

            #. **Expected Result**
               * Following log has to be found "Skeleton RequestState called for instanceID: 64553 with trigger: 2001"
               * Next log message to be found is, 'Processing requests for Agent_02 - S_On - 2001 - S_Off'. 
               * EXM terminates the processes included in FG1, FG2 and FG3. (Not to be tested)
               * Transition was successful with this log message 'Success processing requests for Agent_02 - S_Off - 2001' 

      #. **Test step**

            # RequestState S_On for Agent_02 by starting state_machine_one_shot_agent2_proxy_process process with trigger 2000 and service instance ID for Agent_02.

            #. **Expected Result**
               * Following log has to be found "Skeleton RequestState called for instanceID: 64553 with trigger: 2000"
               * Expected a log message as 'Processing requests for Agent_02 - S_Off - 2000 - S_On'. 

      #. **Test step**

            # Testing SWS_SM_00400 and SWS_SM_00609. Request state change in Function Groups FG1, FG2 and FG3 with StateClientAPI.  

            #. **Expected Result**
               # This log message are expected as first log msg "StateClient->SetState("FG1", "On")"
               # This log message are expected as second log msg "StateClient->SetState("FG2", "On")"
               # This log message are expected as third log msg "StateClient->SetState("FG3", "On")"  

              
      #. **Test step**

            # FG1 , FG2 and FG3 start state transition to On state. Manually terminating process_FG1 and process_FG2 before they report 'kRunning'.

            #. **Expected Result**
            
               * This log is expected, "Setting function group "FG3" to state "On" succeeded." [SWS_SM_00401 and SWS_SM_00611]
               * This log verifies that process_FG1 is terminating -"Killing "process_FG1" ..."
               * This log verifies that process_FG2 is terminating -"Killing "process_FG2" ..."   
               * State transition for FG1/On and FG2/On fails. [ToDO: Find the logs]

      #. **Test step**

            # Testing *SWS_SM_00601* and *SWS_SM_CONSTR_00014*. Reaction to ExecutionError report from StateClient for failing state change in FG1/On and FG2/On. 

            #. **Expected Result**

               # Log for execution error message for FG2/On is this "Broadcasting <EV_EH_SET_SM_EXEC_ERROR_EVENT><FG2;231>"
               # Log for execution error message for FG1/On is this "Broadcasting <EV_EH_SET_SM_EXEC_ERROR_EVENT><FG1;230>" 
               # Internal flag 'ErrorRecoveryOngoing' is set with this log message - "ErrorRecoveryOngoing is set on 1 for state machine Agent_02"
               # As a response to the execution error values, Agent 2 transitions to state S_Off with this log message - "Next state is set to: S_Off due to ANY case error."
               

      #. **Test step**

            # **Testing *SWS_SM_00602*. The ErrorRecoveryOngoing flag is reset after request setState Agent_02/S_Off Succeeds.

            #. **Expected Result**

               * This log verifies Agent_02 state change to S_Off was succesfull for FG2 "Success processing requests for Agent_02 - S_Off - 231"
               * This log verifies Agent_02 state change to S_Off was succesfull for FG1 "Success processing requests for Agent_02 - S_Off - 230"
               * This is the log showing resetting of internal flag "Switching ErrorRecoveryOngoing back to false."

      #. **Test step**
            
            # Controller state changed to S_Shutdown. 

            #. **Expected Result**

               # Controller transitions to S_Shutdown state.
               # These results are not tested as it is out of scope for this test specification.


   **Post Conditions**

         # Terminate any running processes that are running.
          