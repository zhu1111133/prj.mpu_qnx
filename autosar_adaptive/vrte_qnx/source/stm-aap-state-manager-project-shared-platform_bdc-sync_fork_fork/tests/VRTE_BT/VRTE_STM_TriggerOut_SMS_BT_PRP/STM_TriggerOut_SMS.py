#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "DENSO Corporation, 2023"

from pathlib import Path
import sys
import pytest
import time

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from stm_test_tools import binary_test

class STM_Trigger_Out_SMS(binary_test.TestCase):
    def test_validates_that_triggerout_proxy_app_gets_current_state_of_Controller_sm(self):
        '''
        Check if Controller proxy is notified when SM state changes and gets the current state when needed
        '''
        self.assert_trace('OfferService successful for 64556')
        self.start_app(binary_test.ExampleApp.TRIGOUTPROXY_CONTR, args=["triggerOut_controller_proxy_exe/RootSwComponentPrototype_tgout_controller_proxy/SwComponentPrototype_TOSM/RP_TriggerOut_Controller_StateMachine"])
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_CONTR, args=["state_machine_controller_proxy_exe/RootSwComponentPrototype_controller_proxy/SwComponentPrototype_SMM/RP_SMS_Controller"])
        self.assert_execute(f'echo "1" > {self.np_base}/GetTriggerOutSMState')
        self.assert_trace('Get current SM state: S_Startup, inTransition: false')
        self.assert_execute(f'echo "111" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 111')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Controller;111>')
        self.assert_trace('Next state is set to: S_AgentStopWaitStart')
        self.assert_trace('Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Controller;kInTransition>')
        self.assert_trace('Callback of current state of SM: S_Startup, inTransition: true')
        self.assert_execute(f'echo "1" > {self.np_base}/GetTriggerOutSMState')
        self.assert_trace('Get current SM state: S_Startup, inTransition: true')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_SUCCESS><Controller;111>')
        self.assert_trace('Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Controller;S_AgentStopWaitStart>')
        self.assert_trace('RequestState response from SMM is 0')
        self.assert_trace('Callback of current state of SM: S_AgentStopWaitStart, inTransition: false')
        self.assert_execute(f'echo "1" > {self.np_base}/GetTriggerOutSMState')
        self.assert_trace('Get current SM state: S_AgentStopWaitStart, inTransition: false')
    
    def test_validates_that_SMs_are_correctly_notified(self):
        '''
        Check if Controller and Agents are correctly initialized at startup and corectly notified when started or stoped
        '''
        self.assert_trace('Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_01;S_On>')
        self.assert_trace('Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_02;S_On>')
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Controller;S_Startup>')

        self.start_app(binary_test.ExampleApp.SMS_MOCK_CONTR, args=["state_machine_controller_proxy_exe/RootSwComponentPrototype_controller_proxy/SwComponentPrototype_SMM/RP_SMS_Controller"])
        self.assert_execute(f'echo "100" > {self.np_base}/RequestState')
        self.assert_trace('Processing requests for Controller - S_Startup - 100 - S_Agents_Off')
        self.assert_trace('Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_01;S_Off>')
        self.assert_trace('Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_02;S_Off>')
        self.assert_trace('Success processing requests for Controller - S_Agents_Off - 100')
        self.assert_trace('RequestState response from SMM is 0')

        #Check Agent_01 TriggerOut
        self.start_app(binary_test.ExampleApp.TRIGGEROUT_ONESHOT_A1, args=["triggerOut_one_shot_agent1_proxy_exe/RootSwComponentPrototype_tgout_one_shot_agent1_proxy/SwComponentPrototype_TOSM/RP_TriggerOut_Agent_01_StateMachine"])
        self.assert_trace('Get current SM state: S_Off, inTransition: false')

        #Check Agent_02 TriggerOut
        self.start_app(binary_test.ExampleApp.TRIGGEROUT_ONESHOT_A2, args=["triggerOut_one_shot_agent2_proxy_exe/RootSwComponentPrototype_tgout_one_shot_agent2_proxy/SwComponentPrototype_TOSM/RP_TriggerOut_Agent_02_StateMachine"])
        self.assert_trace('Get current SM state: S_Off, inTransition: false')

        # Check Controller TriggerOut
        self.start_app(binary_test.ExampleApp.TRIGGEROUT_ONESHOT, args=["triggerOut_one_shot_proxy_exe/RootSwComponentPrototype_tgout_one_shot_proxy/SwComponentPrototype_TOSM/RP_TriggerOut_Controller_StateMachine"])
        self.assert_trace('Get current SM state: S_Agents_Off, inTransition: false')

    def test_validates_that_triggerout_proxy_app_gets_current_state_of_Agent02_sm(self):
        '''
        Check if Agent_02 proxy is notified when SM state changes and gets the current state when needed
        '''
        self.assert_trace('OfferService successful for 64558')
        self.start_app(binary_test.ExampleApp.TRIGOUTPROXY_A2, args=["triggerOut_agent_02_proxy_exe/RootSwComponentPrototype_tgout_agent_02_proxy/SwComponentPrototype_TOSM/RP_TriggerOut_Agent_02_StateMachine"])
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><FG1;On>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><FG2;On>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><FG3;On>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_A2, args=["state_machine_agent_02_proxy_exe/RootSwComponentPrototype_agent_02_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_02"])
        self.assert_execute(f'echo "2004" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64553 with trigger: 2004')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Agent_02;2004>')
        self.assert_trace('Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_02;kInTransition>')
        self.assert_trace('Callback of current state of SM: S_On, inTransition: true')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_SUCCESS><Agent_02;2004>')
        self.assert_trace('Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_02;FG1_Off>')
        self.assert_trace('Callback of current state of SM: FG1_Off, inTransition: false')
        self.assert_execute(f'echo "1" > {self.np_base}/GetTriggerOutSMState')
        self.assert_trace('Get current SM state: FG1_Off, inTransition: false')
        self.assert_execute(f'echo "2004" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64553 with trigger: 2004')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Agent_02;2004>')
        self.assert_trace('Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_02;kInTransition>')
        self.assert_trace('Callback of current state of SM: FG1_Off, inTransition: true')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_SUCCESS><Agent_02;2004>')
        self.assert_trace('Broadcasting <EV_EH_SM_STATE_NOTIFICATION><Agent_02;FG1_On')
        self.assert_trace('Callback of current state of SM: FG1_On, inTransition: false')
        self.assert_execute(f'echo "1" > {self.np_base}/GetTriggerOutSMState')
        self.assert_trace('Get current SM state: FG1_On, inTransition: false')

if __name__ == "__main__":
    binary_test.run()