# @copyright 2023 Robert Bosch GmbH. All rights reserved.

data_vrte_ct(
    NAME
        SctUpdateAndInstall
    SRC
        SctUpdateAndInstall.cpp
        ${PROJECT_SOURCE_DIR}/source/update_and_install/updatestrategy_filestorage.cpp
        ${PROJECT_SOURCE_DIR}/source/update_and_install/updatestrategy_storage.cpp
        ${PROJECT_SOURCE_DIR}/source/update_and_install/updatestrategy_kvs.cpp
    )
