// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/ipc/lib/fun/memory.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCMS_IPC__UCM_IPC_LIB_FUN__MEMORY_H_
#define UCMS_IPC__UCM_IPC_LIB_FUN__MEMORY_H_

#ifdef __linux__
#include <cstdint>
#include <cstdlib>
#include <unistd.h>
#include <execinfo.h>
#endif

// RULECHECKER_comment(1, 7, check_pragma_usage, "suppressed warning as error from imported files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wmissing-braces"
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#include <ara/core/pmr/memory_resource.h>
#include <ara/core/pmr/safe_memory_resource.h>
#pragma GCC diagnostic pop

#include "ucm/ipc/lib/fun/cpputils.h"
#include "ucm/ucms-ipc-config.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc {
namespace lib {
namespace fun {

#ifdef UCMS_IPC_PMR_ALLOCATOR
namespace mem {

namespace internal {
class MemoryPoolUcmsIpc
{};
}  // namespace internal

/// @brief Accessor to a named memory pool
/// @tparam T  type
/// @tparam Tag  Tag of GlobalSafeMemoryPool
/// @note Usable for types accepting an allocator as template argument
/// following the C++ named requirements for Allocator
template <class T, class Tag>
class PoolAllocator
{
public:
    using value_type = T;

    using TaggedMemoryPool =
        typename ::ara::core::pmr::GlobalSafeMemoryPool<Tag>;

    PoolAllocator() = default;

    template <class U>
    constexpr PoolAllocator(const PoolAllocator<U, Tag>&) noexcept
    {}

    T* allocate(std::size_t n)
    {
        std::size_t res{0U};
        static_cast<void>(fun::mul_overflow(n, sizeof(T), &res));
        // will abort if no memory can be allocated
        auto p{TaggedMemoryPool::get().allocate(res)};
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "AZB-67885 - The use of reinterpret_cast does not lead to a foreseeable safety risk", false);
        return fun::launder(reinterpret_cast<T*>(p));
    }

    void deallocate(T* p, std::size_t) noexcept
    {
        TaggedMemoryPool::get().deallocate(p);
    }
};

template <class T, class U, class Tag>
bool operator==(const PoolAllocator<T, Tag>&, const PoolAllocator<U, Tag>&)
{
    return true;
}

template <class T, class U, class Tag>
bool operator!=(const PoolAllocator<T, Tag>&, const PoolAllocator<U, Tag>&)
{
    return false;
}

using MemoryPoolUcmsIpc = mem::internal::MemoryPoolUcmsIpc;

}  // namespace mem
#endif  // UCMS_IPC_PMR_ALLOCATOR

void ucm_mem_init(std::size_t capacity =
                      static_cast<std::size_t>(UCMS_IPC_LIB_ALLOCATOR_SIZE));
void ucm_mem_fini();

}  // namespace fun
}  // namespace lib
}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_IPC__UCM_IPC_LIB_FUN__MEMORY_H_
