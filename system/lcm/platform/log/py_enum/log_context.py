from enum import Enum
from collector import CppIntegralType

class Log:
    _namespaces = f"stm"

    class Context(Enum):
        ALL = 0
        PM = 1
        EH = 2
        FGM = 3
        OSM = 4
        SM = 5
        PLG = 6
        CFG = 7
        LCH = 8
        SH = 9
        VM = 10
    _Context_enum_type = CppIntegralType.uint8_t
