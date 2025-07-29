#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

import utils

class STM_Load_Configuration(utils.TestCase):
    def test_load_non_default_configuration_values(self):
        '''
        Verify STM specific configuration parameters loading from the configuration file
        '''
        self.assert_trace('loadStmConfiguration')
        index=self.next_trace_idx
        self.assert_trace('Loading "shutdownPreventionTimeout" from the configuration', start_index=index)
        self.assert_trace('Loading ecuresetResponseTimeoutDuration value from the configuration file', start_index=index)
        self.assert_trace('Loading fgmResponseTimeoutDuration value from the configuration file', start_index=index)
        self.assert_trace('Loading cmResponseTimeoutDuration value from the configuration file', start_index=index)
        self.assert_trace('Loading "prepareShutDownToShutdownTimeoutDuration" from the configuration', start_index=index)
        self.assert_trace('Loading "afterRunTimer" from the configuration', start_index=index)
        self.assert_trace('Loading "updateRequestBaseResponseTimeout" from the configuration', start_index=index)
        self.assert_trace('Loading "eventLoopTimeout" from the configuration', start_index=index)
        self.assert_trace('Loading "rejectUpdateFGList" from the configuration', start_index=index)

    def test_load_default_configuration_values(self):
        '''
        Verify STM specific configuration parameters using the default values in code
        '''
        self.assert_trace('Broadcasting <SM_STARTUP_FINISHED>')
        self.start_app(utils.ExampleApp.EXAMPLE_APP)
        self.assert_execute('cp /opt/vrte/share/test/stm/qt_stm_configuration/stm__prp_class1_SWCL_flatcfg_no_config_parameters.bin /opt/vrte/stm-project/etc/ecu-cfg/stm__prp_class1_SWCL_flatcfg.bin')
        # Restart qemu
        self.assert_execute(f'echo "Restart" > {self.np_base}/machinestate_state')
        self.assert_restart()

        self.assert_trace('loadStmConfiguration')
        index=self.next_trace_idx
        self.assert_trace('"shutdownPreventionTimeout" value not available from ecu cfg. Using default value', start_index=index)
        self.assert_trace('Loading ecuresetResponseTimeoutDuration value from the default value', start_index=index)
        self.assert_trace('Loading fgmResponseTimeoutDuration value from the default value', start_index=index)
        self.assert_trace('Loading cmResponseTimeoutDuration value from the default value', start_index=index)
        self.assert_trace('"prepareShutDownToShutdownTimeoutDuration" value not available from ecu cfg. Using default value', start_index=index)
        self.assert_trace('"afterRunTimer" value not available from ecu cfg. Using default value', start_index=index)
        self.assert_trace('"updateRequestBaseResponseTimeout" value not available from ecu cfg. Using default value', start_index=index)
        self.assert_trace('"eventLoopTimeout" value not available from ecu cfg. Using default value', start_index=index)
        self.assert_trace('"rejectUpdateFGList" value not available from ecu cfg', start_index=index)

if __name__ == "__main__":
    utils.run()
