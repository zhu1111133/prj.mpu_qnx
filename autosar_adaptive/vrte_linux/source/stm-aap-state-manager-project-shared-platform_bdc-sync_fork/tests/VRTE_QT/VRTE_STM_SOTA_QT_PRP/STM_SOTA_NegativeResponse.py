#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils

class STM_SOTA_NegativeResponse_QT_PRP(utils.TestCase):
    def test_reject_stop_update_when_no_update_session_is_running(self):
        '''
        Check that STOP_UPDATE without being in an update session is rejected.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StopUpdateSession')
        self.assert_trace('UpdateRequest::StopUpdateSession() rejected')

    def test_reject_prepare_update_when_one_of_the_function_groups_is_unknown(self):
        '''
        Check that PREPARE_UPDATE with an undefined FG is rejected.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "UndefinedTestFG;DefaultFG" > {self.np_base}/PrepareUpdate')
        self.assert_trace('UpdateRequest::PrepareUpdate() result = 7')

    def test_reject_verify_update_when_one_of_the_function_groups_is_unknown(self):
        '''
        Check that VERIFY_UPDATE with an undefined FG is rejected.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "UndefinedTestFG" > {self.np_base}/VerifyUpdate')
        self.assert_trace('UpdateRequest::VerifyUpdate() result = 6')

    def test_reject_prepare_rollback_when_one_of_the_function_groups_is_unknown(self):
        '''
        Check that PREPARE_ROLLBACK with an undefined FG is rejected.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "UndefinedTestFG;DefaultFG" > {self.np_base}/PrepareRollback')
        self.assert_trace('UpdateRequest::PrepareRollback() result = 8')

    def test_reject_prepare_update_when_one_of_the_function_groups_is_machinefg(self):
        '''
        Check that PREPARE_UPDATE with MachineFG is rejected.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "MachineFG;DefaultFG" > {self.np_base}/PrepareUpdate')
        self.assert_trace('UpdateRequest::PrepareUpdate() result = 5')

    def test_reject_prepare_update_when_one_of_the_function_groups_is_platformfg(self):
        '''
        Check that PREPARE_UPDATE with PlatformFG is rejected.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "PlatformFG;DefaultFG" > {self.np_base}/PrepareUpdate')
        self.assert_trace('UpdateRequest::PrepareUpdate() result = 5')

    def test_reject_verify_update_when_one_of_the_function_groups_is_machinefg(self):
        '''
        Check that VERIFY_UPDATE with MachineFG is rejected.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "MachineFG;DefaultFG" > {self.np_base}/VerifyUpdate')
        self.assert_trace('UpdateRequest::VerifyUpdate() result = 5')

    def test_reject_verify_update_when_one_of_the_function_groups_is_platformfg(self):
        '''
        Check that VERIFY_UPDATE with PlatformFG is rejected.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "PlatformFG;DefaultFG" > {self.np_base}/VerifyUpdate')
        self.assert_trace('UpdateRequest::VerifyUpdate() result = 5')

    def test_reject_rollback_update_when_one_of_the_function_groups_is_machinefg(self):
        '''
        Check that PREPARE_ROLLBACK with MachineFG is rejected.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "MachineFG;DefaultFG" > {self.np_base}/PrepareRollback')
        self.assert_trace('UpdateRequest::PrepareRollback() result = 5')

    def test_reject_rollback_update_when_one_of_the_function_groups_is_platformfg(self):
        '''
        Check that PREPARE_ROLLBACK with PlatformFG is rejected.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        self.assert_execute(f'echo "PlatformFG;DefaultFG" > {self.np_base}/PrepareRollback')
        self.assert_trace('UpdateRequest::PrepareRollback() result = 5')

if __name__ == "__main__":
    utils.run()
