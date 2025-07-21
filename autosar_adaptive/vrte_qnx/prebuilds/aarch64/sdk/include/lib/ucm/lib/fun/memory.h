//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/memory.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCMS_PLATFORM__UCM_LIB_FUN__MEMORY_H_
#define UCMS_PLATFORM__UCM_LIB_FUN__MEMORY_H_

#ifdef __linux__
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <execinfo.h>
#endif

// RULECHECKER_comment(1, 5, check_pragma_usage, "suppressed warnings from imported files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wmissing-braces"
#include <ara/core/pmr/memory_resource.h>
#pragma GCC diagnostic pop

#include <ara/core/pmr/safe_memory_resource.h>


#include "ucm/lib/fun/abort.h"
#include "ucm/lib/fun/cpputils.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

#ifdef UCMS_TLSF_ALLOCATOR
namespace mem {

namespace internal {
class MemoryPoolName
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

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#   pragma CTC ANNOTATION This code cannot be covered in tests. The pointer can nevere be null and the function abort() terminates the program.
#   pragma CTC SKIP
#endif
        if (p == nullptr) {


            abort("Failed to allocate memory!");

        }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#   pragma CTC ENDSKIP
#endif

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

using MemoryPoolName = mem::internal::MemoryPoolName;

}  // namespace mem
#endif  // UCMS_TLSF_ALLOCATOR

void ucm_mem_init(std::size_t capacity = 16777216U) noexcept;
void ucm_mem_fini() noexcept;
bool ucm_mem_initialized() noexcept;
std::size_t ucm_mem_free() noexcept;
std::size_t ucm_mem_busy() noexcept;

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FUN__MEMORY_H_
