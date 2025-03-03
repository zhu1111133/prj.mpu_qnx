import json
import time

class SetEcuStateHelper:
    def __init__(self, executor):
        self.executor = executor
    
    def SetState(self, sys_mode):
        self.SetStateAsync(sys_mode)
        if sys_mode == "RCM":
            self.executor.WaitFor()
        else:
            self.executor.Reboot()

    def SetRemoteState(self, sys_mode):
        if sys_mode != "RCM":
            return False

        channel = self.executor.Forward("sys_mode", "set", sys_mode)
        self.executor.WaitForRemote(channel)
        return True


    def SetStateAsync(self, sys_mode):
        self.executor.Send("sys_mode", "set", sys_mode)

    def CompareResult(self, soc_modes, mcu_modes, times = 10):
        i = 0
        result = False
        output = ""
        ecu_state = {}
        while i < times:
            if i != 0:
                time.sleep(1)
            i += 1

            result, output = self.executor.Run("ecu_state", "get")
            if result == False:
                continue

            try:
                ecu_state = json.loads(output)
            except Exception as e:
                print(f'ecu_state get failed, output:{output}')
                continue

            if ecu_state['soc'][0] == "Reserved":
                continue
            else:
                break

        print(ecu_state)
        result = True
        for index, soc in enumerate(ecu_state['soc']):
            if soc_modes[index] == "*":
                continue
            if soc != soc_modes[index]:
                result = False
                break
        for index, mcu in enumerate(ecu_state['mcu']):
            if mcu_modes[index] == "*":
                continue
            if mcu != mcu_modes[index]:
                result = False
                break
        return result        
