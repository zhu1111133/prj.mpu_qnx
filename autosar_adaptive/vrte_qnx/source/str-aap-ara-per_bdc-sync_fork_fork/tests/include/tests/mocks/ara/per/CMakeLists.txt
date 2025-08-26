# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ara-per-test
    PRIVATE
    mock_ara_per_global.h
    mock_keyvalue_storage.h
    mock_persistency_callback.h
    mock_read_accessor_impl.h
    mock_read_write_accessor_impl.h
)
