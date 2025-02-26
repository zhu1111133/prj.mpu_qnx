# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
# Note: this is private because consumers don't need these files as part of their sources, they obtain them through the
# setting of include directories.
target_sources(
    ${target_name}
    PRIVATE
    "${ARA_VERSION_FOLDER}/ara/per/file_storage.h"
    "${ARA_VERSION_FOLDER}/ara/per/key_value_storage.h"
    "${ARA_VERSION_FOLDER}/ara/per/per_error_domain.h"
    "${ARA_VERSION_FOLDER}/ara/per/read_accessor.h"
    "${ARA_VERSION_FOLDER}/ara/per/read_write_accessor.h"
    "${ARA_VERSION_FOLDER}/ara/per/recovery.h"
    "${ARA_VERSION_FOLDER}/ara/per/shared_handle.h"
    "${ARA_VERSION_FOLDER}/ara/per/unique_handle.h"
    "${ARA_VERSION_FOLDER}/ara/per/update.h"
)
