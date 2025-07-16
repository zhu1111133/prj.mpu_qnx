# @copyright 2023 Robert Bosch GmbH. All rights reserved.

data_vrte_bt(
    NAME
        BtExtFcInfo
    SRC
        BtExtFcInfo.cpp
)

data_vrte_fbs_to_cpp(
    TARGET
        BtExtFcInfo
    FBS
        schema/disabled.fbs
    FBS_EXT
        schema/enabled.fbs
)
