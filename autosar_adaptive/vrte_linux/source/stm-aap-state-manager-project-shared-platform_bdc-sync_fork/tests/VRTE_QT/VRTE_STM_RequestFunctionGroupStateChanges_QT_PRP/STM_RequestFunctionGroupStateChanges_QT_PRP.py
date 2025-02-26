#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

import utils
class STM_RequestFunctionGroupStateChanges_QT_PRP(utils.TestCase):
    def test_adaptive_application_requests_default_function_group_state_change_and_gets_notified_on_the_change(self):
        '''
        Testcase Off, On, Standby(error), On(Stay the same state)
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.EXAMPLE_APP)

        # Trigger Off state
        self.assert_execute(f'echo "Off" > {self.np_base}/defaultfg_state')
        self.assert_trace('CTriggerInOutWrapper Trigger set called for interface DefaultFG')
        self.assert_trace('Setting function group "DefaultFG" to state "Off" succeeded')
        self.assert_trace('StateDefaultFg: Notifier received (FGStateinResult: "Off", FGError: 0)', start_index=0)

        # Trigger On state
        self.assert_execute(f'echo "On" > {self.np_base}/defaultfg_state')
        self.assert_trace('CTriggerInOutWrapper Trigger set called for interface DefaultFG')
        self.assert_trace('Setting function group "DefaultFG" to state "On" succeeded')
        self.assert_trace('StateDefaultFg: Notifier received (FGStateinResult: "On", FGError: 0)', start_index=0)

        # Trigger Standby state
        self.assert_execute(f'echo "Standby" > {self.np_base}/defaultfg_state')
        self.assert_trace('CTriggerInOutWrapper Trigger set called for interface DefaultFG')
        self.assert_trace('CTriggerInOutWrapper for DefaultFG State not recognized. No action will be done')
        self.assert_trace('StateDefaultFg: Notifier received (FGStateinResult: "Standby", FGError: 1)', start_index=0)

        # Trigger On state
        self.assert_execute(f'echo "On" > {self.np_base}/defaultfg_state')
        self.assert_trace('CTriggerInOutWrapper Trigger set called for interface DefaultFG')
        self.assert_trace('CTriggerInOutWrapper for DefaultFG Requested state is same as current state. Do nothing and send success')
        self.assert_trace('StateDefaultFg: Notifier received (FGStateinResult: "On", FGError: 0)', start_index=0)

    def test_adaptive_application_requests_machinefg_state_change_from_on_to_restart_and_gets_notified_on_the_change(self):
        '''
        Testcase restart machine
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.EXAMPLE_APP)

        # Trigger Restart state
        self.assert_execute(f'echo "Restart" > {self.np_base}/machinestate_state')
        self.assert_trace('CTriggerInOutWrapper Trigger set called for interface MachineFG')
        self.assert_trace('Reach PREPARE_SHUTDOWN state')
        self.assert_trace('Set function group "MachineFG" to state "Restart"')
        self.assert_trace('Setting function group "MachineFG" to state "Restart" succeeded')
        self.assert_trace('Reach SHUTDOWN state')
        self.assert_trace('StateMachineState: Notifier received (FGStateinResult: "Restart", FGError: 0)', start_index=0)
        self.assert_trace('Setting function group "MachineFG" to state "RestartOS" succeeded')
        self.assert_trace('StateMachineState: Notifier received (FGStateinResult: "RestartOS", FGError: 0)', start_index=0)
        self.assert_restart()

    def test_adaptive_application_requests_machinefg_state_change_from_on_to_shutdown_and_gets_notified_on_the_change(self):
        '''
        Testcase shutdown machine
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.EXAMPLE_APP)

        # Trigger Shutdown state
        self.assert_execute(f'echo "Shutdown" > {self.np_base}/machinestate_state')
        self.assert_trace('CTriggerInOutWrapper Trigger set called for interface MachineFG')
        self.assert_trace('Reach PREPARE_SHUTDOWN state')
        self.assert_trace('Set function group "MachineFG" to state "Shutdown"')
        self.assert_trace('Setting function group "MachineFG" to state "Shutdown" succeeded')
        self.assert_trace('Reach SHUTDOWN state')
        self.assert_trace('StateMachineState: Notifier received (FGStateinResult: "Shutdown", FGError: 0)', start_index=0)
        self.assert_trace('Setting function group "MachineFG" to state "ShutdownOS" succeeded')
        self.assert_trace('StateMachineState: Notifier received (FGStateinResult: "ShutdownOS", FGError: 0)', start_index=0)
        self.assert_shutdown()

    def test_translation_state_of_default_function_group_fails(self):
        '''
        Testcase Off, remove dummyFG app, On
        '''

        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.EXAMPLE_APP)

        # Switch to Off state
        self.assert_execute(f'echo "Off" > {self.np_base}/defaultfg_state')
        self.assert_trace(f'Read "Off" from {self.np_base}/defaultfg_state')
        self.assert_trace('CTriggerInOutWrapper Trigger set called for interface DefaultFG')
        self.assert_trace('Setting function group "DefaultFG" to state "Off" succeeded')
        self.assert_trace('StateDefaultFg: Notifier received (FGStateinResult: "Off", FGError: 0)', start_index=0)

        # Remove dummy-fg-app
        self.assert_execute('rm -rf /opt/vrte/share/dummy-fg-app/bin/rb-stm-dummy-fg-app')

        # Switch On state and trace for the error
        self.assert_execute(f'echo "On" > {self.np_base}/defaultfg_state')
        self.assert_trace('CTriggerInOutWrapper Trigger set called for interface DefaultFG')
        self.assert_trace('Setting function group "DefaultFG" to state "On" failed \(error: \d+\)', use_regex=True)
        self.assert_trace('CFunctionGroupManagerProject::stateClientCallback: function group "DefaultFG" error event')
        self.assert_trace('Setting function group "DefaultFG" to state "On" failed \(error: \d+\)  Sending error report', use_regex=True)
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_FAIL><DefaultFG;On>')
        self.assert_trace('CDiagnosticMonitorImpl::Sending kFailed for Instance "rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_DefaultFG"')
        self.assert_trace('StateDefaultFg: Notifier received (FGStateinResult: "On", FGError: 2)', start_index=0)

if __name__ == "__main__":
    utils.run()
