# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ara-per-test
    PRIVATE
    mock_size_observer.h
)
