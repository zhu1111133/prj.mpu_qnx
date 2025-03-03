#!/usr/bin/env python3
import utils

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2022"

class STM_Diagnostic_Error_Reporting_Interface_QT_PRP(utils.TestCase):
    def test_verify_that_statemanagement_on_initmonitor_method_via_diagmonitormockapp(self):
        ''' Check that diagnostic monitor interface for DefaultFG is initialized when the diagmonitor sends kClear. '''

        self.assert_trace('StartupFinished Reached')
        self.start_app(utils.ExampleApp.DIAGMONITOR_MOCK, args=["kClear"])

        self.assert_trace('Calling initMonitor("kClear")', utils.ExampleApp.DIAGMONITOR_MOCK.value.log_app_id)
        self.assert_trace('Init monitor called for Monitor Instance "rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_DefaultFG"')
        self.assert_trace('CDiagnosticMonitorImpl initializing status for monitor instance rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_DefaultFG')
        self.assert_trace('CDiagnosticMonitorImpl::Sending kPassed for Instance "rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_DefaultFG"')
        self.assert_trace('New value of DiagMonitor.Notify for "DefaultFG" : "kPassed"',utils.ExampleApp.DIAGMONITOR_MOCK.value.log_app_id)

    def test_verify_that_a_failed_fg_state_change_request_is_reported_to_diagnostic_monitor(self):
        self.assert_trace('StartupFinished Reached')
        self.start_app(utils.ExampleApp.EXAMPLE_APP)
        self.start_app(utils.ExampleApp.DIAGMONITOR_MOCK)

        self.assert_execute(f'echo "Off" > {self.np_base}/defaultfg_state')
        self.assert_trace('Setting function group "DefaultFG" to state "Off" succeeded')

        self.assert_execute('rm -rf /opt/vrte/share/dummy-fg-app/bin/rb-stm-dummy-fg-app')
        self.assert_execute(f'echo "On" > {self.np_base}/defaultfg_state')

        self.assert_trace('Setting function group "DefaultFG" to state "On" failed \(error: \d+\)', use_regex=True)
        self.assert_trace('calling undefined-state-callback function for FG "DefaultFG"')
        self.assert_trace('CFunctionGroupManagerProject::stateClientCallback: function group "DefaultFG" error event')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_FAIL><DefaultFG;On>')
        self.assert_trace('CDiagnosticMonitorImpl::Sending kFailed for Instance "rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_DefaultFG"')

if __name__ == "__main__":
    utils.run()
