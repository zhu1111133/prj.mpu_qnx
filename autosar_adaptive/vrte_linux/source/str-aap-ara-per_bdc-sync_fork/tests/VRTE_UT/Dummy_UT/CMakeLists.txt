# @copyright 2023 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        Dummy_UT
    SRC
        Dummy_UT.cpp
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/config.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/data_element.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/file_element.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/file_storage.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/key_value_storage.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/redundancy.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/storage.cpp"
)
