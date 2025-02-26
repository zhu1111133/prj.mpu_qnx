# @copyright 2021 Robert Bosch GmbH. All rights reserved.

add_subdirectory(WorkTransaction)
add_subdirectory(AraPer)
add_subdirectory(FileStorage)
add_subdirectory(Utils_FileSystem_Helper)

# BUG: fails on the new test framework (azure)
# will be handled with #29168
# add_subdirectory(update_and_install)
