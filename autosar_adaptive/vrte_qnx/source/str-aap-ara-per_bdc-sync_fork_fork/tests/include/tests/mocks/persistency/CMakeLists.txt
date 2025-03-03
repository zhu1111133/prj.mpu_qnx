# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ara-per-test
    PRIVATE
    mock_iversion_persistency.h
    mock_persistency_container.h
    mock_persistency_file_storage.h
    mock_persistency_helper.h
    mock_persistency_keyvalue_storage.h
    mock_persistency_storage_info.h
    mock_persistency.h
    mock_VersionNumber.h
    mock_version_checker.h
)
