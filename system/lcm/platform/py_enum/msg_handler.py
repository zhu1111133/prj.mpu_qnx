from enum import Enum
from collector import CppIntegralType

class MsgHandler:
    _namespaces = f"stm.ipc"
    class EMsgHandler(Enum):
        EINC = 1
        TESTER = 2
        UNDEF = 0xFF
    EMsgHandler_enum_type = CppIntegralType.uint8_t
