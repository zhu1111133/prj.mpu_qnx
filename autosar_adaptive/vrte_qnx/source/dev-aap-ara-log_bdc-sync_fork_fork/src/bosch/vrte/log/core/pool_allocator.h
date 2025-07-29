//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
// (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//============================================================================================

#ifndef BOSCH_VRTE_LOG_CORE_POOL_ALLOCATOR_H
#define BOSCH_VRTE_LOG_CORE_POOL_ALLOCATOR_H

#include <ara/core/map.h>
#include <ara/core/pmr/safe_memory_resource.h>
#include <unistd.h>

#include <iostream>
#include <queue>
#include <sstream>
#include <unordered_map>

#include "ara/core/string.h"
#include "ara/core/extension/mutex.h"
#include "core/config.h"

namespace ara {
namespace log {
namespace internal {

template <class T, class Tag>
class PoolAllocator {
   public:
    using value_type = T;
    using TaggedMemoryPool = typename ara::core::pmr::GlobalSafeMemoryPool<Tag>;

    PoolAllocator() = default;

    template <class U>
    constexpr PoolAllocator(const PoolAllocator<U, Tag>&) noexcept {
    }

    // RULECHECKER_comment(1, 1, check_pointer_depth, "By design, two levels of pointer indirection are not possible.", true)
    T* allocate(std::size_t n) {
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ANNOTATION The end of this if-case cannot not be reached by tests when Abort() is called.
#    pragma CTC SKIP
#endif
        if (n > std::numeric_limits<std::size_t>::max() / sizeof(T)) {
            ara::core::Abort("PoolAllocator<T>::allocate: integer overflow when allocating memory.");
        }
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ENDSKIP
#endif
        void* p{TaggedMemoryPool::get().allocate(n * sizeof(T))};
        return static_cast<T*>(p);
    }

    // RULECHECKER_comment(1, 1, check_pointer_depth, "By design, two levels of pointer indirection are not possible.", true)
    void deallocate(T* p, std::size_t n) noexcept {
        (void)n;
        TaggedMemoryPool::get().deallocate(p);
    }
};

template <class T, class Tag>
bool operator==(const PoolAllocator<T, Tag>&, const PoolAllocator<T, Tag>&) {
    return true;
}

template <class T, class Tag>
bool operator!=(const PoolAllocator<T, Tag>& lhs, const PoolAllocator<T, Tag>& rhs) {
    return !(lhs == rhs);
}

class MP_TAG {};

template <typename Key, typename T>
using MapAlloc = PoolAllocator<std::pair<const Key, T>, MP_TAG>;

template <typename Key, typename T, typename Compare = std::less<Key>>
using MapType = ara::core::Map<Key, T, Compare, MapAlloc<Key, T>>;

using StringType = ara::core::BasicString<PoolAllocator<char, MP_TAG>>;

template <typename Key, typename T, typename Hash = std::hash<Key>, typename KeyEqual = std::equal_to<Key>>
using UnorderedMapType = std::unordered_map<Key, T, Hash, KeyEqual, MapAlloc<Key, T>>;

template <typename CharT>
using SafeStringStream = std::basic_stringstream<CharT, std::char_traits<CharT>, PoolAllocator<CharT, MP_TAG>>;

template <typename T>
class SafeQueue
{
public:
    SafeQueue(const SafeQueue&) = delete;
    SafeQueue& operator=(const SafeQueue&) = delete;
    SafeQueue(SafeQueue&& s) = delete;
    SafeQueue& operator=(SafeQueue&&) = delete;
    SafeQueue(): queue_(), mut_() {};

    void push(const T& value)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #54006: Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #54006: Do not need to use the variables defined by lock_guard.
        std::lock_guard<ara::core::extension::Mutex> lock(mut_);
        // clang-format on
        queue_.push(value);
    }

    void pop()
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #54006: Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #54006: Do not need to use the variables defined by lock_guard.
        std::lock_guard<ara::core::extension::Mutex> lock(mut_);
        // clang-format on
        queue_.pop();
    }

    bool empty() const
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #54006: Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #54006: Do not need to use the variables defined by lock_guard.
        std::lock_guard<ara::core::extension::Mutex> lock(mut_); // this is needed to prevent data race
        // clang-format on
        return queue_.empty();
    }

    T& front()
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #54006: Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #54006: Do not need to use the variables defined by lock_guard.
        std::lock_guard<ara::core::extension::Mutex> lock(mut_);
        // clang-format on
        return queue_.front();
    }

    T const& front() const
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #54006: Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #54006: Do not need to use the variables defined by lock_guard.
        std::lock_guard<ara::core::extension::Mutex> lock(mut_);
        // clang-format on
        // Note: this function is not covered, reported in PWI #73798
        return queue_.front();
    }

private:
    std::queue<T, std::deque<T, PoolAllocator<T, MP_TAG>>> queue_;
    mutable ara::core::extension::Mutex mut_;
};

}  // namespace internal
}  // namespace log
}  // namespace ara

#endif  // BOSCH_VRTE_LOG_CORE_POOL_ALLOCATOR_H
