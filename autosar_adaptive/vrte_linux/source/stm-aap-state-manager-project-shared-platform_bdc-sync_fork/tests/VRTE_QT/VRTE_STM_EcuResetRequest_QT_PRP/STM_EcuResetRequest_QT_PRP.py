#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils
class STM_EcuResetRequest_QT_PRP(utils.TestCase):
    def test_reset_request_and_execute_soft(self):
        '''
        Trigger soft reset to ECU
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.ECURESET_MOCK)

        # Trigger SoftReset
        self.assert_execute(f'echo "Soft" > {self.np_base}/ecureset')
        self.assert_trace('RequestReset resetType: 0')
        self.assert_trace('Broadcasting <EV_EH_ECURR_REQUEST>')
        self.assert_trace('ECU Reset Request type : SoftReset')
        self.assert_trace('Broadcasting <EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET>')
        self.assert_trace('Enter DIAGNOSTIC RESET state')
        self.assert_trace('OSM DIAGNOSTIC RESET state entry')
        self.assert_trace('Broadcasting <EV_EH_ECURR_ACCEPTED>')

        # Trace ExampleApp log
        self.assert_trace(f'Read "Soft" from {self.np_base}/ecureset', utils.ExampleApp.ECURESET_MOCK.value.log_app_id, start_index = 0)
        self.assert_trace('ServiceHandlerProxy::process() finished: (data: "", code: 0)', utils.ExampleApp.ECURESET_MOCK.value.log_app_id, start_index = 0)

        # Trigger Execute
        self.assert_execute(f'echo "Execute" > {self.np_base}/ecureset')
        self.assert_trace('Broadcasting <EV_EH_ECURR_EXEC_RESET>')
        self.assert_trace('Requesting reset execution of Reset type : Off')
        self.assert_trace('Broadcasting <EV_EH_ECURR_EXEC_RESET_DONE>')
        self.assert_trace('Exit DIAGNOSTIC RESET state')
        self.assert_trace('OSM RUN state entry')

        # Trace ExampleApp log
        self.assert_trace(f'Read "Execute" from {self.np_base}/ecureset', utils.ExampleApp.ECURESET_MOCK.value.log_app_id, start_index = 0)
        self.assert_trace('ServiceHandlerProxy::process() finished', utils.ExampleApp.ECURESET_MOCK.value.log_app_id, start_index = 0)

    def test_reset_request_and_execute_hard(self):
        '''
        Trigger hard reset to ECU
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.ECURESET_MOCK)

        # Trigger HardResetsoft
        self.assert_execute(f'echo "Hard" > {self.np_base}/ecureset')
        self.assert_trace('RequestReset resetType: 1')
        self.assert_trace('Broadcasting <EV_EH_ECURR_REQUEST>')
        self.assert_trace('ECU Reset Request type : HardReset')
        self.assert_trace('Broadcasting <EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET>')
        self.assert_trace('Enter DIAGNOSTIC RESET state')
        self.assert_trace('OSM DIAGNOSTIC RESET state entry')
        self.assert_trace('Broadcasting <EV_EH_ECURR_ACCEPTED>')

        # Trace ExampleApp log
        self.assert_trace(f'Read "Hard" from {self.np_base}/ecureset', utils.ExampleApp.ECURESET_MOCK.value.log_app_id, start_index = 0)
        self.assert_trace('ServiceHandlerProxy::process() finished: (data: "", code: 0)', utils.ExampleApp.ECURESET_MOCK.value.log_app_id, start_index = 0)

        # Trigger Execute
        self.assert_execute(f'echo "Execute" > {self.np_base}/ecureset')
        self.assert_trace('Broadcasting <EV_EH_ECURR_EXEC_RESET>')
        self.assert_trace('Requesting reset execution of Reset type : Restart')
        self.assert_trace('Exit DIAGNOSTIC RESET state')

        # Trace ExampleApp log
        self.assert_trace(f'Read "Execute" from {self.np_base}/ecureset', utils.ExampleApp.ECURESET_MOCK.value.log_app_id, start_index = 0)
        self.assert_trace('ServiceHandlerProxy::process() finished', utils.ExampleApp.ECURESET_MOCK.value.log_app_id, start_index = 0)

        # Wait for restart
        self.assert_restart()

    def test_reset_request_and_execute_keyoffon(self):
        '''
        Trigger key event to ECU
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.ECURESET_MOCK)

        # Trigger Key event
        self.assert_execute(f'echo "Key" > {self.np_base}/ecureset')
        self.assert_trace('RequestReset resetType: 2')
        self.assert_trace('Broadcasting <EV_EH_ECURR_REQUEST>')
        self.assert_trace('ECU Reset Request type : KeyOffOnReset')
        self.assert_trace('Broadcasting <EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET>')
        self.assert_trace('Enter DIAGNOSTIC RESET state')
        self.assert_trace('OSM DIAGNOSTIC RESET state entry')
        self.assert_trace('Broadcasting <EV_EH_ECURR_ACCEPTED>')

        # Trace ExampleApp log
        self.assert_trace(f'Read "Key" from {self.np_base}/ecureset', utils.ExampleApp.ECURESET_MOCK.value.log_app_id, start_index = 0)
        self.assert_trace('ServiceHandlerProxy::process() finished: (data: "", code: 0)', utils.ExampleApp.ECURESET_MOCK.value.log_app_id, start_index = 0)

        # Trigger Execute
        self.assert_execute(f'echo "Execute" > {self.np_base}/ecureset')
        self.assert_trace('Broadcasting <EV_EH_ECURR_EXEC_RESET>')
        self.assert_trace('Requesting reset execution of Reset type : Restart')
        self.assert_trace('Exit DIAGNOSTIC RESET state')

        # Trace ExampleApp log
        self.assert_trace(f'Read "Execute" from {self.np_base}/ecureset', start_index = 0)
        self.assert_trace('ServiceHandlerProxy::process() finished', start_index = 0)

        # Wait for restart
        self.assert_restart()

    def test_reset_request_and_execute_custom(self):
        '''
        Trigger custom event to ECU an error
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.ECURESET_MOCK)

        # Trigger Custom event
        self.assert_execute(f'echo "Custom" > {self.np_base}/ecureset')
        self.assert_trace('RequestReset resetType: 3')
        self.assert_trace('Broadcasting <EV_EH_ECURR_REQUEST>')
        self.assert_trace('ECU Reset Request type : CustomReset')
        self.assert_trace('Broadcasting <EV_EH_ECURR_REJECTED>')

        # Trace ExampleApp log
        self.assert_trace(f'Read "Custom" from {self.np_base}/ecureset', utils.ExampleApp.ECURESET_MOCK.value.log_app_id, start_index = 0)
        self.assert_trace('ServiceHandlerProxy::process() finished', utils.ExampleApp.ECURESET_MOCK.value.log_app_id, start_index = 0)

if __name__ == "__main__":
    utils.run()
