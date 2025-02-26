#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# (c) [2024-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

# add all subdirectories
add_subdirectory(ara/core)

# include header files (in CMake 3.23+ we can use FILE_SET for this)
# added solely for IDE support, does not affect compilation
# do this here so that we don't have a CML file in the include directory
target_sources(${target_name} PRIVATE

    # /
    "${PROJECT_SOURCE_DIR}/include/ara/core/abort.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/array.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/core_error_domain.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/error_code.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/error_domain.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/exception.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/future.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/future_error_domain.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/initialization.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/instance_specifier.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/map.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/optional.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/promise.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/result.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/span.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/steady_clock.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/string.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/string_view.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/utility.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/variant.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/vector.h"

    # /extension
    "${PROJECT_SOURCE_DIR}/include/ara/core/extension/mutex.h"

    # /internal
    "${PROJECT_SOURCE_DIR}/include/ara/core/internal/MemoryOperations.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/internal/array_holder.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/internal/optional_internal.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/internal/result_storage.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/internal/state.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/internal/unique_function.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/internal/variant.inl"
    "${PROJECT_SOURCE_DIR}/include/ara/core/internal/variant_internal.hpp"

    # /pmr
    "${PROJECT_SOURCE_DIR}/include/ara/core/pmr/memory_resource.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/pmr/safe_memory_resource.h"

    # /pmr/internal
    "${PROJECT_SOURCE_DIR}/include/ara/core/pmr/internal/new_delete_memory_resource.h"
    "${PROJECT_SOURCE_DIR}/include/ara/core/pmr/internal/tlsf.h"
)
