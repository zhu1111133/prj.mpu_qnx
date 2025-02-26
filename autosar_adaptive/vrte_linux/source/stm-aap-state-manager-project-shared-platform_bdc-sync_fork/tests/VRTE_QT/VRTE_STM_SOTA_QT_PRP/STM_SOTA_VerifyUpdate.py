#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils

class STM_SOTA_VerifyUpdate_QT_PRP(utils.TestCase):
    def test_verify_update_successfull_after_start_update_session_and_prepare_update(self):
        '''
        Check that VERIFY_UPDATE is successfull after calling START_UPDATE and PREPARE_UPDATE.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "DefaultFG" > {self.np_base}/PrepareUpdate')
        self.assert_trace('Interface destroyed and plugin unloaded for FG : "defaultfg"')
        self.assert_trace('UpdateRequest::PrepareUpdate() result = 0')

        self.assert_execute(f'echo "DefaultFG" > {self.np_base}/VerifyUpdate')
        self.assert_trace('Reload data from ECUCFG successfully.')
        self.assert_trace('Plugin loaded (path: "/opt/vrte/stm-project/lib/librb-sm-plugin-fgm-defaultfg.so", name: "librb-sm-plugin-fgm-defaultfg.so")')
        self.assert_trace('Starting event processing thread for "IF_DefaultFG"')
        self.assert_trace('New and updated interfaces loaded and started, proceed to load FG FSMs')
        self.assert_trace('Create function group: "DefaultFG"')
        self.assert_trace('FG "DefaultFG" successfully changed to "Verify"')
        self.assert_trace('Wrote "DefaultFG" to "FG_list_VerifyUpdate"')
        self.assert_trace('UpdateRequest::VerifyUpdate() result = 0')

    def test_verify_update_fails_without_preceeding_prepare_update(self):
        '''
        Check that VERIFY_UPDATE session without a previous PREPARE_UPDATE does not lead to a crash of rb-stm.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "DefaultFG" > {self.np_base}/VerifyUpdate')
        self.assert_trace('UpdateRequest::VerifyUpdate() result = 6')

        self.assert_process('rb-stm')

    def test_verify_update_fails_with_unknown_function_group(self):
        '''
        Check that VERIFY_UPDATE session an unknown FG fails.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "UndefinedTestFG" > {self.np_base}/VerifyUpdate')
        self.assert_trace('New ara::com interfaces couldn\'t be loaded or run, VERIFY UPDATE failed.')
        self.assert_trace('UpdateRequest::VerifyUpdate() result = 6')

if __name__ == "__main__":
    utils.run()
