#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "DENSO Corporation, 2022"

from pathlib import Path
import sys

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from stm_test_tools import binary_test

class STM_NetworkHandle_Registration(binary_test.TestCase):
    def test_validate_that_stm_is_sending_a_subscribe_method_after_it_was_found_a_networkhandle(self):
        '''
        Check if network state plugin subscribes to all network state service IDs offered by the NM mock
        '''
        self.assert_trace('Subscribed to NetworkRequestedState field for instance id: IMPLICIT')
        self.assert_trace('Subscribed to NetworkCurrentState field for instance id: IMPLICIT')

if __name__ == "__main__":
    binary_test.run()
