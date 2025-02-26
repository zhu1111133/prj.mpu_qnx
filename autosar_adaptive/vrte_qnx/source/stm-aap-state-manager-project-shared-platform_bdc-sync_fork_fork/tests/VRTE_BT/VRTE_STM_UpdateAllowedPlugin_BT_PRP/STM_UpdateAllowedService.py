#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "DENSO Corporation, 2023"

from pathlib import Path
import sys
import pytest

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from stm_test_tools import binary_test

class STM_Update_Allowed_Plugin_BT(binary_test.TestCase):
    def test_validates_that_proxy_app_changes_update_allowed_flag(self):
        '''
        Check if m_updateAllowed flag is switched as per the request of the proxy app
        '''
        self.assert_trace('Broadcasting <EV_SMM_SM_STARTUP_FINISHED>')
        self.assert_trace('Broadcasting <EV_EH_SET_SM_SERVICE_INSTANCE><Controller;start>')
        self.start_app(binary_test.ExampleApp.UPALLOWED_PROXY, args=[""])
        self.assert_execute(f'echo "true" > {self.np_base}/UpdateAllowed')
        self.assert_trace('UpdateAllowed field has been updated to kUpdateAllowed')

if __name__ == "__main__":
    binary_test.run()
