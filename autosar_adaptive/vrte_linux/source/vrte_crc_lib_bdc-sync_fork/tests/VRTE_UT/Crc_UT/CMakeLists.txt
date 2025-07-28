# @copyright 2023 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        Crc_UT
    SRC
        Crc_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/Crc.cpp
        ${PROJECT_SOURCE_DIR}/source/Crc_Cfg.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/Crc.cpp
        ${PROJECT_SOURCE_DIR}/source/Crc_Cfg.cpp
)
