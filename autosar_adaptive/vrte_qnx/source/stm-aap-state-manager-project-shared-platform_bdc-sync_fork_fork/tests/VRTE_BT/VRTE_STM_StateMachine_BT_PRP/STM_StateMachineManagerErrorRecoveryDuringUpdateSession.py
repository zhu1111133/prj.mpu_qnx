#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "DENSO Corporation, 2024"

from pathlib import Path
import sys
import pytest

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from stm_test_tools import binary_test

@pytest.mark.glob(configset = 'cfg006')
class STM_State_Machine_Manager_Error_Recovery_During_Update_Session_BT(binary_test.TestCase):

    def test_error_recovery_skips_for_prepare_update(self):
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')

        # StartUpdateSession
        # ----------------------------------------------------------------------
        self.start_app(binary_test.ExampleApp.UCM_MOCK)

        self.start_app(binary_test.ExampleApp.SMS_MOCK_A2, args=["state_machine_agent_02_proxy_exe/RootSwComponentPrototype_agent_02_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_02"])
        self.assert_execute(f'echo "2004" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64553 with trigger: 2004')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Agent_02;2004>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;Off>')
 
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;Off>')

        self.assert_execute('rm -rf /opt/vrte/share/test/stm-app-example-apps/bin/process_FG1')

        # After update is allowed, the start update request shall succeed
        self.start_app(binary_test.ExampleApp.UPALLOWED_PROXY, args=[""])
        self.assert_execute(f'echo "true" > {self.np_base}/UpdateAllowed')
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0') # STATUS_SUCCESS

        trace_index = self.next_trace_idx

        self.assert_execute(f'echo "FG2;FG3" > {self.np_base}/PrepareUpdate')

        self.assert_trace('<EV_FGM_SET_FG_STATE_FAIL><FG1;On>')

        self.assert_trace('Ignored recovery action for Agent_02 because it is currently in update')
        self.assert_trace('Broadcasting <EV_EH_PREPARE_UPDATE_FAILURE>')
        self.assert_trace('UpdateRequest::PrepareUpdate() result = 7')

    def test_error_recovery_skips_for_verify_update(self):
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')

        # StartUpdateSession
        # ----------------------------------------------------------------------
        self.start_app(binary_test.ExampleApp.UCM_MOCK)

        self.start_app(binary_test.ExampleApp.SMS_MOCK_A2, args=["state_machine_agent_02_proxy_exe/RootSwComponentPrototype_agent_02_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_02"])
        self.assert_execute(f'echo "2004" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64553 with trigger: 2004')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Agent_02;2004>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;Off>')
 
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;Off>')

        self.assert_execute('rm -rf /opt/vrte/share/test/stm-app-example-apps/bin/process_FG1')

        # After update is allowed, the start update request shall succeed
        self.start_app(binary_test.ExampleApp.UPALLOWED_PROXY, args=[""])
        self.assert_execute(f'echo "true" > {self.np_base}/UpdateAllowed')
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0') # STATUS_SUCCESS

        trace_index = self.next_trace_idx

        self.assert_execute(f'echo "FG2;FG3" > {self.np_base}/VerifyUpdate')

        self.assert_trace('<EV_FGM_SET_FG_STATE_FAIL><FG1;On>')

        self.assert_trace('Ignored recovery action for Agent_02 because it is currently in update')
        self.assert_trace('Broadcasting <EV_EH_VERIFY_UPDATE_FAILURE>')
        self.assert_trace('UpdateRequest::VerifyUpdate() result = 6')

    def test_error_recovery_skips_for_prepare_rollback(self):
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')

        # StartUpdateSession
        # ----------------------------------------------------------------------
        self.start_app(binary_test.ExampleApp.UCM_MOCK)

        self.start_app(binary_test.ExampleApp.SMS_MOCK_A2, args=["state_machine_agent_02_proxy_exe/RootSwComponentPrototype_agent_02_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_02"])
        self.assert_execute(f'echo "2004" > {self.np_base}/RequestState')
        self.assert_trace('Skeleton RequestState called for instanceID: 64553 with trigger: 2004')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_STATE><Agent_02;2004>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><FG1;Off>')
 
        self.assert_trace('<EV_FGM_SET_FG_STATE_SUCCESS><FG1;Off>')

        self.assert_execute('rm -rf /opt/vrte/share/test/stm-app-example-apps/bin/process_FG1')

        # After update is allowed, the start update request shall succeed
        self.start_app(binary_test.ExampleApp.UPALLOWED_PROXY, args=[""])
        self.assert_execute(f'echo "true" > {self.np_base}/UpdateAllowed')
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0') # STATUS_SUCCESS

        trace_index = self.next_trace_idx

        self.assert_execute(f'echo "FG2;FG3" > {self.np_base}/PrepareRollback')

        self.assert_trace('<EV_FGM_SET_FG_STATE_FAIL><FG1;On>')

        self.assert_trace('Ignored recovery action for Agent_02 because it is currently in update')
        self.assert_trace('Broadcasting <EV_EH_PREPARE_ROLLBACK_FAILURE>')
        self.assert_trace('UpdateRequest::PrepareRollback() result = 8')


if __name__ == "__main__":
    binary_test.run()