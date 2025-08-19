# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_sct(NAME update_and_install
    SRC
        update_and_install.cpp
        ${PROJECT_SOURCE_DIR}/source/update_and_install/IVersionPersistency.cpp
        ${PROJECT_SOURCE_DIR}/source/update_and_install/updatestrategy_filestorage.cpp
        ${PROJECT_SOURCE_DIR}/source/update_and_install/updatestrategy_storage.cpp
        ${PROJECT_SOURCE_DIR}/source/update_and_install/updatestrategy_kvs.cpp
        ${PROJECT_SOURCE_DIR}/source/update_and_install/VersionChecker.cpp
        ${PROJECT_SOURCE_DIR}/source/update_and_install/VersionFileHandler.cpp
        ${PROJECT_SOURCE_DIR}/source/update_and_install/VersionNumber.cpp
    )
