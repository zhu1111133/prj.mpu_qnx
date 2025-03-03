#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils

class STM_SOTA_ResetMachine_QT_PRP(utils.TestCase):
    def test_reset_machine_while_update_is_running(self):
        '''
        Reset machine while update is running.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        # Trigger a start update session
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        # Trigger a machine reset
        self.assert_execute(f'echo "1" > {self.np_base}/ResetMachine')
        self.assert_trace('UpdateRequest::ResetMachine() received')
        self.assert_trace('Setting function group "DefaultFG" to state "Off" succeeded.')
        self.assert_trace('Setting function group "PlatformFG" to state "Off" succeeded.')
        self.assert_trace('Broadcasting <EV_OSM_SHUTDOWN_REACHED>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><MachineFG;RestartOS>')

        self.assert_restart()

        self.assert_trace('Starting up with an already running update session.')
        self.assert_trace('Broadcasting <EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS>')
        self.assert_trace('Broadcasting <EV_OSM_RUN_ENTERED>')
        self.assert_trace('Broadcasting <EV_OSM_RUN_REACHED>')

    def test_reset_machine_consecutively(self):
        '''
        Reset machine consecutively.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        # Trigger a start update session
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        # Trigger a machine reset
        self.assert_execute(f'echo "1" > {self.np_base}/ResetMachine')
        self.assert_trace('UpdateRequest::ResetMachine() received')
        self.assert_restart()

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        # Trigger another machine reset.
        self.assert_execute(f'echo "1" > {self.np_base}/ResetMachine')
        self.assert_trace('UpdateRequest::ResetMachine() received')
        self.assert_restart()

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_OSM_UPDATE_REACHED>')

    def test_reset_machine_before_update_was_started(self):
        '''
        Reset machine before update was started.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        # Trigger a machine reset
        self.assert_execute(f'echo "1" > {self.np_base}/ResetMachine')
        self.assert_trace('UpdateRequest::ResetMachine() result = 5')

    def test_reset_machine_after_update_was_finished(self):
        '''
        Reset machine after update was finished.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        # Trigger a start update session
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        # Trigger stop of update session
        self.assert_execute(f'echo "1" > {self.np_base}/StopUpdateSession')
        self.assert_trace('UpdateRequest::StopUpdateSession() successful')

        # Trigger a machine reset
        self.assert_execute(f'echo "1" > {self.np_base}/ResetMachine')
        self.assert_trace('UpdateRequest::ResetMachine() result = 5')

    def test_reset_machine_after_a_prepare_update(self):
        '''
        Reset machine after prepare update.
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)

        # Trigger a start update session
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')

        # Trigger prepare update
        self.assert_execute(f'echo "DefaultFG" > {self.np_base}/PrepareUpdate')
        self.assert_trace('UpdateRequest::PrepareUpdate() result = 0')

        # Trigger a machine reset
        self.assert_execute(f'echo "1" > {self.np_base}/ResetMachine')
        self.assert_trace('UpdateRequest::ResetMachine() received')
        self.assert_restart()

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')


if __name__ == "__main__":
    utils.run()
