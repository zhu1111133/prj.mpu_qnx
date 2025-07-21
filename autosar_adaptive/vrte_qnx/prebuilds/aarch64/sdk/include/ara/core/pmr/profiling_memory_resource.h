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

/// @file profiling_memory_resource.h
/// @warning The profiling_memory_resource must not be used in production code!
//==============================================================================

#ifndef ARA_CORE_PMR_PROFILING_MEMORY_RESOURCE_H_
#define ARA_CORE_PMR_PROFILING_MEMORY_RESOURCE_H_

#include <iostream>
#include <string>

#include "ara/core/abort.h"
#include "ara/core/extension/mutex.h"
#include "ara/core/map.h"
#include "ara/core/pmr/memory_resource.h"
#include "ara/core/pmr/safe_memory_resource.h"

namespace ara {
namespace core {
namespace pmr {

class ProfilingResourceTag {};

template <class T, class Tag>
class PoolAllocator;

namespace internal {
template <typename Alloc>
class profiling_memory_resource_base;
}

/// @brief The ``profiling_memory_resource`` may be used to analyze the use-case specific memory needs.
///        This memory resource will use new/delete for its internal bookkeeping structures.
///        Use the ``pool_profiling_resource`` if you overwrite new/delete in your application.
/// @warning The profiling_memory_resource must not be used in production code!
using profiling_memory_resource =
    internal::profiling_memory_resource_base<std::allocator<std::pair<const std::size_t, std::size_t>>>;

/// @brief The ``pool_profiling_resource`` may be used to analyze the use-case specific memory needs.
///        This memory resource will use the GlobalSafeMemoryPool for its internal bookkeeping structures.
/// @note The GlobalSafeMemoryPool must be initialized before using the pool_profiling_resource.
/// @warning The pool_profiling_resource must not be used in production code!
using pool_profiling_resource = internal::profiling_memory_resource_base<
    PoolAllocator<std::pair<const std::size_t, std::size_t>, ProfilingResourceTag>>;

/// @brief Accessor to a named memory pool
/// @note Usable for types accepting an allocator as template argument following the C++ named requirements: Allocator
/// @tparam T  type
/// @tparam Tag  Tag of GlobalSafeMemoryPool
template <class T, class Tag>
class PoolAllocator {
   public:
    typedef T value_type;  // see C++ named requirements: Allocator
    typedef typename ara::core::pmr::GlobalSafeMemoryPool<Tag>
        TaggedMemoryPool;       // <--- this is the memory pool going to be used by PoolAllocator
    PoolAllocator() = default;  // see C++ named requirements: Allocator
    template <class U>
    constexpr PoolAllocator(const PoolAllocator<U, Tag>&) noexcept {
    }  // see C++ named requirements: Allocator
    T* allocate(std::size_t n) {  // see C++ named requirements: Allocator
        auto p = TaggedMemoryPool::get().allocate(n * sizeof(T));
        return static_cast<T*>(p);
    }
    void deallocate(T* p, std::size_t) noexcept {  // see C++ named requirements: Allocator
        TaggedMemoryPool::get().deallocate(p);
    }
};

template <class T, class U, class Tag>
bool operator==(const PoolAllocator<T, Tag>&, const PoolAllocator<U, Tag>&) {
    return true;
}

template <class T, class U, class Tag>
bool operator!=(const PoolAllocator<T, Tag>&, const PoolAllocator<U, Tag>&) {
    return false;
}

namespace internal {
/// @brief The ``profiling_memory_resource`` may be used to analyze the use-case specific memory needs.
/// @warning The profiling_memory_resource must not be used in production code!
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222234}
template <typename Alloc>
class profiling_memory_resource_base final : public memory_resource {
   public:
    /// @brief returns the number of allocations
    /// @return number of allocations
    std::size_t get_number_of_allocations() const {
        LockGuard lock(mutex_);
        return number_of_allocations_;
    }

    /// @brief returns the number of deallocations
    /// @return number of deallocations
    std::size_t get_number_of_deallocations() const {
        LockGuard lock(mutex_);
        return number_of_deallocations_;
    }

    /// @brief returns the total amount of allocated bytes
    /// @return total amount of allocated bytes
    std::size_t get_bytes_allocated() const {
        LockGuard lock(mutex_);
        return bytes_allocated_;
    }

    /// @brief returns the current amount of allocated bytes
    /// @return current amount of allocated bytes
    std::size_t get_current_bytes_allocated() const {
        LockGuard lock(mutex_);
        return bytes_allocated_ - bytes_deallocated_;
    }

    /// @brief returns the peak amount of allocated bytes
    /// @return peak amount of allocated bytes
    std::size_t get_peak_bytes_allocated() const {
        LockGuard lock(mutex_);
        return peak_bytes_allocated_;
    }

    /// @brief returns the total amount of deallocated bytes
    /// @return total amount of deallocated bytes
    std::size_t get_bytes_deallocated() const {
        LockGuard lock(mutex_);
        return bytes_deallocated_;
    }

    /// @brief returns the size of the largest allocation
    /// @return size of the largest allocation
    std::size_t get_largest_allocation() const {
        LockGuard lock(mutex_);
        return largest_allocation_;
    }

