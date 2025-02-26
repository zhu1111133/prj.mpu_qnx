#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

import utils

class STM_NoConfiguration(utils.TestCase):
    def test_validate_stm_at_startup(self):
        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH')
        self.assert_trace('Plugins will be loaded in: /opt/vrte/stm-project/lib (LOAD_STM_PLUGINS_PATH)')

        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-cm-examplecomponent.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-cm-lookupdefault.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-fgm-defaultfg.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-fgm-machinefg.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-fgm-updatefg.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-compstate-request.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-compstate-status.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-diagconversation.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-diagmonitor.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-fg-defaultfg.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-fg-machinefg.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-fg-updatefg.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-osmstatenotifier.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-triggerin-generic.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-update-request.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-osm-fsm.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-phmreporter.so")', start_index = 0)

        self.assert_trace('ExecutionState::kRunning successfully', start_index = 0)

        self.assert_trace('Reload data from ECUCFG successfully')
        self.assert_trace('Number of Function Groups in ECU config: 3')
        self.assert_trace('FG state list of MachineFG: Off, Restart, Shutdown, Startup, ShutdownOS, RestartOS', start_index = 0)
        self.assert_trace('FG state list of PlatformFG: Off, On, Verify', start_index = 0)
        self.assert_trace('FG state list of DefaultFG: Off, On, Calibrate, Verify', start_index = 0)

        self.assert_trace('Broadcasting <EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT>')
        self.assert_trace('Broadcasting <EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS>')
        self.assert_trace('Sending event <EV_EH_SET_FG_STATE><PlatformFG;On> to FGM in order to activate function group "PlatformFG"')
        self.assert_trace('Function group "DefaultFG"is waiting for sync point {"PlatformFG";0}')
        self.assert_trace('Broadcasting <EV_FGM_SET_FG_STATE_SUCCESS><PlatformFG;On>')
        self.assert_trace('Sync point function group "PlatformFG" reached successfully.')
        self.assert_trace('Sending event <EV_EH_SET_FG_STATE><DefaultFG;On> to FGM in order to activate function group "DefaultFG"')
        self.assert_trace('StartupFinished Reached. Sending notification (<SM_STARTUP_FINISHED>) to clients now')

        self.assert_trace('Heartbeat (initial)', start_index = 0)
        self.assert_trace('Heartbeat (5 seconds)')

        # Remove all configuration files
        self.assert_execute('rm -rf /opt/vrte/stm-project/etc/ecu-cfg/* && sync')

        # Restart system
        self.restart()
        # Wait for restart
        self.assert_restart()

        self.assert_trace('rb-stm-aap-state-manager-project - GIT-HASH')
        self.assert_trace('Plugins will be loaded in: /opt/vrte/stm-project/lib (LOAD_STM_PLUGINS_PATH)')

        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-cm-examplecomponent.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-cm-lookupdefault.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-fgm-defaultfg.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-fgm-machinefg.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-fgm-updatefg.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-compstate-request.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-compstate-status.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-diagconversation.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-diagmonitor.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-fg-defaultfg.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-fg-machinefg.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-fg-updatefg.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-osmstatenotifier.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-triggerin-generic.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-if-update-request.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-osm-fsm.so")', start_index = 0)
        self.assert_trace('dlopen("/opt/vrte/stm-project/lib/librb-sm-plugin-phmreporter.so")', start_index = 0)

        # wait for configuration read fails
        self.assert_trace('Reload data from ECUCFG failed', start_index = 0)
        self.assert_trace('ExecutionState::kRunning not reported because config cannot be loaded', start_index = 0)

        self.assert_trace('Heartbeat (initial)', start_index = 0)
        self.assert_trace('Heartbeat (5 seconds)')

if __name__ == "__main__":
    utils.run()
