# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        CUpdateStrategyKVS_UT
    SRC
        CUpdateStrategyKVS_UT.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/update_and_install/updatestrategy_interface.cpp
        ${PROJECT_SOURCE_DIR}/source/update_and_install/updatestrategy_kvs.cpp
)
