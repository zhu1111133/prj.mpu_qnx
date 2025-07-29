//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file ExmProfilingMemoryResource.h
/// @warning The ExmProfilingMemoryResource must not be used in production code!
//==============================================================================

#ifndef ExmProfilingMemoryResource_H_
#define ExmProfilingMemoryResource_H_

#include <iostream>
#include <string>

#include "ara/core/abort.h"
#include "ara/core/extension/mutex.h"
#include "ara/core/map.h"
#include "ara/core/pmr/memory_resource.h"

#ifdef __TEST_PROFILING_MEMORY__

namespace exm
{
namespace utils
{


/// @brief The ``ExmProfilingMemoryResource`` may be used to analyze the use-case specific memory needs.
/// @warning The ExmProfilingMemoryResource must not be used in production code!
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222234}
class ExmProfilingMemoryResource final : public ara::core::pmr::memory_resource
{
public:
    /// @brief returns the number of allocations
    /// @return number of allocations
    std::size_t get_number_of_allocations() const
    {
        LockGuard lock(mutex_);
        return number_of_allocations_;
    }

    /// @brief returns the number of deallocations
    /// @return number of deallocations
    std::size_t get_number_of_deallocations() const
    {
        LockGuard lock(mutex_);
        return number_of_deallocations_;
    }

    /// @brief returns the total amount of allocated bytes
    /// @return total amount of allocated bytes
    std::size_t get_bytes_allocated() const
    {
        LockGuard lock(mutex_);
        return bytes_allocated_;
    }

    /// @brief returns the total amount of deallocated bytes
    /// @return total amount of deallocated bytes
    std::size_t get_bytes_deallocated() const
    {
        LockGuard lock(mutex_);
        return bytes_deallocated_;
    }

    /// @brief returns the size of the largest allocation
    /// @return size of the largest allocation
    std::size_t get_largest_allocation() const
    {
        LockGuard lock(mutex_);
        return largest_allocation_;
    }

    /// @brief returns the size of the smallest allocation
    /// @return size of the smallest allocation
    std::size_t get_smallest_allocation() const
    {
        LockGuard lock(mutex_);
        return smallest_allocation_;
    }

    /// @brief returns the arithmetic mean of all allocations
    /// @return arithmetic mean of all allocations
    double get_mean_allocation_size() const
    {
        LockGuard lock(mutex_);
        return mean_allocation_size_;
    }

    /// @brief returns a map containing the allocation distribution
    ///        Key : allocation size
    ///        Value : allocation frequency
    /// @return a map containing the allocation distribution
    ara::core::Map<std::size_t, std::size_t> get_allocation_distribution() const
    {
        LockGuard lock(mutex_);
        return allocation_distribution_;
    }

    /// @brief prints the allocation distribution
    void print_profiling_statistic() const
    {
        LockGuard lock(mutex_);
        std::cout << "number of allocations : " << number_of_allocations_ << "\n";
        std::cout << "number of deallocations : " << number_of_deallocations_ << "\n";
        std::cout << "bytes allocated in total (without deallocation): " << bytes_allocated_ << "\n";
        std::cout << "bytes deallocated in total : " << bytes_deallocated_ << "\n";
        std::cout << "maximum number of bytes allocated at a time: " << maximum_allocations_ << "\n";
        std::cout << "largest allocation : " << largest_allocation_ << "\n";
        std::cout << "smallest allocation : " << smallest_allocation_ << "\n";
        std::cout << "mean allocation size : " << mean_allocation_size_ << "\n";
        std::cout << "frequency {allocation size, number of allocations}\n";
        for (auto const& e : allocation_distribution_)
        {
            std::cout << " {" << e.first << ", " << e.second << "}\n";
        }
    }

private:
    using LockGuard = std::lock_guard<ara::core::extension::Mutex>;

    /// @brief Allocates memory of the specified size and collects statistical data
    ///
    /// This function is called to allocate memory of the specified size.
    ///
    /// @param bytes  The number of bytes to allocate.
    /// @param alignment  not used
    /// @return A pointer to the allocated memory
    void* do_allocate(std::size_t bytes, std::size_t alignment) noexcept override
    {
        LockGuard lock(mutex_);

        void* p = ara::core::pmr::get_new_delete_resource()->allocate(bytes, alignment);

        bytes_allocated_ += bytes;
        bytes_allocated_diff_ += bytes;

        if(bytes_allocated_diff_ > maximum_allocations_)
        {
            maximum_allocations_ = bytes_allocated_diff_;
        }

        ++ number_of_allocations_;

        if (largest_allocation_ < bytes)
        {
            largest_allocation_ = bytes;
        }

        if (smallest_allocation_ > bytes || smallest_allocation_ == 0UL)
        {
            smallest_allocation_ = bytes;
        }

        mean_allocation_size_ = static_cast<double>(bytes_allocated_) / static_cast<double>(number_of_allocations_);

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION The exception may never happen.The functionality must never be used in production code.
#pragma CTC SKIP
#endif

        try
        {
            ++allocation_distribution_[bytes];
        }
        catch (const std::exception& ex)
        {
            ara::core::Abort(ex.what());
        }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif

        return p;
    }

    /// @brief Deallocates the previously allocated memory and collects statistical data
    ///
    /// This function is called to deallocate the previously allocated memory.
    ///
    /// @param p  A pointer to the memory to deallocate.
    /// @param bytes  not used
    /// @param alignment  not used
    void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) noexcept override
    {
        LockGuard lock(mutex_);
        ara::core::pmr::get_new_delete_resource()->deallocate(p, bytes, alignment);
        ++number_of_deallocations_;
        bytes_deallocated_ += bytes;
        bytes_allocated_diff_ -= bytes;
    }

    bool do_is_equal(const ara::core::pmr::memory_resource& other) const noexcept override
    {
        LockGuard lock(mutex_);
        return ara::core::pmr::get_new_delete_resource()->is_equal(other);
    }

    mutable ara::core::extension::Mutex mutex_{};
    std::size_t number_of_allocations_{0UL};
    std::size_t number_of_deallocations_{0UL};
    std::size_t bytes_allocated_{0UL};
    std::size_t bytes_deallocated_{0UL};
    std::size_t largest_allocation_{0UL};
    std::size_t smallest_allocation_{0UL};
    std::size_t maximum_allocations_{0UL};
    std::size_t bytes_allocated_diff_{0UL};
    double mean_allocation_size_{0.};
    ara::core::Map<std::size_t, std::size_t> allocation_distribution_{};
};

} // namespace utils
} // namespace exm
#endif
#endif
