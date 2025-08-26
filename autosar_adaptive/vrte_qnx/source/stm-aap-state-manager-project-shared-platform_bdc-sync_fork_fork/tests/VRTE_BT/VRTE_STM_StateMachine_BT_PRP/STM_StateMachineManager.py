#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "DENSO Corporation, 2023"

from pathlib import Path
import sys
import pytest

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from stm_test_tools import binary_test

class STM_State_Machine_Manager_BT(binary_test.TestCase):

    def test_stop_start_same_agent_in_same_actionitemlist(self):
        '''
        Checks if the behavior of the start/stop of the same agent in same ActionItemList is correct.
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_CONTR, args=["state_machine_controller_proxy_exe/RootSwComponentPrototype_controller_proxy/SwComponentPrototype_SMM/RP_SMS_Controller"])
        self.assert_execute(f'echo "109" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 109')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Controller;109>')
        self.assert_trace('Next state is set to: S_AgentStopStart')
        # SWS_SM_00651
        self.assert_trace('Agent Agent_01 to be stopped with FinalState S_Agents_Off')
        self.assert_trace('Agent Agent_02 to be stopped with FinalState S_Agents_Off')

        ## At this point both agents are started from the S_Startup state.
        ## Both agents are turned off sequentially with SYNCs
        self.assert_trace('Agent_01 isRunning returned true')
        self.assert_trace('Agent_01 set status to false')
        self.assert_trace('Agent_02 isRunning returned true')
        self.assert_trace('Agent_02 set status to false')

        self.assert_trace('<EV_EH_SET_SM_SERVICE_INSTANCE><Agent_01;stop>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><DefaultFG;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><PlatformFG;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_01;stop>')
        self.assert_trace('SYNC waiting or there are no other requests to process.')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><DefaultFG;Off>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><PlatformFG;Off>')
        self.assert_trace('Remove SYNC in state S_Startup')

        self.assert_trace('<EV_EH_SET_SM_SERVICE_INSTANCE><Agent_02;stop>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG2;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG3;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_01;stop>')
        self.assert_trace('SYNC waiting or there are no other requests to process.')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><FG1;Off>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><FG2;Off>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><FG3;Off>')
        self.assert_trace('Remove SYNC in state S_Startup')

        ## Restart both agents
        self.assert_trace('Agent_02 isRunning returned false')
        self.assert_trace('Agent_02 set status to true')
        self.assert_trace('Agent_02 isRunning returned false')
        self.assert_trace('Agent_02 set status to true')

        self.assert_trace('<EV_EH_SET_SM_SERVICE_INSTANCE><Agent_01;start>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><DefaultFG;On>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><PlatformFG;On>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_01;start>')
        self.assert_trace('SYNC waiting or there are no other requests to process.')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><DefaultFG;On>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><PlatformFG;On>')
        self.assert_trace('Remove SYNC in state S_Startup')

        self.assert_trace('<EV_EH_SET_SM_SERVICE_INSTANCE><Agent_02;start>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;On>(')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG2;On>(')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG3;On>(')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_02;start>')
        self.assert_trace('SYNC waiting or there are no other requests to process.')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><FG1;On>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><FG2;On>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><FG3;On>')
        self.assert_trace('Remove SYNC in state S_Startup')

        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_SUCCESS><Controller;109>')
        self.assert_trace('RequestState response from SMM is 0')
        self.assert_trace('RequestState(109) returned: 0')

    def test_validates_sync_bug(self):
        '''
        Checks if the behavior of the implemented SYNC is correct.
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_CONTR, args=["state_machine_controller_proxy_exe/RootSwComponentPrototype_controller_proxy/SwComponentPrototype_SMM/RP_SMS_Controller"])
        self.assert_execute(f'echo "108" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 108')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Controller;108>')
        self.assert_trace('Next state is set to: S_SyncBug')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_SUCCESS><Controller;108>')
        self.assert_trace('RequestState response from SMM is 0')
        self.assert_trace('RequestState(108) returned: 0')

    def test_validates_that_state_machine_manager_receives_requests_from_proxy(self):
        '''
        Check if STM state machine manager receives transition requests from state machine service proxy, starts/stops agents and triggers function group state changes, tests error codes
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_CONTR, args=["state_machine_controller_proxy_exe/RootSwComponentPrototype_controller_proxy/SwComponentPrototype_SMM/RP_SMS_Controller"])
        self.assert_execute(f'echo "12345" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 12345')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Controller;12345>')
        self.assert_trace('Trigger "12345" is not configured in the lookup table of "Controller"!')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_INVALID_VALUE><Controller;12345>')
        self.assert_trace('RequestState response from SMM is 10')
        self.assert_trace('RequestState(12345) returned: 10')

        ## At this point both agents are started from the S_Startup state. We're going to a state with both agents stopped to test functionalities.
        self.assert_execute(f'echo "100" > {self.np_base}/RequestState')

        self.assert_execute(f'echo "101" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 101')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Controller;101>')
        self.assert_trace('Next state is set to: S_Full')
        self.assert_trace('Processing requests for Controller - S_Agents_Off - 101 - S_Full')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;On>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG2;On>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG3;On>')
        self.assert_trace('<EV_EH_SET_SM_SERVICE_INSTANCE><Agent_02;start>')
        self.assert_trace('Starting service for StateMachineService interface with Instance ID 64553')
        self.assert_trace('OfferService successful for 64553')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_02;start>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;On>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG2;On>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG3;On>')
        self.assert_trace('Received transition response to "FG1;On" request')
        self.assert_trace('Received transition response to "FG2;On" request')
        self.assert_trace('Received transition response to "FG3;On" request')
        self.assert_trace('Success processing requests for Controller - S_Full - 101')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_SUCCESS><Controller;101>')
        self.assert_trace('RequestState response from SMM is 0')
        self.assert_trace('RequestState(101) returned: 0')
        self.assert_execute(f'echo "101" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 101')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Controller;101>')
        self.assert_trace('"S_Full" is not the expected current state for trigger "101" of "Controller"!')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_TRANSITION_NOT_ALLOWED><Controller;101>')
        self.assert_trace('RequestState response from SMM is 11')
        self.assert_trace('RequestState(101) returned: 11')
        self.assert_execute(f'echo "100" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 100')
        self.assert_trace('Next state is set to: S_Agents_Off')
        self.assert_trace('Processing requests for Controller - S_Full - 100 - S_Agents_Off')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><DefaultFG;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><PlatformFG;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Agent_01;stop>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_01;stop>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><DefaultFG;Off>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><PlatformFG;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG2;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG3;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Agent_02;stop>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_02;stop>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;Off>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG2;Off>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG3;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_SUCCESS><Controller;100>')
        self.assert_trace('RequestState response from SMM is 0')
        self.assert_trace('RequestState(100) returned: 0')

    def test_validates_that_state_machine_manager_cancels_ongoing_request(self):
        '''
        Check if STM state machine manager receives transition requests from state machine service proxy, starts/stops agents and triggers function group state changes, tests error codes
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_CONTR, args=["state_machine_controller_proxy_exe/RootSwComponentPrototype_controller_proxy/SwComponentPrototype_SMM/RP_SMS_Controller", "7"])
        self.assert_execute(f'echo "106" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 106')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Controller;106>')
        self.assert_trace('The request is getting canceled. Sending the event...')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_CANCELED><Controller;106>')
        self.assert_trace('RequestState response from SMM is 14')
        self.assert_trace('RequestState(106) returned: 14')
        self.assert_trace('Next state is set to: S_RequestCanceled')
        self.assert_trace('Processing requests for Controller - S_Startup - 106 - S_RequestCanceled')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_SUCCESS><Controller;106>')
        self.assert_trace('RequestState response from SMM is 0')
        self.assert_trace('RequestState(106) returned: 0')

    def test_validates_start_stop_offer_state_machine_instances(self):
        '''
        Check if STM offers all configured ara::com services whenever has finished processing StartStateMachine
        '''
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Agent_01;start>')
        self.assert_trace('Starting service for StateMachineService interface with Instance ID 64554')
        self.assert_trace('OfferService successful for 64554')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Agent_02;start>')
        self.assert_trace('Starting service for StateMachineService interface with Instance ID 64553')
        self.assert_trace('OfferService successful for 64553')
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.assert_trace('Starting service for StateMachineService interface with Instance ID 64555')
        self.assert_trace('OfferService successful for 64555')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_CONTR, args=["state_machine_controller_proxy_exe/RootSwComponentPrototype_controller_proxy/SwComponentPrototype_SMM/RP_SMS_Controller"])
        self.assert_execute(f'echo "100" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 100')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><DefaultFG;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><PlatformFG;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Agent_01;stop>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_01;stop>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><DefaultFG;Off>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><PlatformFG;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG2;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG3;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Agent_02;stop>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_02;stop>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;Off>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG2;Off>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG3;Off>')

    def test_validates_agent_start_with_a_parameter(self):
        '''
        Check if an agent can be started with a parameter, that agent is started in state provided through parameter and if agent is already running, then shall transition to the
        state, which is provided as parameter
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_CONTR, args=["state_machine_controller_proxy_exe/RootSwComponentPrototype_controller_proxy/SwComponentPrototype_SMM/RP_SMS_Controller"])
        self.assert_execute(f'echo "100" > {self.np_base}/RequestState')
        self.assert_trace('Processing requests for Controller - S_Startup - 100 - S_Agents_Off')
        self.assert_execute(f'echo "104" > {self.np_base}/RequestState')

        self.assert_trace('Processing requests for Controller - S_Agents_Off - 104 - S_AgentHasParameter')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;On>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG2;On>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG3;On>')
        self.assert_trace('<EV_EH_SET_SM_SERVICE_INSTANCE><Agent_02;start>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_02;start>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;On>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG2;On>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG3;On>')
        self.assert_trace('Received transition response to "FG1;On" request')
        self.assert_trace('Received transition response to "FG2;On" request')
        self.assert_trace('Received transition response to "FG3;On" request')

        self.assert_execute(f'echo "105" > {self.np_base}/RequestState')
        self.assert_trace('Processing requests for Controller - S_AgentHasParameter - 105 - S_AgentRunningHasParameterCalibrate')

        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;Calibrate>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG2;Calibrate>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG3;Calibrate>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;Calibrate>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG2;Calibrate>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG3;Calibrate>')
        self.assert_trace('Received transition response to "FG1;Calibrate" request')
        self.assert_trace('Received transition response to "FG2;Calibrate" request')
        self.assert_trace('Received transition response to "FG3;Calibrate" request')

    def test_validates_agent_start_without_parameter(self):
        '''
        Check if an agent can be started without a parameter, that agent is started in the configured initial mode and if agent is already running, the processing action will be skipped.
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_CONTR, args=["state_machine_controller_proxy_exe/RootSwComponentPrototype_controller_proxy/SwComponentPrototype_SMM/RP_SMS_Controller"])
        self.assert_execute(f'echo "100" > {self.np_base}/RequestState')
        self.assert_trace('Processing requests for Controller - S_Startup - 100 - S_Agents_Off')
        self.assert_execute(f'echo "102" > {self.np_base}/RequestState')
        self.assert_trace('Processing requests for Controller - S_Agents_Off - 102 - S_AgentNoParameter')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;On>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG2;On>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG3;On>')
        self.assert_trace('<EV_EH_SET_SM_SERVICE_INSTANCE><Agent_02;start>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS><Agent_02;start>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;On>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG2;On>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG3;On>')
        self.assert_trace('Received transition response to "FG1;On" request')
        self.assert_trace('Received transition response to "FG2;On" request')
        self.assert_trace('Received transition response to "FG3;On" request')

        self.assert_execute(f'echo "103" > {self.np_base}/RequestState')
        self.assert_trace('Processing requests for Controller - S_AgentNoParameter - 103 - S_AgentRunningNoParameter')
        self.assert_trace('Agent Agent_02 already running, nothing to do!')

    def test_validates_that_stm_is_parsing_all_elements_from_the_state_machine_configuration(self):
        '''
        Check if STM is parsing successfully at startup all the state machine elements configured at ARXML level.
        '''
        self.assert_trace('Number of state machines: 3')
        self.assert_trace('Number of action item lists: 25')
        self.assert_trace('StateMachine (name: Agent_01, service Instance mapped: /RB/VRTE/ServiceInstanceToPortPrototypeMappings/Agent_01_Skel_PP_Agent_01, lookup-table size: 7, state-definition count: 3, initial mode: S_On, final mode: S_Off, type: Agent, prepare-update: S_Off, prepare-rollback: S_Off)', start_index=0)
        self.assert_trace('StateMachine (name: Agent_02, service Instance mapped: /RB/VRTE/ServiceInstanceToPortPrototypeMappings/Agent_02_Skel_PP_Agent_02, lookup-table size: 10, state-definition count: 5, initial mode: S_On, final mode: S_Off, type: Agent, prepare-update: S_Off, prepare-rollback: S_Off)', start_index=0)
        self.assert_trace('StateMachine (name: Controller, service Instance mapped: /RB/VRTE/ServiceInstanceToPortPrototypeMappings/Controller_Skel_PP_Controller, lookup-table size: 25, state-definition count: 17, initial mode: S_Startup, final mode: S_Agents_Off, type: Controller, prepare-update: S_Full, prepare-rollback: S_Full)', start_index=0)
        self.assert_trace('ActionItem: (ActionItemList_0, state: Agent_01/S_Off, num references: 2)')
        self.assert_trace('ActionItem: (ActionItemList_1, state: Agent_01/S_On, num references: 2)')
        self.assert_trace('ActionItem: (ActionItemList_2, state: Agent_01/S_Calibrate, num references: 3)')
        self.assert_trace('ActionItem: (ActionItemList_3, state: Agent_02/S_Off, num references: 3)')
        self.assert_trace('ActionItem: (ActionItemList_4, state: Agent_02/S_On, num references: 3)')
        self.assert_trace('ActionItem: (ActionItemList_5, state: Agent_02/S_Calibrate, num references: 3)')
        self.assert_trace('ActionItem: (ActionItemList_6, state: Controller/S_Shutdown, num references: 7)')
        self.assert_trace('ActionItem: (ActionItemList_7, state: Controller/S_Startup, num references: 6)')
        self.assert_trace('ActionItem: (ActionItemList_8, state: Controller/S_Full, num references: 6)')
        self.assert_trace('ActionItem: (ActionItemList_9, state: Controller/S_Agents_Off, num references: 6)')
        self.assert_trace('ActionItem: (ActionItemList_10, state: Controller/S_AgentHasParameter, num references: 6)')
        self.assert_trace('ActionItem: (ActionItemList_11, state: Controller/S_AgentRunningHasParameterCalibrate, num references: 6)')
        self.assert_trace('ActionItem: (ActionItemList_12, state: Controller/S_AgentNoParameter, num references: 6)')
        self.assert_trace('ActionItem: (ActionItemList_13, state: Controller/S_AgentRunningNoParameter, num references: 7)')
        self.assert_trace('ActionItem: (ActionItemList_14, state: Controller/S_PN1_On, num references: 5)')
        self.assert_trace('ActionItem: (ActionItemList_15, state: Controller/S_PN1_Off, num references: 6)')
        self.assert_trace('ActionItem: (ActionItemList_16, state: Controller/S_RequestCanceled, num references: 7)')
        self.assert_trace('ActionItem: (ActionItemList_17, state: Agent_02/FG1_Off, num references: 3)')
        self.assert_trace('ActionItem: (ActionItemList_18, state: Agent_02/FG1_On, num references: 3)')
        self.assert_trace('ActionItem: (ActionItemList_19, state: Controller/S_SyncBug, num references: 7)')
        self.assert_trace('ActionItem: (ActionItemList_20, state: Controller/S_AgentStopStart, num references: 12)')
        self.assert_trace('ActionItem: (ActionItemList_21, state: Controller/S_AgentStopWaitStart, num references: 12)')
        self.assert_trace('ActionItem: (ActionItemList_22, state: Controller/S_TimeoutExceeded, num references: 12)')
        self.assert_trace('ActionItem: (ActionItemList_23, state: Controller/S_Agent01_Off, num references: 5)')
        self.assert_trace('ActionItem: (ActionItemList_28, state: Controller/S_Restart, num references: 7)')
        self.assert_trace('Controller state machine is mapped to triggerOut instanceID 64556')
        self.assert_trace('Agent_01 state machine is mapped to triggerOut instanceID 64557')
        self.assert_trace('Agent_02 state machine is mapped to triggerOut instanceID 64558')
        self.assert_trace('Service Instance Specifier: (/RB/VRTE/ServiceInstanceToPortPrototypeMappings/Controller_Skel_PP_Controller, service instance id: 64555, mapped SM: Controller)')
        self.assert_trace('Service Instance Specifier: (/RB/VRTE/ServiceInstanceToPortPrototypeMappings/Agent_01_Skel_PP_Agent_01, service instance id: 64554, mapped SM: Agent_01)')
        self.assert_trace('Service Instance Specifier: (/RB/VRTE/ServiceInstanceToPortPrototypeMappings/Agent_02_Skel_PP_Agent_02, service instance id: 64553, mapped SM: Agent_02)')

    @pytest.mark.glob(configset = 'cfg007')
    def test_smm_pilot_qt(self):

        self.assert_trace('Broadcasting <EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><MachineFG;Startup>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><PlatformFG;On>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><DefaultFG;On>')
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')

    @pytest.mark.glob(configset = 'cfg004')
    def test_validates_network_handle_request(self):
        '''
        Check if STM state machine manager is able to activate/deactivate a network handle
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_A1, args=["state_machine_agent_01_proxy_exe/RootSwComponentPrototype_agent_01_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_01"])
        self.assert_execute(f'echo "1002" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64554 with trigger: 1002')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Agent_01;1002>')
        self.assert_trace('Broadcasting <EV_NM_SET_NMH_STATE><60000;kFullCom>')
        self.assert_trace('Broadcasting <EV_NM_SET_NMH_STATE_SUCCESS><60000;kFullCom>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_SUCCESS><Agent_01;1002>')
        self.assert_trace('RequestState response from SMM is 0')
        self.assert_trace('RequestState(1002) returned: 0')
        self.assert_execute(f'echo "1003" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64554 with trigger: 1003')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Agent_01;1003>')
        self.assert_trace('Broadcasting <EV_NM_SET_NMH_STATE><60000;kNoCom>')
        self.assert_trace('Broadcasting <EV_NM_SET_NMH_STATE_SUCCESS><60000;kNoCom>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_SUCCESS><Agent_01;1003>')
        self.assert_trace('RequestState response from SMM is 0')
        self.assert_trace('RequestState(1003) returned: 0')

    @pytest.mark.glob(configset = 'cfg003')
    def test_validates_network_handle_notification(self):
        '''
        Check if STM state machine manager is able to handle a network handle notification
        '''
        self.assert_trace('stateManagementStateNotification config is empty', is_error_trace=True)
        
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_A1, args=["state_machine_agent_01_proxy_exe/RootSwComponentPrototype_agent_01_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_01"])
        self.assert_execute(f'echo "1001" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64554 with trigger: 1001')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Agent_01;1001>')
        self.assert_trace('Success processing requests for Agent_01 - PlatformFG_On - 1001')
        self.assert_trace('RequestState response from SMM is 0')
        self.assert_trace('RequestState(1001) returned: 0')
        self.assert_trace('Broadcasting <EV_NM_NOTIFY_NMH_STATE><60000;kNoCom>')
        self.assert_trace('setSmState Agent_01 - PlatformFG_Off')
        self.assert_trace('Next state is set to: PlatformFG_Off')
        self.assert_trace('Success processing requests for Agent_01 - PlatformFG_Off - NM_NetworkHandle_PN1/noCom')
        self.assert_execute(f'echo "1002" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64554 with trigger: 1002')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Agent_01;1002>')
        self.assert_trace('Success processing requests for Agent_01 - S_PN1_On - 1002')
        self.assert_trace('Broadcasting <EV_NM_NOTIFY_NMH_STATE><60000;kFullCom>')
        self.assert_trace('setSmState Agent_01 - PlatformFG_On')
        self.assert_trace('Success processing requests for Agent_01 - PlatformFG_On - NM_NetworkHandle_PN1/fullCom')

    def test_validates_sleep_state(self):
        '''
            Tests validates that sleep operation can be canceled and also verifies if sleep is successful
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_CONTR, args=["state_machine_controller_proxy_exe/RootSwComponentPrototype_controller_proxy/SwComponentPrototype_SMM/RP_SMS_Controller", "11"])
        self.assert_execute(f'echo "106" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 106')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Controller;106>')
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 106')
        self.assert_trace('Next state is set to: S_RequestCanceled')
        self.assert_trace('Processing requests for Controller - S_Startup - 106 - S_RequestCanceled')
        self.assert_trace('Timeout started (timeout: 3000 ms, name: "StateMachineSleep_Ref")')
        self.assert_trace('Timeout aborted (name: "StateMachineSleep_Ref")')
        self.assert_trace('The request is getting canceled. Sending the event...')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_CANCELED><Controller;106>')
        self.assert_trace('RequestState response from SMM is 14')
        self.assert_trace('RequestState(106) returned: 14')
        self.assert_trace('Timeout started (timeout: 3000 ms, name: "StateMachineSleep_Ref")')
        self.assert_trace('Timeout thread timed out (name: "StateMachineSleep_Ref")')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_SUCCESS><Controller;106>')
        self.assert_trace('RequestState response from SMM is 0')
        self.assert_trace('RequestState(106) returned: 0')

    def test_validates_timeout_exceeded_internal_recovery(self):
        '''
            Tests validates that sleep operation can be canceled and also verifies if sleep is successful
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_CONTR, args=["state_machine_controller_proxy_exe/RootSwComponentPrototype_controller_proxy/SwComponentPrototype_SMM/RP_SMS_Controller"])
        self.assert_execute(f'echo "112" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64555 with trigger: 112')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Controller;112>')
        self.assert_trace('Next state is set to: S_TimeoutExceeded')
        self.assert_trace('Timeout started (timeout: 1000 ms, name: "StateMachineTimeout_Ref")')
        self.assert_trace('Processing requests for Controller - S_Startup - 112 - S_TimeoutExceeded')
        self.assert_trace('Timeout thread timed out (name: "StateMachineTimeout_Ref")')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE_TRANSITION_FAILED><Controller;112>')
        self.assert_trace('Timeout has exceeded. Going into internal recovery!')
        self.assert_trace('Broadcasting <EV_EH_TIMEOUT_ELAPSED_RECOVERY><Controller;S_Agents_Off>')
        self.assert_trace('Processing requests for Controller - S_Startup - ANY - S_Agents_Off')
        # tests SWS_SM_00650
        self.assert_trace('RequestState response from SMM is 13')
        self.assert_trace('RequestState(112) returned: 13')

if __name__ == "__main__":
    binary_test.run()
