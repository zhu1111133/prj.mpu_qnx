#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "DENSO Corporation, 2023"

from pathlib import Path
import sys

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from stm_test_tools import binary_test

class STM_State_Machine_Manager_Error_Recovery_BT(binary_test.TestCase):
    def test_validates_that_state_machine_manager_handles_errors(self):
        '''
        Check if STM state machine manager receives errors from PHM/EXM and handles them
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.PHMRECOVERY_MOCK, args=['/RB/VRTE/Mode_Declaration_Groups/DefaultFG','9'])
        self.assert_trace('Broadcasting <EV_EH_SET_SM_EXEC_ERROR_EVENT><DefaultFG;9>')
        self.assert_trace('The DefaultFG function group is configured within Agent_01 state machine.')
        self.assert_trace('Next state is set to: S_Off due to error.')
        self.assert_trace('ErrorRecoveryOngoing is set on 1 for state machine Agent_01')
        self.assert_trace('Processing requests for Agent_01 - S_On - 9 - S_Off')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><DefaultFG;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><PlatformFG;Off>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><DefaultFG;Off>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><PlatformFG;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS><DefaultFG;9>')
        self.assert_trace('Switching ErrorRecoveryOngoing back to false.')

    def test_validates_that_state_machine_manager_handles_errors_for_any_case(self):
        '''
        Check if STM state machine manager receives errors from PHM/EXM and handles them
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.PHMRECOVERY_MOCK, args=['/RB/VRTE/Mode_Declaration_Groups/DefaultFG','2'])
        self.assert_trace('Broadcasting <EV_EH_SET_SM_EXEC_ERROR_EVENT><DefaultFG;2>')
        self.assert_trace('The DefaultFG function group is configured within Agent_01 state machine.')
        self.assert_trace('Next state is set to: S_Off due to ANY case error.')
        self.assert_trace('ErrorRecoveryOngoing is set on 1 for state machine Agent_01')
        self.assert_trace('Processing requests for Agent_01 - S_On - 2 - S_Off')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><DefaultFG;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><PlatformFG;Off>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><DefaultFG;Off>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><PlatformFG;Off>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS><DefaultFG;2>')
        self.assert_trace('Switching ErrorRecoveryOngoing back to false.')

    def test_validates_that_state_machine_manager_handles_errors_from_request(self):
        '''
        Check if STM state machine manager receives errors from EXM and handles them
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_A2, args=["state_machine_agent_02_proxy_exe/RootSwComponentPrototype_agent_02_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_02"])
        self.assert_execute(f'echo "2004" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64553 with trigger: 2004')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Agent_02;2004>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;Off>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;Off>')

        self.assert_execute('rm -rf /opt/vrte/share/test/stm-app-example-apps/bin/process_FG1')

        self.assert_execute(f'echo "2004" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64553 with trigger: 2004')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Agent_02;2004>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_FAIL><FG1;On>')
        self.assert_trace("Broadcasting <EV_EH_SET_SM_STATE_TRANSITION_FAILED><Agent_02;2004>")
        self.assert_trace("Broadcasting <EV_EH_SET_SM_EXEC_ERROR_EVENT><FG1;230>")
        self.assert_trace("Broadcasting <EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS><FG1;230>")
        self.assert_trace('Switching ErrorRecoveryOngoing back to false.')
        # testing SWS_SM_00650. SWS_SM_91010 kTransitionFailed = 13
        self.assert_trace('RequestState response from SMM is 13')
        self.assert_trace('RequestState(2004) returned: 13')

    def test_validates_that_state_machine_manager_handles_new_requests_during_error_recovery(self):
        '''
        Check if STM state machine manager receives errors from EXM and handles them
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_A2, args=["state_machine_agent_02_proxy_exe/RootSwComponentPrototype_agent_02_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_02"])
        self.assert_execute(f'echo "2004" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64553 with trigger: 2004')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Agent_02;2004>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;Off>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;Off>')

        self.assert_execute('rm -rf /opt/vrte/share/test/stm-app-example-apps/bin/process_FG1')

        self.assert_execute(f'echo "2005" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64553 with trigger: 2005')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Agent_02;2005>')
        self.assert_trace('<EV_FGM_SET_FG_STATE_FAIL><FG1;On>')
        self.assert_trace("Broadcasting <EV_EH_SET_SM_STATE_TRANSITION_FAILED><Agent_02;2005>")
        self.assert_trace("Broadcasting <EV_EH_SET_SM_STATE_RECOVERY_TRANSITION_ONGOING><Agent_02;2005>")
        self.assert_trace("Broadcasting <EV_EH_SET_SM_EXEC_ERROR_EVENT><FG1;230>")
        self.assert_trace("Broadcasting <EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS><FG1;230>")
        self.assert_trace('Switching ErrorRecoveryOngoing back to false.')
        self.assert_trace('RequestState response from SMM is 13')
        self.assert_trace('RequestState(2005) returned: 13')
        self.assert_trace('RequestState response from SMM is 12')
        self.assert_trace('RequestState(2005) returned: 12')



if __name__ == "__main__":
    binary_test.run()
