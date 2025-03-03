# @copyright 2023 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ara-per-test
    PRIVATE
    PersistencyElementSetup.h
    RandomData.h
    TestUtils.h
    ara_helper.h
    defined_helper.h
    file_storage_helper.h
    filesystem.h
    handle_factory.h
    memory_helper.h
    redundancy_helper.h
    result_helper.h
    standard_helper.h
)
