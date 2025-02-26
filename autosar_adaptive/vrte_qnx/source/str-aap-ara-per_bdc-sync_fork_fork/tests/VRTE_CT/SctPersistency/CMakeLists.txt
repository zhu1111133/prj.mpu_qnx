# @copyright 2023 Robert Bosch GmbH. All rights reserved.

data_vrte_ct(
    NAME
        SctPersistency
    SRC
        SctPersistency.cpp
        ${PROJECT_SOURCE_DIR}/source/persistency/IVersionPersistency.cpp
        ${PROJECT_SOURCE_DIR}/source/persistency/persistency_container.cpp
        ${PROJECT_SOURCE_DIR}/source/persistency/persistency_file_storage.cpp
        ${PROJECT_SOURCE_DIR}/source/persistency/persistency_keyvalue_storage.cpp
        ${PROJECT_SOURCE_DIR}/source/persistency/VersionChecker.cpp
        ${PROJECT_SOURCE_DIR}/source/persistency/VersionNumber.cpp
    )
