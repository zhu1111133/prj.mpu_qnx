from enum import Enum
from collector import CppIntegralType

class EcuState:
    _namespaces = f"stm.ecu"

    class SysModeType(Enum):
        On = 0
        HOL = 1
        HIL = 2
        SWUpdate = 3
        DV = 4
        CF = 5
        EOL = 6
        RCM = 7
        Invalid = 0xFE
        Reserved = 0xFF
    _SysModeType_enum_type = CppIntegralType.uint8_t
