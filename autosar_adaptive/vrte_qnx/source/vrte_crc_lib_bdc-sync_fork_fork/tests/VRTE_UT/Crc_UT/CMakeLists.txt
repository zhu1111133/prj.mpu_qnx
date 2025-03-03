# @copyright 2023 Robert Bosch GmbH. All rights reserved.

create_ut(
    NAME
        Crc_UT
    SRC
        Crc_UT.cpp
        ${VRTE_CRC_SOURCE_DIR}/source/Crc.cpp
        ${VRTE_CRC_SOURCE_DIR}/source/Crc_Cfg.cpp
    TESTED_FILES
        ${VRTE_CRC_SOURCE_DIR}/source/Crc.cpp
        ${VRTE_CRC_SOURCE_DIR}/source/Crc_Cfg.cpp
)
