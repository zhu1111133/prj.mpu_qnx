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

/// @file new_delete_memory_resource.h
/// @brief Provides a standardized interface for custom memory allocation.
// =================================================================================================

#ifndef ARA_CORE_PMR_INTERNAL_NEW_DELETE_MEMORY_RESOURCE_H_
#define ARA_CORE_PMR_INTERNAL_NEW_DELETE_MEMORY_RESOURCE_H_

#include "../memory_resource.h"

namespace ara {
namespace core {
namespace pmr {
namespace internal {

/// @brief The new_delete_memory_resource class is a subclass of memory_resource that uses the global
/// non-throwing ::operator new and ::operator delete for memory allocation and deallocation.
// coverity[autosar_cpp14_m3_4_1_violation] Scope cannot be further reduced for testability and code coverage reasons. AUTOSAR.M3-4-1
class new_delete_memory_resource final : public memory_resource {
   private:
    /// @brief Allocates memory of the specified size and alignment.
    ///
    /// This function is called to allocate memory of the specified size and alignment.
    ///
    /// @param[in]  bytes  The number of bytes to allocate.
    /// @param[in]  alignment  not used
    /// @return A pointer to the allocated memory, or nullptr if the allocation fails.
    void* do_allocate(std::size_t bytes, std::size_t alignment) noexcept override {
        (void)alignment;
        void* ptr_to_mem{::operator new(bytes, std::nothrow)};

        if (ptr_to_mem == nullptr) {
            // coverity[autosar_cpp14_a15_5_2_violation] expected behavior
            Abort("[core-types][pmr::new_delete_memory_resource<T>][FATAL] do_allocate() - allocation of requested memory failed");
        }

        return ptr_to_mem;
    }

    /// @brief Deallocates the previously allocated memory.
    ///
    /// This function is called to deallocate the previously allocated memory.
    ///
    /// @param[in]  p  A pointer to the memory to deallocate.
    /// @param[in]  bytes  not used
    /// @param[in]  alignment  not used
    void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) noexcept override {
        (void)bytes;
        (void)alignment;
        ::operator delete(p, std::nothrow);  // operator delete is noexcept since c++11
    }

    /// @brief Compares whether this memory resource is equal to another.
    ///
    /// This function is called to compare whether this memory resource is equal to another.
    ///
    /// @param[in]  other  The other memory resource to compare to.
    /// @return true if the memory resources are equal, false otherwise.
    bool do_is_equal(const memory_resource& other) const noexcept override {
        return (typeid(*this) == typeid(other));
    }
};

}  // namespace internal
}  // namespace pmr
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_PMR_INTERNAL_NEW_DELETE_MEMORY_RESOURCE_H_
