//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2024-2025] ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file null_memory_resource.h
/// @brief Provides a memory resource that always returns nullptr.
// =================================================================================================

#ifndef ARA_CORE_PMR_INTERNAL_NULL_MEMORY_RESOURCE_H_
#define ARA_CORE_PMR_INTERNAL_NULL_MEMORY_RESOURCE_H_

#include "ara/core/pmr/memory_resource.h"

namespace ara {
namespace core {
namespace pmr {
namespace internal {
/// @brief The null_memory_resource class is a subclass of memory_resource that does nothing.
/// Allocation requests will always return nullptr, deallocation requests will be ignored.
/// This class should only be used in conjunction with a monotonic_buffer_resource.
class null_memory_resource final : public memory_resource {
   private:
    /// @brief Returns nullptr.
    ///
    /// @param[in]  bytes  not used
    /// @param[in]  alignment  not used
    /// @return nullptr
    void* do_allocate(std::size_t, std::size_t) noexcept override {
        return nullptr;
    }

    /// @brief Does nothing.
    ///
    /// @param[in]  p  not used
    /// @param[in]  bytes  not used
    /// @param[in]  alignment  not used
    void do_deallocate(void*, std::size_t, std::size_t) noexcept override {
    }

    /// @brief Returns true if the other memory_resource is the same instance.
    ///
    /// @param[in]  other  The memory_resource to compare with.
    /// @return true if the other memory_resource is the same instance.
    bool do_is_equal(const memory_resource& other) const noexcept override {
        return this == &other;
    }
};
}  // namespace internal
}  // namespace pmr
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_PMR_INTERNAL_NULL_MEMORY_RESOURCE_H_
