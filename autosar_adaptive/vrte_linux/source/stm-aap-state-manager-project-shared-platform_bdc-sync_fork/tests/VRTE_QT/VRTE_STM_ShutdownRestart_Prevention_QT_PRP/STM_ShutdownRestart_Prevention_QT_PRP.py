#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils

class STM_ShutdownRestart_Prevention_QT_PRP(utils.TestCase):
    def test_request_restart_and_shutdown_while_update_session_is_active_and_get_prevention(self):
        '''
        Restart and Shutdown prevention while Update session is active
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.UCM_MOCK)
        self.start_app(utils.ExampleApp.EXAMPLE_APP)

        # Trigger a start update session
        self.assert_execute(f'echo "1" > {self.np_base}/StartUpdateSession')
        self.assert_trace('Enter UPDATE state')
        self.assert_trace('Shutdown is prevented')
        self.assert_trace('OSM UPDATE state entry')
        self.assert_trace('UpdateRequest::RequestUpdateSession() result = 0')
        # Trigger a restart request
        self.assert_execute(f'echo "Restart" > {self.np_base}/machinestate_state')
        self.assert_trace('setTriggerRestart')
        self.assert_trace('CTriggerInOutWrapper for MachineFG No response received from FGM. Sending failed notification', timeout=120)
        self.assert_trace(f'Read "Restart" from {self.np_base}/machinestate_state', start_index=0)
        self.assert_trace('StateMachineState: Notifier received (FGStateinResult: "Restart", FGError: 2)', start_index=0)
        # Trigger a shutdown request
        self.assert_execute(f'echo "Shutdown" > {self.np_base}/machinestate_state')
        self.assert_trace('setTriggerShutdown')
        self.assert_trace('CTriggerInOutWrapper for MachineFG No response received from FGM. Sending failed notification', timeout=120)
        self.assert_trace(f'Read "Shutdown" from {self.np_base}/machinestate_state', start_index=0)
        self.assert_trace('StateMachineState: Notifier received (FGStateinResult: "Shutdown", FGError: 2)', start_index=0)

        self.assert_trace_not_received('PONR = TRUE')
        self.assert_trace_not_received('OSM SHUTDOWN state entry')

    def test_request_restart_and_shutdown_while_diagnostic_session_is_active_and_get_prevention(self):
        '''
        Shutdown and Restart prevention while Diagnostic is active
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.DIAG_MOCK, args=["Active"])
        self.start_app(utils.ExampleApp.EXAMPLE_APP)

        # Start Diagnostic Session
        self.assert_trace('DIAG ActivityStatus ACTIVE')
        self.assert_trace('Diagnostic is activated')

        # Trigger a restart requestt
        self.assert_execute(f'echo "Restart" > {self.np_base}/machinestate_state')
        self.assert_trace('setTriggerRestart')
        self.assert_trace('CTriggerInOutWrapper for MachineFG No response received from FGM. Sending failed notification', timeout=120)
        self.assert_trace(f'Read "Restart" from {self.np_base}/machinestate_state', start_index=0)
        self.assert_trace('StateMachineState: Notifier received (FGStateinResult: "Restart", FGError: 2)', start_index=0)
        # Trigger a shutdown request
        self.assert_execute(f'echo "Shutdown" > {self.np_base}/machinestate_state')
        self.assert_trace('setTriggerShutdown')
        self.assert_trace('CTriggerInOutWrapper for MachineFG No response received from FGM. Sending failed notification', timeout=120)
        self.assert_trace(f'Read "Shutdown" from {self.np_base}/machinestate_state', start_index=0)
        self.assert_trace('StateMachineState: Notifier received (FGStateinResult: "Shutdown", FGError: 2)', start_index=0)

        self.assert_trace_not_received('PONR = TRUE')
        self.assert_trace_not_received('OSM SHUTDOWN state entry')

if __name__ == "__main__":
    utils.run()
