# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ara-per-test
    PRIVATE
    mock_config_config.h
    mock_config_config_factory.h
    mock_config_config_internal.h
    mock_config_config_parser.h
    mock_config_data_element.h
    mock_config_data_element_parser.h
    mock_config_file_element.h
    mock_config_file_element_parser.h
    mock_config_file_storage.h
    mock_config_file_storage_parser.h
    mock_config_init_value_parser.h
    mock_config_key_value_storage.h
    mock_config_key_value_storage_parser.h
    mock_config_redundancy.h
)
