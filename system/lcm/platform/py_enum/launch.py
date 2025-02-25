from enum import Enum
from collector import CppIntegralType

class Launch:
    _namespaces = f"stm.launch"

    class AswLaunchCondition(Enum):
        MACHINE_INIT_DONE = 0           # init_done notification received
        ECU_MODE_MODE_CHECK_PASS = 1    # sys mode is synced, two chips or more, their sys mode are in specified range
        PARAMETER_UPDATE_OK = 2         # parameter updated in expected time or timeout both OK
        SYSMODE_FG_STARTUP = 3          # received sysmode fg started up notification
    _AswLaunchCondition_enum_type = CppIntegralType.uint8_t
