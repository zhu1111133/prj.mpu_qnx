//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2025 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/include/bosch/vrte/stm/types.hpp
/// @brief     stm internal types
/// @copyright Robert Bosch GmbH 2018-2025
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_TYPES_HPP_INCLUDED
#define BOSCH_VRTE_STM_TYPES_HPP_INCLUDED

#include "ara/core/instance_specifier.h"
#include "ara/core/string.h"

// If STM will want to reintroduce this flag to allow use of the c++ allocators, uncomment this.
// #ifdef STM_SAFE_MEMORY_ALLOCATOR
#include "ara/core/array.h"
#include "ara/core/map.h"
#include "ara/core/pmr/safe_memory_resource.h"
#include "ara/core/vector.h"

// If STM will want to reintroduce this flag to allow use of the c++ allocators, uncomment this.
// #else
// #include "ara/core/string.h"
// #include "ara/core/pmr/safe_memory_resource.h"
// #include <array>
// #include <map>
// #include <memory>
// #include <vector>
// #endif

#include <cstdint>  // uint8_t
#include <deque>
#include <list>
#include <set>

namespace bosch
{
namespace vrte
{
namespace stm
{

// If STM will want to reintroduce this flag to allow use of the c++ allocators, uncomment this.
// #ifdef STM_SAFE_MEMORY_ALLOCATOR
template <class T, class PoolName> class PoolAllocator
{
public:
    using value_type      = T;
    using NamedMemoryPool = ara::core::pmr::GlobalSafeMemoryPool<PoolName>;
    PoolAllocator()       = default;
    template <class U> constexpr PoolAllocator(const PoolAllocator<U, PoolName>&) noexcept {}
    T* allocate(std::size_t n)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Cannot be violated in pratical context
        auto p{NamedMemoryPool::get().allocate(n * sizeof(T))};
        return static_cast<T*>(p);
    }
    void deallocate(T* p, std::size_t n) noexcept
    {
        (void)n;
        NamedMemoryPool::get().deallocate(p);
    }
};

template <class T, class PoolName> struct PoolDeleter
{
    // coverity[autosar_cpp14_a8_4_10_violation] cannot be solved because a pointer is needed here
    void operator()(T* b)
    {
        b->~T();
        PoolAllocator<T, PoolName>().deallocate(b, 1U);
    }
};

template <class T, class U, class PoolName>
bool operator==(const PoolAllocator<T, PoolName>&, const PoolAllocator<U, PoolName>&)
{
    return true;
}

template <class T, class U, class PoolName>
bool operator!=(const PoolAllocator<T, PoolName>&, const PoolAllocator<U, PoolName>&)
{
    return false;
}

class StmMemoryPoolName
{
};
using StmMemoryPool = ara::core::pmr::GlobalSafeMemoryPool<StmMemoryPoolName>;

template <class Key, class T, class Compare = std::less<Key>>
using Map = ara::core::Map<Key, T, Compare, PoolAllocator<std::pair<const Key, T>, StmMemoryPoolName>>;

// coverity[autosar_cpp14_m3_4_1_violation] container, should be defined at global scope.
template <class T> using Queue = std::deque<T, PoolAllocator<T, StmMemoryPoolName>>;

using String = ara::core::internal::basic_string<char, std::char_traits<char>, PoolAllocator<char, StmMemoryPoolName>>;

// coverity[autosar_cpp14_m3_4_1_violation] container, should be defined at global scope.
template <class T, std::size_t N> using Array = ara::core::Array<T, N>;

// coverity[autosar_cpp14_m3_4_1_violation] container, should be defined at global scope.
template <class T> using Vector = ara::core::Vector<T, PoolAllocator<T, StmMemoryPoolName>>;
// coverity[autosar_cpp14_m3_4_1_violation] container, should be defined at global scope.
template <class T> using List = std::list<T, PoolAllocator<T, StmMemoryPoolName>>;

template <class Key, class Compare = std::less<Key>>
using Set = std::set<Key, Compare, PoolAllocator<Key, StmMemoryPoolName>>;

template <typename _Tp, typename... _Args> inline std::shared_ptr<_Tp> stm_make_shared(_Args&&... __args)
{
    return std::allocate_shared<_Tp>(PoolAllocator<_Tp, StmMemoryPoolName>(), std::forward<_Args>(__args)...);
}
template <typename _Tp, typename... _Args>
inline std::shared_ptr<_Tp> stm_make_shared(ara::core::pmr::polymorphic_allocator<_Tp>& alloc, _Args&&... __args)
{
    return std::allocate_shared<_Tp>(PoolAllocator<_Tp, StmMemoryPoolName>(), std::allocator_arg, alloc,
                                     std::forward<_Args>(__args)...);
}

template <class _Tp> using UniquePtr = std::unique_ptr<_Tp, PoolDeleter<_Tp, StmMemoryPoolName>>;

template <typename _Tp, typename... _Args>
std::unique_ptr<_Tp, PoolDeleter<_Tp, StmMemoryPoolName>> stm_make_unique(_Args&&... __args)
{
    auto result{std::unique_ptr<_Tp, PoolDeleter<_Tp, StmMemoryPoolName>>(
        PoolAllocator<_Tp, StmMemoryPoolName>().allocate(1U))};
    // pointer is always valid here. In case of allocation fails, an abort will be raised.
    static_cast<void>(new (result.get()) _Tp(std::forward<_Args>(
        __args)...));  // HEAP_DOCUMENTATION:
                       // https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-StateManagement/stm-project-daemon/latest/docs/architecture/Concepts/StateMachine/sms_concept.html#handling-of-statemachineservice-instances-lifecycle
    return result;
}

// If STM will want to reintroduce this flag to allow use of the c++ allocators, uncomment this.
// #else
// template <typename Key, typename T>
// using Map = std::map<Key, T, std::less<Key>, std::allocator<std::pair<const Key, T>>>;

// template <class T> using Queue = std::queue<T, std::deque<T, std::allocator<T>>>;

// using String = ara::core::String;

// template <class T, std::size_t N> using Array                  = std::array<T, N>;
// template <class T> using Vector                                = std::vector<T, std::allocator<T>>;
// template <class T> using List                                  = std::list<T, std::allocator<T>>;
// template <class Key, class Compare = std::less<Key>> using Set = std::set<Key, Compare, std::allocator<Key>>;

// template <typename _Tp, typename... _Args> inline std::shared_ptr<_Tp> stm_make_shared(_Args&&... __args)
// {
//     return std::make_shared<_Tp>(std::forward<_Args>(__args)...);
// }

// template <typename _Tp> using UniquePtr = std::unique_ptr<_Tp>;

// template <typename _Tp, typename... _Args> std::unique_ptr<_Tp> stm_make_unique(_Args&&... args)
// {
//     return std::make_unique<_Tp>(std::forward<_Args>(args)...);
// }

// #endif

/// @brief StatusType as
///        synchronous return type for register / unregister calls
///        asyncronous return type for ResponseData
///        and further use cases (to be extended)
///
enum class EStdReturnType : uint8_t
{
    OK     = 0,  ///< (un)registration ok or ResponseData valid
    NOT_OK = 1   ///< (un)registration not ok or ResponseData invalid
};

/// @brief A map between state machine name and the service instace ID
struct StateMachineMap
{
    String   m_stateMachineName{};
    uint32_t m_serviceId{};
};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_TYPES_HPP_INCLUDED
