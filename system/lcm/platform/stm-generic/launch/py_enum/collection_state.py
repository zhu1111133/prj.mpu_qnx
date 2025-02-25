from enum import Enum
from collector import CppIntegralType

class AppState:
    _namespaces = f"stm.launch"

    class CollectionState(Enum):
        INIT_DONE = 0
        INIT_DONE_COLLECTION_OK = 1
        INIT_DONE_COLLECTION_TIMEOUT = 2
        DEINIT_DONE_START = 3
        DEINIT_DONE_END = 4
        IDLE = 5
    _CollectionState_enum_type = CppIntegralType.uint8_t

    class AppName(Enum):
        EXE_DIAG = 0
        THERMAL = 1
        EXE_EVM = 2
        EXE_SEC_MANAGER = 3
        ESME = 4
        EXE_PKG_MANAGER = 5
        SELF = 6
    _AppName_enum_type = CppIntegralType.uint8_t
