//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/ipc/lib/fun/memory/ucm/ipc/lib/fun/memory.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCMS_IPC__UCM_IPC_LIB_FUN__MEMORY_H_
#define UCMS_IPC__UCM_IPC_LIB_FUN__MEMORY_H_

#ifdef __linux__
#include <stdio.h>
#include <stdlib.h>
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
    typedef T value_type;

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
        auto p{TaggedMemoryPool::get().allocate(res)};
        //report(p, n);
        return fun::launder(reinterpret_cast<T*>(p));
    }

    void deallocate(T* p, std::size_t n) noexcept
    {
        //report(p, n, 0);
        (void)p, (void)n;
        TaggedMemoryPool::get().deallocate(p);
    }

private:
#if 0
    // for demonstration purposes only
    void report(void* p, std::size_t n, bool alloc = true) const
    {
                std::cout << (alloc ? "Alloc: " : "Dealloc: ") << sizeof(T) * n
                  << " bytes at " << std::hex << std::showbase
                  << reinterpret_cast<void*>(p) << std::dec << std::endl;
            }
#endif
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

inline void ucm_mem_init(std::size_t capacity = static_cast<std::size_t>(
                             UCMS_IPC_LIB_ALLOCATOR_SIZE))
{
#ifdef UCMS_IPC_PMR_ALLOCATOR
    ::ara::core::pmr::GlobalSafeMemoryPool<mem::MemoryPoolUcmsIpc>::get()
        .initialize(capacity);
#else
    (void)capacity;
#endif
}

inline void ucm_mem_fini()
{
#ifdef UCMS_IPC_PMR_ALLOCATOR
    ::ara::core::pmr::GlobalSafeMemoryPool<mem::MemoryPoolUcmsIpc>::get()
        .deinitialize();
#else
#endif
}

}  // namespace fun
}  // namespace lib
}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_IPC__UCM_IPC_LIB_FUN__MEMORY_H_
