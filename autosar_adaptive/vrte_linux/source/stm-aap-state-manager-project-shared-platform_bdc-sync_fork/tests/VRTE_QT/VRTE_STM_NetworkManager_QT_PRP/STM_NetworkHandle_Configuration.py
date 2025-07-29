#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "DENSO Corporation, 2022"

import utils

class STM_NetworkHandle_Configuration(utils.TestCase):
    def test_verify_networkhandle_informations_and_notify_for_the_changes_trigger_network_handle_change_when_function_group_state_is_changed(self):
        '''
        Trigger Network Handle change when Function Group State is changed, expect fild notifications to be triggered
        '''
        self.assert_trace('StartupFinished Reached')
        self.start_app(utils.ExampleApp.EXAMPLE_APP)

        self.assert_execute(f'echo "Off" > {self.np_base}/defaultfg_state')
        self.assert_trace('Setting function group "DefaultFG" to state "Off" succeeded')

        self.assert_trace('NetworkCurrentState notification for instanceID: [IPC]827409721 arrived...')
        self.assert_trace('NetworkCurrentState notification is kNoCom')

        self.assert_execute(f'echo "On" > {self.np_base}/defaultfg_state')
        self.assert_trace('Setting function group "DefaultFG" to state "On" succeeded')

        self.assert_trace('NetworkCurrentState notification for instanceID: [IPC]827409721 arrived...')
        self.assert_trace('NetworkCurrentState notification is kFullCom')

if __name__ == "__main__":
    utils.run()
