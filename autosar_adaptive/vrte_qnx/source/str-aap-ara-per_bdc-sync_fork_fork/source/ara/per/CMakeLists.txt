# @copyright 2021 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ${target_name}
    PRIVATE
    handle_factory.h
    persistency_callback.h
    read_accessor_impl.h
    read_write_accessor_impl.h
)

# source files
target_sources(
    ${target_name}
    PRIVATE
    key_value_storage.cpp
    persistency_api.cpp
    persistency_callback.cpp
    read_accessor_impl.cpp
    read_write_accessor_impl.cpp
)
