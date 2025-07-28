# @copyright 2021 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ${target_name}
    PRIVATE
    backup_file_info.h
    updatestrategy_filestorage.h
    updatestrategy_interface.h
    updatestrategy_kvs.h
    updatestrategy_storage.h
)

# source files
target_sources(
    ${target_name}
    PRIVATE
    backup_file_info.cpp
    updatestrategy_filestorage.cpp
    updatestrategy_kvs.cpp
    updatestrategy_storage.cpp
)
