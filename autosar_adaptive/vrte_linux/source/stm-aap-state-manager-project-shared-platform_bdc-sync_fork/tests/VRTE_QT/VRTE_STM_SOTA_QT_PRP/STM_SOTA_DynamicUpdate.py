#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils

class STM_SOTA_DynamicUpdate_QT_PRP(utils.TestCase):
    def test_Verify_that_Dynamic_SOTA_functionality_is_performed_properly(self):
        '''
        Perform a dynamic update of DefaulFG
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        # Trigger a start update session
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        # PrepareUpdate
        self.assert_execute(f'echo "DefaultFG" > {self.np_base}/PrepareUpdate')
        self.assert_trace('UpdateRequest::PrepareUpdate(DefaultFG) received')
        self.assert_trace('dlclose("/opt/vrte/stm-project/lib/librb-sm-plugin-if-fg-defaultfg.so")')
        self.assert_trace('UpdateRequest::PrepareUpdate() result = 0')

        # VerifyUpdate
        self.assert_execute(f'echo "DefaultFG" > {self.np_base}/VerifyUpdate')
        self.assert_trace('Plugin loaded (path: "/opt/vrte/stm-project/lib/librb-sm-plugin-fgm-defaultfg.so", name: "librb-sm-plugin-fgm-defaultfg.so")')
        self.assert_trace('Starting event processing thread for "IF_DefaultFG"')
        self.assert_trace('New and updated interfaces loaded and started, proceed to load FG FSMs')
        self.assert_trace('Create function group: "DefaultFG"')
        self.assert_trace('FG "DefaultFG" successfully changed to "Verify"')
        self.assert_trace('Wrote "DefaultFG" to "FG_list_VerifyUpdate"')
        self.assert_trace('UpdateRequest::VerifyUpdate() result = 0')

        # StopUpdate
        self.assert_execute(f'echo "1" > {self.np_base}/StopUpdateSession')
        self.assert_trace('UpdateRequest::StopUpdateSession() received')
        self.assert_trace('<EV_OSM_RUN_REACHED>')
        self.assert_trace('FG "DefaultFG" successfully changed to "On"')
        self.assert_trace('Broadcasting <EV_EH_STOP_UPDATE_SUCCESS>')
        self.assert_trace('UpdateRequest::StopUpdateSession() successful')
        self.assert_trace('Successfully updated key "update_session" with value false')
        self.assert_trace('Successfully updated key "FG_list_VerifyUpdate" with value null')

if __name__ == "__main__":
    utils.run()
