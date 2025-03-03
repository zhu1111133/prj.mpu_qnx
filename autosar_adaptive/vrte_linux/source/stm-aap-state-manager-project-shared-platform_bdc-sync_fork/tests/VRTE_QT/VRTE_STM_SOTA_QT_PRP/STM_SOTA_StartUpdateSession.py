#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils

class STM_SOTA_StartUpdateSession_QT_PRP(utils.TestCase):
    def test_verify_that_stm_will_start_sota_update_session_successfully_when_received_startupdate_request_from_updaterequest_interface(self):
        '''
        Check that an active update session suppresses restart and shutdown requests.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)
        self.start_app(utils.ExampleApp.EXAMPLE_APP)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('Shutdown is prevented')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "Restart" > {self.np_base}/machinestate_state')
        self.assert_trace('setTriggerRestart')

        # THe STM internal timeout currently is 60s.
        self.assert_trace('CTriggerInOutWrapper for MachineFG No response received from FGM. Sending failed notification', timeout=120)
        self.assert_trace('StateMachineState: Notifier received (FGStateinResult: "Restart", FGError: 2)')

        self.assert_execute(f'echo "Shutdown" > {self.np_base}/machinestate_state')
        self.assert_trace('setTriggerShutdown')
        self.assert_trace('CTriggerInOutWrapper for MachineFG No response received from FGM. Sending failed notification', timeout=120)
        self.assert_trace('StateMachineState: Notifier received (FGStateinResult: "Shutdown", FGError: 2)')

    def test_verify_that_stm_will_reject_the_request_when_received_startupdate_request_when_update_session_is_on_going(self):
        '''
        Check that a second START_UPDATE is rejected.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 9')

if __name__ == "__main__":
    utils.run()
