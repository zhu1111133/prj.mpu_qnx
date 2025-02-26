//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      PmrTypes.hpp
/// @brief     Type aliases for ara::core types with polymorphic_allocator
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Laura Strizu
//====================================================================================

#ifndef INC_UTILS_PMR_TYPES_HPP
#define INC_UTILS_PMR_TYPES_HPP

#include "ara/core/map.h"
#include "ara/core/pmr/safe_memory_resource.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
namespace exm
{
namespace utils
{

/// @brief Type alias for ara::core::String type with polymorphic memory resource
/// To be used with the correct memory pool resource:
/// - for exm-daemon use the DaemonMemoryPool from deliverables/src/utils/inc/utils/DaemonMemoryPool.hpp
/// - for exm-stateclient-lib use the ExecStateClientMemoryPool from
/// deliverables/src/ara_exec_state_client/inc/ara_exec_state_client/MemoryPool.hpp
/// - for exm-processstate-client-lib use the PscMemoryPool from deliverables/src/process_state_client/inc/exm/psc/MemoryPool.hpp
using PmrString = ara::core::BasicString<ara::core::pmr::polymorphic_allocator<char>>;

/// @brief  Type alias for ara::core::Vector type with polymorphic memory resource
/// To be used with the correct memory pool resource:
/// - for exm-daemon use the DaemonMemoryPool from deliverables/src/utils/inc/utils/DaemonMemoryPool.hpp
/// - for exm-stateclient-lib use the ExecStateClientMemoryPool from
/// deliverables/src/ara_exec_state_client/inc/ara_exec_state_client/MemoryPool.hpp
/// - for exm-processstate-client-lib use the PscMemoryPool from deliverables/src/process_state_client/inc/exm/psc/MemoryPool.hpp
template <class T>
using PmrVector = ara::core::Vector<T, ara::core::pmr::polymorphic_allocator<T>>;

/// @brief  Type alias for ara::core::Map type with polymorphic memory resource
/// To be used with the correct memory pool resource:
/// - for exm-daemon use the DaemonMemoryPool from deliverables/src/utils/inc/utils/DaemonMemoryPool.hpp
/// - for exm-stateclient-lib use the ExecStateClientMemoryPool from
/// deliverables/src/ara_exec_state_client/inc/ara_exec_state_client/MemoryPool.hpp
/// - for exm-processstate-client-lib use the PscMemoryPool from deliverables/src/process_state_client/inc/exm/psc/MemoryPool.hpp
template <class Key, class T, class Compare = std::less<Key>>
using PmrMap = ara::core::Map<Key, T, Compare, ara::core::pmr::polymorphic_allocator<std::pair<const Key, T>>>;

template <class T, class MemoryPool>
class PoolAllocator
{
public:
    using value_type = T;

    // Default constructor.
    PoolAllocator() = default;
    /// Copy constructor.
    PoolAllocator(const PoolAllocator&) = default;
    /// Move constructor.
    PoolAllocator(PoolAllocator&&) = default;
    /// Copy assignment.
    PoolAllocator& operator=(const PoolAllocator&) = delete;
    /// Move assignment.
    PoolAllocator& operator=(PoolAllocator&&) = delete;
    // Default virtual destructor.
    virtual ~PoolAllocator() = default;

    template <class U>
    /* RULECHECKER_comment(2,1, check_cheap_to_copy_in_parameter, "required parameter is passed by const reference, so
       it's cheap to copy and doesn't impact performance", true_no_defect); */
    constexpr PoolAllocator(const PoolAllocator<U, MemoryPool>&) noexcept
    {
    }
    static T* allocate(std::size_t n)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Cannot be violated in pratical context
        void* p{MemoryPool::get().allocate(n * sizeof(T))};
        /* RULECHECKER_comment(2, 1, check_cast_pointer_void, "underlying data is untyped (void*), casting is needed
           becasue the result is typed (T*)", true_no_defect); */
        return static_cast<T*>(p);
    }
    static void deallocate(T* p, std::size_t n) noexcept
    {
        (void)n;
        MemoryPool::get().deallocate(p);
    }
};

template <class T, class MemoryPool>
class PoolDeleter
{
public:
    /* RULECHECKER_comment(2,1, check_member_function_missing_const, "it performs non-const operations", false); */
    // coverity[autosar_cpp14_a8_4_10_violation] cannot be solved because a pointer is needed here
    void operator()(T* b)
    {
        b->~T();
        PoolAllocator<T, MemoryPool>().deallocate(b, 1U);
    }
};

template <class _Tp, class MemoryPoolName>
using PmrUniquePtr = std::unique_ptr<_Tp, PoolDeleter<_Tp, MemoryPoolName>>;

template <typename _Tp, typename MemoryPoolName, typename... _Args>
std::unique_ptr<_Tp, PoolDeleter<_Tp, MemoryPoolName>> exm_make_unique(_Args&&... __args)
{
    std::unique_ptr<_Tp, PoolDeleter<_Tp, MemoryPoolName>> result{
            std::unique_ptr<_Tp, PoolDeleter<_Tp, MemoryPoolName>>(PoolAllocator<_Tp, MemoryPoolName>().allocate(1U))};
    // pointer is always valid here. In case of allocation fails, an abort will be raised.
    static_cast<void>(new (result.get()) _Tp(std::forward<_Args>(__args)...));
    return result;
}

} // namespace utils
} // namespace exm

#endif
