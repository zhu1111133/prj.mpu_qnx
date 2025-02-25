import json
import time
from set_ecu_state_helper import SetEcuStateHelper

class TestCaseSlaveSetEcuState:
    def test_RCM(self, executor):
        soc_modes = ["*", "RCM"]
        mcu_modes = ["*", "*"]       
        helper = SetEcuStateHelper(executor)
        result = helper.SetRemoteState(soc_modes[1])
        if not result:
            return False

        result = helper.CompareResult(soc_modes, mcu_modes)
        return result