    /// @brief returns the size of the smallest allocation
    /// @return size of the smallest allocation
    std::size_t get_smallest_allocation() const {
        LockGuard lock(mutex_);
        return smallest_allocation_;
    }

    /// @brief returns the arithmetic mean of all allocations
    /// @return arithmetic mean of all allocations
    double get_mean_allocation_size() const {
        LockGuard lock(mutex_);
        return mean_allocation_size_;
    }

    /// @brief returns a map containing the allocation distribution
    ///        Key : allocation size
    ///        Value : allocation frequency
    /// @return a map containing the allocation distribution
    ara::core::Map<std::size_t, std::size_t> get_allocation_distribution() const {
        LockGuard lock(mutex_);
        return total_allocation_distribution_;
    }

    /// @brief returns a map containing the current allocation distribution
    /// @return a map containing the current allocation distribution
    ara::core::Map<std::size_t, std::size_t> get_current_allocation_distribution() const {
        LockGuard lock(mutex_);
        return current_allocation_distribution_;
    }

    /// @brief returns a map containing the allocation distribution at peak memory usage
    /// @return a map containing the allocation distribution at peak memory usage
    ara::core::Map<std::size_t, std::size_t> get_peak_allocation_distribution() const {
        LockGuard lock(mutex_);
        return peak_allocation_distribution_;
    }

    /// @brief prints the allocation distribution
    void print_profiling_statistic() const {
        LockGuard lock(mutex_);
        std::cout << "number of allocations : " << number_of_allocations_ << "\n";
        std::cout << "number of deallocations : " << number_of_deallocations_ << "\n";
        std::cout << "bytes allocated : " << bytes_allocated_ << "\n";
        std::cout << "bytes deallocated : " << bytes_deallocated_ << "\n";
        std::cout << "largest allocation : " << largest_allocation_ << "\n";
        std::cout << "smallest allocation : " << smallest_allocation_ << "\n";
        std::cout << "mean allocation size : " << mean_allocation_size_ << "\n";
        std::cout << "peak allocation size : " << peak_bytes_allocated_ << "\n";
        std::cout << "frequency {allocation size, number of allocations}\n";
        for (auto const& e : total_allocation_distribution_) {
            std::cout << std::string(e.second, '*') << " {" << e.first << ", " << e.second << "}\n";
        }
        std::cout << "\n";
        std::cout << "peak allocation frequency {allocation size, number of allocations}\n";
        for (auto const& e : peak_allocation_distribution_) {
            std::cout << std::string(e.second, '*') << " {" << e.first << ", " << e.second << "}\n";
        }
    }

   private:
    using LockGuard = std::lock_guard<ara::core::extension::Mutex>;
    using MapType = ara::core::Map<std::size_t, std::size_t, std::less<std::size_t>, Alloc>;

    /// @brief Allocates memory of the specified size and collects statistical data
    ///
    /// This function is called to allocate memory of the specified size.
    ///
    /// @param bytes  The number of bytes to allocate.
    /// @param alignment  not used
    /// @return A pointer to the allocated memory
    void* do_allocate(std::size_t bytes, std::size_t) noexcept override {
        LockGuard lock(mutex_);

        void* p = std::malloc(bytes);

        bytes_allocated_ += bytes;
        ++number_of_allocations_;

        if (largest_allocation_ < bytes) {
            largest_allocation_ = bytes;
        }

        if (smallest_allocation_ > bytes || smallest_allocation_ == 0UL) {
            smallest_allocation_ = bytes;
        }

        mean_allocation_size_ = static_cast<double>(bytes_allocated_) / static_cast<double>(number_of_allocations_);

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION The exception may never happen.The functionality must never be used in production code.
#pragma CTC SKIP
#endif

        try {
            ++total_allocation_distribution_[bytes];
            ++current_allocation_distribution_[bytes];
        } catch (const std::exception& ex) {
            ara::core::Abort(ex.what());
        }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif
        if (bytes_allocated_ - bytes_deallocated_ > peak_bytes_allocated_) {
            peak_bytes_allocated_ = bytes_allocated_ - bytes_deallocated_;
            peak_allocation_distribution_ = current_allocation_distribution_;
        }

        return p;
    }

    /// @brief Deallocates the previously allocated memory and collects statistical data
    ///
    /// This function is called to deallocate the previously allocated memory.
    ///
    /// @param p  A pointer to the memory to deallocate.
    /// @param bytes  not used
    /// @param alignment  not used
    void do_deallocate(void* p, std::size_t bytes, std::size_t) noexcept override {
        LockGuard lock(mutex_);
        std::free(p);
        ++number_of_deallocations_;
        bytes_deallocated_ += bytes;

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION The exception may never happen.The functionality must never be used in production code.
#pragma CTC SKIP
#endif
        try {
            --current_allocation_distribution_[bytes];
        } catch (const std::exception& ex) {
            ara::core::Abort(ex.what());
        }
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif
    }

    bool do_is_equal(const ara::core::pmr::memory_resource& other) const noexcept override {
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
    std::size_t peak_bytes_allocated_{0UL};
    double mean_allocation_size_{0.};
    MapType total_allocation_distribution_{};
    MapType current_allocation_distribution_{};
    MapType peak_allocation_distribution_{};
};
}  // namespace internal

}  // namespace pmr
}  // namespace core
}  // namespace ara

#endif
