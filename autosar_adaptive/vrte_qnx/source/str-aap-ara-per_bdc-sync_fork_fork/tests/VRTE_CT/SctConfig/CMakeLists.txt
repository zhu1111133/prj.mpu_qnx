# @copyright 2023 Robert Bosch GmbH. All rights reserved.

data_vrte_ct(
    NAME
        SctConfig
    SRC
        SctConfig.cpp
        # config::
        "${PROJECT_SOURCE_DIR}/source/config/config.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/data_element.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/file_element.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/file_storage.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/key_value_storage.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/redundancy.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/storage.cpp"
        # config::_detail::
        "${PROJECT_SOURCE_DIR}/source/config/_detail/config_factory.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/_detail/config_internal.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/_detail/config_parser.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/_detail/data_element_parser.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/_detail/file_element_parser.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/_detail/file_storage_parser.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/_detail/init_value_parser.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/_detail/key_value_storage_parser.cpp"
        "${PROJECT_SOURCE_DIR}/source/config/_detail/validation.cpp"
)
