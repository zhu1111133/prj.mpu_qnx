# @copyright 2023 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        ConfigConfig_UT
    SRC
        ConfigConfig_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/config.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/config.cpp"
)

data_vrte_ut(
    NAME
        ConfigConfigFactory_UT
    SRC
        ConfigConfigFactory_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/_detail/config_factory.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/_detail/config_factory.cpp"
)

data_vrte_ut(
    NAME
        ConfigConfigInternal_UT
    SRC
        ConfigConfigInternal_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/_detail/config_internal.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/_detail/config_internal.cpp"
)

data_vrte_ut(
    NAME
        ConfigConfigParser_UT
    SRC
        ConfigConfigParser_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/_detail/config_parser.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/_detail/config_parser.cpp"
)

data_vrte_ut(
    NAME
        ConfigDataElement_UT
    SRC
        ConfigDataElement_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/data_element.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/data_element.cpp"
)

data_vrte_ut(
    NAME
        ConfigDataElementParser_UT
    SRC
        ConfigDataElementParser_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/_detail/data_element_parser.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/_detail/data_element_parser.cpp"
)

data_vrte_ut(
    NAME
        ConfigFileElement_UT
    SRC
        ConfigFileElement_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/file_element.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/file_element.cpp"
)

data_vrte_ut(
    NAME
        ConfigFileElementParser_UT
    SRC
        ConfigFileElementParser_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/_detail/file_element_parser.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/_detail/file_element_parser.cpp"
)

data_vrte_ut(
    NAME
        ConfigFileStorage_UT
    SRC
        ConfigFileStorage_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/file_storage.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/storage.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/file_storage.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/storage.cpp"
)

data_vrte_ut(
    NAME
        ConfigFileStorageParser_UT
    SRC
        ConfigFileStorageParser_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/_detail/file_storage_parser.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/_detail/file_storage_parser.cpp"
)

data_vrte_ut(
    NAME
        ConfigKeyValueStorage_UT
    SRC
        ConfigKeyValueStorage_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/key_value_storage.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/storage.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/key_value_storage.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/storage.cpp"
)

data_vrte_ut(
    NAME
        ConfigKeyValueStorageParser_UT
    SRC
        ConfigKeyValueStorageParser_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/_detail/key_value_storage_parser.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/_detail/key_value_storage_parser.cpp"
)

data_vrte_ut(
    NAME
        ConfigInitValueParser_UT
    SRC
        ConfigInitValueParser_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/_detail/init_value_parser.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/_detail/init_value_parser.cpp"
)

data_vrte_ut(
    NAME
        ConfigRedundancy_UT
    SRC
        ConfigRedundancy_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/redundancy.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/redundancy.cpp"
)

data_vrte_ut(
    NAME
        ConfigStorage_UT
    SRC
        ConfigStorage_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/storage.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/storage.cpp"
)

data_vrte_ut(
    NAME
        ConfigValidation_UT
    SRC
        ConfigValidation_UT.cpp
        "${PROJECT_SOURCE_DIR}/source/config/_detail/validation.cpp"
    TESTED_FILES
        "${PROJECT_SOURCE_DIR}/source/config/_detail/validation.cpp"
)
