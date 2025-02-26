//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file memory_resource.cpp
/// @brief
//==============================================================================================

#include <ara/core/pmr/internal/new_delete_memory_resource.h>
#include <ara/core/pmr/memory_resource.h>

#include "ara/core/extension/mutex.h"

namespace ara {
namespace core {
namespace pmr {

memory_resource* get_new_delete_resource() noexcept {
    // This "singleton" approach only works because this memory resource is stateless
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Initialized on first call. Object is stateless, no risk foreseeable.", true);
    static internal::new_delete_memory_resource instance{};
    return &instance;
}

memory_resource* get_default_resource() noexcept {
    // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs. 
    return internal::DefaultMemoryResourceStorage::GetInstance().GetResource();
}

void destroy_default_memory_resource() noexcept {
    // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs. 
    internal::DefaultMemoryResourceStorage::GetInstance().DestroyResource();
} 

namespace internal {

DefaultMemoryResourceStorage& DefaultMemoryResourceStorage::GetInstance() {
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Lazy initialization pattern is used. The user must explicitly create the default storage resource. No risk of implicitness.", true);
    static DefaultMemoryResourceStorage instance{};
    return instance;
}

memory_resource* DefaultMemoryResourceStorage::GetResource() {
    // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs.
    std::lock_guard<extension::Mutex> guard{mutex_};
    memory_resource* ret {nullptr};
    if (resource_) {
        ret = resource_.get();
    } else {
        ret = get_new_delete_resource();
    }
    return ret;
}

void DefaultMemoryResourceStorage::DestroyResource() {
    // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs. 
    std::lock_guard<extension::Mutex> guard{mutex_};
    resource_.reset();
}

}  // namespace internal
}  // namespace pmr
}  // namespace core
}  // namespace ara
