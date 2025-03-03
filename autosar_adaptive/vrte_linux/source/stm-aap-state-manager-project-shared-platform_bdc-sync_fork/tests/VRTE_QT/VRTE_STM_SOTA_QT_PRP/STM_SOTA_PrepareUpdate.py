#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils

class STM_SOTA_PrepareUpdate_QT_PRP(utils.TestCase):
    def test_unload_defaultfg_ext_if_plugin_when_prepare_update_is_called(self):
        '''
        Check that PREPARE_UPDATE with a known function group succeeds and unloads the corresponding interface plugin.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('OSM UPDATE state entry')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "DefaultFG" > {self.np_base}/PrepareUpdate')
        self.assert_trace('UpdateRequest::PrepareUpdate(DefaultFG) received')
        self.assert_trace('dlclose("/opt/vrte/stm-project/lib/librb-sm-plugin-if-fg-defaultfg.so")')
        self.assert_trace('UpdateRequest::PrepareUpdate() result = 0')

    def test_unload_already_off_defaultfg_ext_if_plugin_when_prepare_update_is_called(self):
        '''
        Check that PREPARE_UPDATE for an already stopped function group succeeds.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)
        self.start_app(utils.ExampleApp.EXAMPLE_APP)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        # Sending DefaultFG to Off
        self.assert_execute(f'echo "Off" > {self.np_base}/defaultfg_state')
        self.assert_trace('Setting function group "DefaultFG" to state "Off" succeeded')

        self.assert_execute(f'echo "DefaultFG" > {self.np_base}/PrepareUpdate')
        self.assert_trace('Interface destroyed and plugin unloaded for FG : "defaultfg"')

if __name__ == "__main__":
    utils.run()
