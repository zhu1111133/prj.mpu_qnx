#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

from pathlib import Path
import sys

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from stm_test_tools import binary_test

class STM_Diagnostic_Error_Reporting_Interface_BT_PRP(binary_test.TestCase):
    def test_verify_that_statemanagement_on_initmonitor_method_via_diagmonitormockapp(self):
        ''' Check that diagnostic monitor interface for DefaultFG is initialized when the diagmonitor sends kClear. '''

        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.start_app(binary_test.ExampleApp.DIAGMONITOR_MOCK, args=["kClear"])

        self.assert_trace('Calling initMonitor("kClear")', binary_test.ExampleApp.DIAGMONITOR_MOCK.value.log_app_id)
        self.assert_trace('Init monitor called for Monitor Instance "rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_DefaultFG"')
        self.assert_trace('CDiagnosticMonitorImpl initializing status for monitor instance rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_DefaultFG')
        self.assert_trace('CDiagnosticMonitorImpl::Sending kPassed for Instance "rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_DefaultFG"')
        self.assert_trace('New value of DiagMonitor.Notify for "DefaultFG" : "kPassed"', binary_test.ExampleApp.DIAGMONITOR_MOCK.value.log_app_id)

    def test_verify_that_a_failed_fg_state_change_request_is_reported_to_diagnostic_monitor(self):
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.start_app(binary_test.ExampleApp.SMS_MOCK_A1, args=["state_machine_agent_01_proxy_exe/RootSwComponentPrototype_agent_01_proxy/SwComponentPrototype_SMM/RP_SMS_Agent_01"])
        self.start_app(binary_test.ExampleApp.DIAGMONITOR_MOCK)

        self.assert_execute(f'echo "1000" > {self.np_base}/RequestState')
        self.assert_trace('Setting function group "DefaultFG" to state "Off" succeeded')

        self.assert_execute('rm -rf /opt/vrte/share/dummy-fg-app/bin/rb-stm-dummy-fg-app')
        self.assert_execute(f'echo "1000" > {self.np_base}/RequestState')

        self.assert_trace(r'Setting function group "DefaultFG" to state "On" failed \(Execution Manager reported error: \d+\)', use_regex=True, is_error_trace=True)
        self.assert_trace('calling undefined-state-callback function for FG "DefaultFG"')
        self.assert_trace('CFunctionGroupManagerProject::stateClientCallback: function group "DefaultFG" error event')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_FAIL><DefaultFG;On>')
        self.assert_trace('CDiagnosticMonitorImpl::Sending kFailed for Instance "rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_DefaultFG"')

if __name__ == "__main__":
    binary_test.run()
