# @copyright 2023 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ${target_name}
    PRIVATE
    config_factory.h
    config_factory_fwd.h
    config_internal.h
    config_parser.h
    data_element_parser.h
    enums_ext.h
    file_element_parser.h
    file_storage_parser.h
    init_value_parser.h
    key_value_storage_parser.h
    validation.h
)

# source files
target_sources(
    ${target_name}
    PRIVATE
    config_factory.cpp
    config_internal.cpp
    config_parser.cpp
    data_element_parser.cpp
    file_element_parser.cpp
    file_storage_parser.cpp
    init_value_parser.cpp
    key_value_storage_parser.cpp
    validation.cpp
)
