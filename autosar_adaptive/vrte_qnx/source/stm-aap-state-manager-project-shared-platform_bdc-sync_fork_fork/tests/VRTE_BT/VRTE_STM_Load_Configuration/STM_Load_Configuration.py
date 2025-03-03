#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

from pathlib import Path
import sys
import pytest

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from stm_test_tools import binary_test

class STM_Load_Configuration(binary_test.TestCase):
    def test_load_non_default_configuration_values(self):
        '''
        Verify STM specific configuration parameters loading from the configuration file
        '''
        self.assert_trace('loadStmConfiguration')
        index=self.next_trace_idx
        self.assert_trace('Loading "shutdownPreventionTimeout" from the configuration', start_index=index)
        if self.cm_activated:
            self.assert_trace('Loading cmResponseTimeoutDuration value from the configuration file', start_index=index)
        self.assert_trace('Loading "eventLoopTimeout" from the configuration', start_index=index)
        self.assert_trace('Loading "rejectUpdateFGList" from the configuration', start_index=index)
        self.assert_trace('Loading "startupTimeout" from the configuration', start_index=index)
        if self.safe_memory_allocator:
            self.assert_trace('Loading "safeMemoryInMB" from the configuration', start_index=index)

    @pytest.mark.glob(configset = 'cfg002')
    def test_load_default_configuration_values(self):
        '''
        Verify STM specific configuration parameters using the default values in code
        '''
        self.assert_trace('loadStmConfiguration')
        index=self.next_trace_idx

        self.assert_trace('Parameter name of shutdownPreventionTimeout is null.', is_error_trace=True)
        self.assert_trace('Parameter name of afterRunTimer is null.', is_error_trace=True)
        self.assert_trace('Parameter name of fgmResponseTimeoutDuration is null.', is_error_trace=True)
        self.assert_trace('Parameter name of ecuresetResponseTimeoutDuration is null.', is_error_trace=True)
        self.assert_trace('Parameter name of eventLoopTimeout is null.', is_error_trace=True)
        self.assert_trace('Parameter name of prepareshutdownToShutdownTimeoutDuration is null.', is_error_trace=True)
        self.assert_trace('Parameter name of rejectUpdateFGList is null.', is_error_trace=True)
        self.assert_trace('Parameter name of safeMemoryInMB is null.', is_error_trace=True)
        self.assert_trace('Parameter name of startupTimeout is null.', is_error_trace=True)
        self.assert_trace('Parameter name of actionListTimeout is null.', is_error_trace=True)
        self.assert_trace('StateMachineStateDefinitions config is null', is_error_trace=True)
        self.assert_trace('ActionItemLists config is null', is_error_trace=True)
        self.assert_trace('stateManagementStateNotification config is empty', is_error_trace=True)

        self.assert_trace('"shutdownPreventionTimeout" value not available from ecu cfg. Using default value', start_index=index)
        if self.cm_activated:
            self.assert_trace('Parameter name of cmResponseTimeoutDuration is null.', is_error_trace=True)
            self.assert_trace('Loading cmResponseTimeoutDuration value from the default value', start_index=index)
        self.assert_trace('"eventLoopTimeout" value not available from ecu cfg. Using default value', start_index=index)
        self.assert_trace('"rejectUpdateFGList" value not available from ecu cfg', start_index=index)
        self.assert_trace('"startupTimeout" value not available from ecu cfg. Using default value', start_index=index)
        if self.safe_memory_allocator:
            self.assert_trace('"safeMemoryInMB" value not available from ecu cfg. Using default value', start_index=index)

if __name__ == "__main__":
    binary_test.run()
