from set_ecu_state_helper import SetEcuStateHelper

class TestCaseHotSwitch:
    def test_CF_2_On(self, executor):
        print(f"cf->on: testing")
        soc_modes = ["CF", "CF"]
        mcu_modes = ["Normal", "Normal"]
        helper = SetEcuStateHelper(executor)
        helper.SetState(soc_modes[0])
        result = helper.CompareResult(soc_modes, mcu_modes)
        if result == False:
            return result

        soc_modes = ["On", "On"]
        helper.SetStateAsync(soc_modes[0])
        result = helper.CompareResult(soc_modes, mcu_modes, 100) # 100 seconds
        if result:
            print(f"cf->on: pass")
        return result

