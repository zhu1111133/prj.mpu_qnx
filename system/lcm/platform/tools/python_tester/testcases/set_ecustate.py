from set_ecu_state_helper import SetEcuStateHelper

class TestCaseSetEcuState:
    def test_On(self, executor):  
        soc_modes = ["On", "On"]
        mcu_modes = ["Normal", "Normal"]
        helper = SetEcuStateHelper(executor)
        helper.SetState(soc_modes[0])
        result = helper.CompareResult(soc_modes, mcu_modes)
        return result

    def test_RCM(self, executor):
        soc_modes = ["RCM", "On"]
        mcu_modes = ["Normal", "Normal"]       
        helper = SetEcuStateHelper(executor)
        helper.SetState(soc_modes[0])
        result = helper.CompareResult(soc_modes, mcu_modes)
        return result

    def test_SWUpdate(self, executor):
        soc_modes = ["SWUpdate", "SWUpdate"]
        mcu_modes = ["Bootloader", "Bootloader"]       
        helper = SetEcuStateHelper(executor)
        helper.SetState(soc_modes[0])
        result = helper.CompareResult(soc_modes, mcu_modes)
        return result

class TestCaseHa:
    pass

class testcaseNo:
    pass

class A:
    pass