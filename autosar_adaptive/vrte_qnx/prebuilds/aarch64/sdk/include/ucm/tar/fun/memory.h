//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/tar/fun/memory.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_tar_fun

#ifndef UCMS_IPC__UCM_IPC_LIB_FUN__MEMORY_H_
#define UCMS_IPC__UCM_IPC_LIB_FUN__MEMORY_H_

#ifdef __linux__
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <execinfo.h>
#endif

#include <ara/core/pmr/memory_resource.h>
#include <ara/core/pmr/safe_memory_resource.h>

#include "ucm/tar/fun/abort.h"
#include "ucm/tar/fun/cpputils.h"
#include "ucm/ucms-safe-tar-config.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace fun {

#ifdef UCMS_SAFE_TAR_PMR_ALLOCATOR
namespace mem {

namespace internal {
class MemoryPoolUcmsSafeTar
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
        auto p{TaggedMemoryPool::get().allocate(res)};
        //report(p, n);
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "AZB-67885 - The use of reinterpret_cast does not lead to a foreseeable safety risk", false);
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

using MemoryPoolUcmsSafeTar = mem::internal::MemoryPoolUcmsSafeTar;

}  // namespace mem
#endif  // UCMS_SAFE_TAR_PMR_ALLOCATOR

void ucm_mem_init(std::size_t capacity = static_cast<std::size_t>(
                      UCMS_SAFE_TAR_LIB_ALLOCATOR_SIZE));
void ucm_mem_fini();

}  // namespace fun
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_IPC__UCM_IPC_LIB_FUN__MEMORY_H_
