#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "DENSO Corporation, 2023"

from pathlib import Path
import sys
import pytest
import time

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from stm_test_tools import binary_test

class STM_State_Machine_Parallel_FG_State(binary_test.TestCase):
    SMS_CONTROLLER_ID_ONE_SHOT = 'state_machine_one_shot_proxy_exe/RootSwComponentPrototype_one_shot_proxy/SwComponentPrototype_SMM/RP_SMS_Controller'
    SMS_AGENT_02_ID = 'state_machine_agent_02_proxy_exe/RootSwComponentPrototype_agent_02_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_02'
    SMS_AGENT_02_ID_ONE_SHOT = 'state_machine_one_shot_agent2_proxy_exe/RootSwComponentPrototype_one_shot_agent2_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_02'

    def test_validates_parallel_calls_to_function_groups(self):
        '''
        This test shall verify that ActionListItems are processed parallely in the absence of SYNC ActionListItem by triggering Agent_02 to state S_Off and then state S_On.
        '''
        # Verify Controller is in InitialMode
        self.assert_trace('Broadcasting <EV_EH_TRIGGER_INITIAL_CONTROLLER_STATE>')
        self.assert_trace('Broadcasting <EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS>')

        # Check Agent_02 is started
        self.assert_trace('<EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_02;start>')

        # Starting manually state_machine_one_shot_agent2_proxy_process process with trigger 2001 and service instance ID for Agent_02.        
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT_A2, args=[self.SMS_AGENT_02_ID_ONE_SHOT,'2001'])
        self.assert_trace('Skeleton RequestState called for instanceID: 64553 with trigger: 2001')
        self.assert_trace('Processing requests for Agent_02 - S_On - 2001 - S_Off')
        self.assert_trace('Success processing requests for Agent_02 - S_Off - 2001')

        # RequestState S_On for Agent_02 by manually starting state_machine_one_shot_agent2_proxy_process with trigger 2000 and service instance ID for Agent_02
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT_A2, args=[self.SMS_AGENT_02_ID_ONE_SHOT, '2000'])
        self.assert_trace('Skeleton RequestState called for instanceID: 64553 with trigger: 2000')
        self.assert_trace('Processing requests for Agent_02 - S_Off - 2000 - S_On')

        # Trace start and end points set measure period between traces. 
        start_trace_FG1 = 'StateClient->SetState("FG1", "On")'
        start_trace_FG2 = 'StateClient->SetState("FG2", "On")'
        start_trace_FG3 = 'StateClient->SetState("FG3", "On")'
        end_trace_FG1 = 'Setting function group "FG1" to state "On" succeeded.'
        end_trace_FG2 = 'Setting function group "FG2" to state "On" succeeded.'
        end_trace_FG3 = 'Setting function group "FG3" to state "On" succeeded.'
        
        # Testing SWS_SM_00400 and SWS_SM_00609. Request state change in Function Groups FG1, FG2 and FG3 with StateClientAPI.
        self.assert_trace(start_trace_FG1)
        self.assert_trace(start_trace_FG2)
        self.assert_trace(start_trace_FG3)
        
        self.assert_trace(end_trace_FG1)
        self.assert_trace(end_trace_FG2)
        self.assert_trace(end_trace_FG3)

        # Print the period between traces to check the ActionListItems for Agent_02/On state are processed parallely in the absence of 'SYNC'[SWS_SM_00611, SWS_SM_00401]  
        self.log.info('Period between \'StateClient->SetState("FG1", "On")\' and \'"FG3" to state "On" succeeded\' ')
        self.assert_period_between_traces(start_trace_FG1,end_trace_FG3,1, 4)
        self.log.info('Period between \'StateClient->SetState("FG1", "On")\' and \'"FG2" to state "On" succeeded\' ')
        self.assert_period_between_traces(start_trace_FG1,end_trace_FG2,1, 4)
        self.log.info('Period between \'StateClient->SetState("FG1", "On")\' and \'"FG1" to state "On" succeeded\' ')
        self.assert_period_between_traces(start_trace_FG1,end_trace_FG1,1, 4)

        # Verifying succesfull state transition for Agent_02.
        self.assert_trace('Success processing requests for Agent_02 - S_On - 2000')

        # Controller state changed to S_Shutdown.
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT,'107'])
        # NOTE: These results are not tested as it is out of scope for this test specification.
        # self.assert_trace('Processing requests for Controller - S_Startup - 107 - S_Shutdown')
        # self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><MachineFG;Shutdown>')
        # self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><MachineFG;ShutdownOS>')
        # time.sleep(2)
        

    def test_validates_parallel_calls_to_function_groups_with_two_FG_fails(self):
        '''
        This test shall verify that ExecutionError is reported via SetState from StateClient.
        '''
       
        # Verify Controller is in InitialMode
        self.assert_trace('Broadcasting <EV_EH_TRIGGER_INITIAL_CONTROLLER_STATE>')
        self.assert_trace('Broadcasting <EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS>')

        # Check Agent_02 is started
        self.assert_trace('<EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_02;start>')

        # Starting manually state_machine_one_shot_agent2_proxy_process process with trigger 2001 and service instance ID for Agent_02.        
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT_A2, args=[self.SMS_AGENT_02_ID_ONE_SHOT,'2001'])
        self.assert_trace('Skeleton RequestState called for instanceID: 64553 with trigger: 2001', start_index = 0)
        self.assert_trace('Processing requests for Agent_02 - S_On - 2001 - S_Off')
        self.assert_trace('Success processing requests for Agent_02 - S_Off - 2001')

        # RequestState S_On for Agent_02 by manually starting state_machine_one_shot_agent2_proxy_process with trigger 2000 and service instance ID for Agent_02
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT_A2, args=[self.SMS_AGENT_02_ID_ONE_SHOT, '2000'])
        self.assert_trace('Skeleton RequestState called for instanceID: 64553 with trigger: 2000')
        self.assert_trace('Processing requests for Agent_02 - S_Off - 2000 - S_On')

        # Trace start and end points set measure period between traces. 
        start_trace_FG1 = 'StateClient->SetState("FG1", "On")'
        start_trace_FG2 = 'StateClient->SetState("FG2", "On")'
        start_trace_FG3 = 'StateClient->SetState("FG3", "On")'
        end_trace_FG1 = 'Setting function group "FG1" to state "On" succeeded.'
        end_trace_FG2 = 'Setting function group "FG2" to state "On" succeeded.'
        end_trace_FG3 = 'Setting function group "FG3" to state "On" succeeded.'
        
        # Testing SWS_SM_00400 and SWS_SM_00609. Request state change in Function Groups FG1, FG2 and FG3 with StateClientAPI.
        self.assert_trace(start_trace_FG1)
        self.assert_trace(start_trace_FG2)
        self.assert_trace(start_trace_FG3)

        # FG1 , FG2 and FG3 start state transition to On state. Manually terminating process_FG1 and process_FG2 before they report 'kRunning'.
        self.assert_trace(end_trace_FG3)
        self.assert_kill_process('process_FG2')
        self.assert_kill_process('process_FG1')

        # Check reaction to ExecutionError report via SetStare from StateClient. SWS_SM_00601
        self.assert_trace('Broadcasting <EV_EH_SET_SM_EXEC_ERROR_EVENT><FG2;231>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_EXEC_ERROR_EVENT><FG1;230>')
        self.assert_trace('Next state is set to: S_Off due to ANY case error.')
        self.assert_trace('ErrorRecoveryOngoing is set on 1 for state machine Agent_02')

        # Reset ErrorRecoveryOngoing flag. SWS_SM_00602
        self.assert_trace('Switching ErrorRecoveryOngoing back to false.')


        # Controller state changed to S_Shutdown.
        self.start_app(binary_test.ExampleApp.SMS_MOCK_ONESHOT, args=[self.SMS_CONTROLLER_ID_ONE_SHOT,'107'])
        # NOTE: These results are not tested as it is out of scope for this test specification.
        # self.assert_trace('Processing requests for Controller - S_Startup - 107 - S_Shutdown')
        # self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><MachineFG;Shutdown>')
        # self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><MachineFG;ShutdownOS>')
        # time.sleep(2)

        
        
        
if __name__ == "__main__":
    binary_test.run()
