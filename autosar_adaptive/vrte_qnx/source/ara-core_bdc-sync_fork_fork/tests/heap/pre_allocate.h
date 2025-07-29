// ===========================================================================
// C O P Y R I G H T
// ---------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the
// communication of its contents to others without express authorization is
// prohibited. Offenders will be held liable for the payment of damages. All
// rights reserved in the event of the grant of a patent, utility model or
// design.
// ===========================================================================
//
/// @file pre_allocate.h
/// @note Usage
///              
///       Ensure that LD_PRELOAD is set:
///             export LD_PRELOAD="/path/to/libban_heap.so /path/to/libprea_allocate.so"

//======================================================================================

#ifndef PRE_ALLOCATE_H_
#define PRE_ALLOCATE_H_

#include "ara/core/pmr/safe_memory_resource.h"

namespace ara {
namespace core {
namespace heap {

/// @brief Memory pool
/// @tparam T type
/// @tparam Tag Tag of memory pool
/// @note see C++ named requirements: Allocator 
template<class T, class Tag>
class PoolAllocator
{
    public:
        typedef T value_type; 
        typedef typename ara::core::pmr::GlobalSafeMemoryPool<Tag> TaggedMemoryPool ; // <--- this is the memory pool going to be used by PoolAllocator
        PoolAllocator() = default; 
        template<class U>
        constexpr PoolAllocator(const PoolAllocator<U, Tag>&) noexcept {} 
        T* allocate(std::size_t n) { 
            auto p = TaggedMemoryPool::get().allocate(n*sizeof(T));
            return static_cast<T*>(p);
        }

        void deallocate(T* p, std::size_t ) noexcept { 

            TaggedMemoryPool::get().deallocate(p);
        }
};

template<class T, class U, class Tag>
bool operator==(const PoolAllocator <T, Tag>& , const PoolAllocator <U, Tag>& ) { 
    return true; 
}

template<class T, class U, class Tag>
bool operator!=(const PoolAllocator <T, Tag>& , const PoolAllocator <U, Tag>& ) { return false; }


class PoolTag {};

}  // namespace heap
}  // namespace core
}  // namespace ara

#endif // PRE_ALLOCATE_H_
