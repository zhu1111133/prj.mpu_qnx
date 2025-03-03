#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "DENSO Corporation, 2022"

from pathlib import Path
import sys

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from stm_test_tools import binary_test

class STM_AdminData_NetworkHandle_Mapping(binary_test.TestCase):
    def test_validate_mappings_from_networkhandle_to_instanceid(self):
        '''
        Parse NM configuration at startup
        '''
        self.assert_trace('adding new map NetworkHandle: NM_NetworkHandle_PN1 InstanceId: 60000')

if __name__ == "__main__":
    binary_test.run()
