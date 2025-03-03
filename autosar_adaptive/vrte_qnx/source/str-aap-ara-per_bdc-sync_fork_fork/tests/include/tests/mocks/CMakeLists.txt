# @copyright 2023 Robert Bosch GmbH. All rights reserved.

add_subdirectory(ara/per)
add_subdirectory(config)
add_subdirectory(file_storage)
add_subdirectory(key_value_storage)
add_subdirectory(persistency)
add_subdirectory(pipeline)
add_subdirectory(resource_management)
add_subdirectory(update_and_install)
add_subdirectory(utils)

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ara-per-test
    PRIVATE
    mock_ara_core_global.h
    mock_exit.h
    mock_flatcfg.h
    mock_fstream.h
    mock_lock_guard.h
    mock_logging.h
    mock_posix.h
    mock_streambuff.h
    unmock_exit.h
    unmock_posix.h
)
