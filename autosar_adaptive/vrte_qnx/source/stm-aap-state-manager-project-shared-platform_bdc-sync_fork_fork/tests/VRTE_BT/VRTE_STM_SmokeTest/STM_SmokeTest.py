#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

from pathlib import Path
import sys
import pytest

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from stm_test_tools import binary_test

class STM_SmokeTest(binary_test.TestCase):
    def test_validate_stm_at_startup(self):
        self.assert_trace(r'Read log-level from configuration: \d+', use_regex=True)
        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH')
        self.assert_trace('Plugins will be loaded in: /opt/vrte/stm-project/lib (LOAD_STM_PLUGINS_PATH)')

        if self.cm_activated:
            self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-cm-examplecomponent.so")', start_index = 0)
            self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-cm-lookupdefault.so")', start_index = 0)
            self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-compstate-request.so")', start_index = 0)
            self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-compstate-status.so")', start_index = 0)

        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-diagmonitor.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-phmreporter.so")', start_index = 0)

        self.assert_trace('ExecutionState::kRunning successfully', start_index = 0)

        self.assert_trace('Reload data from ECUCFG successfully')
        self.assert_trace('Number of Function Groups in ECU config: 6')
        self.assert_trace('FG state list of MachineFG: Off, Restart, Shutdown, Startup, ShutdownOS, RestartOS', start_index = 0)
        self.assert_trace('FG state list of PlatformFG: Off, On, Verify', start_index = 0)
        self.assert_trace('FG state list of DefaultFG: Off, On, Calibrate, Verify', start_index = 0)

        self.assert_trace('Broadcasting <EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT>')
        self.assert_trace('Broadcasting <EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><MachineFG;Startup>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><PlatformFG;On>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><PlatformFG;On>')
        self.assert_trace('Broadcasting <EV_EH_SET_FG_STATE><DefaultFG;On>')
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')

        self.assert_trace('Heartbeat (initial)', start_index = 0)
        self.assert_trace('Heartbeat (5 seconds)')

    @pytest.mark.glob(configset = 'cfg003')
    def test_validate_stm_at_startup_with_multiple_SWCLs(self):
        self.assert_trace(r'Read log-level from configuration: \d+', use_regex=True)
        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH')
        self.assert_trace('ExecutionState::kRunning successfully', start_index = 0)
        self.assert_trace('Reload data from ECUCFG successfully')
        self.assert_trace('Number of Function Groups in ECU config: 3')
        self.assert_trace('FG state list of MachineFG: Off, Restart, Shutdown, Startup, ShutdownOS, RestartOS', start_index = 0)
        self.assert_trace('FG state list of PlatformFG: Off, On, Verify', start_index = 0)
        self.assert_trace('FG state list of DefaultFG: Off, On, Calibrate, Verify', start_index = 0)
        self.assert_trace('stateManagementStateNotification config is empty.', is_error_trace=True)

        self.assert_trace('Broadcasting <EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT>')
        self.assert_trace('Broadcasting <EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><MachineFG;Startup>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><PlatformFG;On>')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><DefaultFG;On>')
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')

if __name__ == '__main__':
    binary_test.run()
