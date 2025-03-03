# @copyright 2021 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ${target_name}
    PRIVATE
    ipersistency_file_storage.h
    ipersistency_keyvalue_storage.h
    ipersistency_storage.h
    IVersionChecker.h
    IVersionNumber.h
    IVersionPersistency.h
    persistency.h
    persistency_container.h
    persistency_file_storage.h
    persistency_keyvalue_storage.h
    persistency_storage_info.h
    VersionChecker.h
    VersionNumber.h
)

# source files
target_sources(
    ${target_name}
    PRIVATE
    IVersionPersistency.cpp
    persistency.cpp
    persistency_container.cpp
    persistency_file_storage.cpp
    persistency_keyvalue_storage.cpp
    persistency_storage_info.cpp
    VersionChecker.cpp
    VersionNumber.cpp
)
