///=============================================================================
/// @copyright Copyright (c) 2006-2020 Robert Bosch GmbH. All rights reserved.
/// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
/// distribution is an offensive act against international law and may be
/// prosecuted under federal law. Its content is company confidential.
/// @brief
///=============================================================================

#ifndef RB_VFC_LINEARHEAP_INL_INCLUDED
#define RB_VFC_LINEARHEAP_INL_INCLUDED

//libc includes
#include <string.h>                      // used for memset() // PRQA S 1014 # Technical debt L4 id=00c183c0d3808ac045ab-8ee5ec0e5489a00a

// vfc includes
#include "vfc/core/vfc_assert.hpp"      // used for VFC_ASSERT2(), VFC_REQUIRE()
#include "vfc/core/vfc_util.hpp"        // used for safePointerCompareSmallerEqual

template <vfc::int32_t SizeValue, vfc::int32_t AlignValue>
inline
vfc::TLinearHeap<SizeValue, AlignValue>::TLinearHeap(void)
: m_storage() // this default c'tor does not initialize the member of TAlignedStorage
, m_brk(static_cast<char_t*>(m_storage.begin()))
, m_allocated(0)
{

}

template <vfc::int32_t SizeValue, vfc::int32_t AlignValue>
inline
vfc::TLinearHeap<SizeValue, AlignValue>::~TLinearHeap(void) VFC_UNITTEST_THROWING_DESTRUCTOR // PRQA S 2045 # Technical debt L2 id=00dd1e03ef939a664622-cd918a8bd09c211d
{
    VFC_ENSURE2( 0 == m_allocated, "Possible memory leakage in TLinearHeap<>~LinearHeap()" );
}

template <vfc::int32_t SizeValue, vfc::int32_t AlignValue>
inline
void*    vfc::TLinearHeap<SizeValue, AlignValue>::malloc    (size_type f_count)
{
    VFC_REQUIRE2(0 < f_count, "The number of bytes to allocate should be a positive number");

    // In case we are not building in debug mode, simply return and do nothing in case the number of bytes to allocate is 0
    if (f_count == 0)
    {
        return nullptr; // PRQA S 2880 # Technical debt L2 id=00e41d705181c2a843fb-a68237d2ae334a23
    }

    // this is a pre-condition which can be checked by caller -> assert()
    // because we are implementing a memory allocation function we return a nullptr instead
    if (max_size() < f_count)
    {
        return nullptr;
    }

    // calculate alignment
    size_t  aligned_count   = vfc::alignUp(f_count, AlignValue); // PRQA S 3000 # Technical debt L2 id=00c154fbc2867d6e4a0b-35728a2538b71697

    // save break pointer
    void*   old_brk         = static_cast<void*>(m_brk);

    // according UNIX definition of sbrk, a new block is cleared
    ::memset(old_brk,0,f_count); // PRQA S 3803 # Technical debt L2 id=00c1cc314c6aef7e4213-83e74ac4cb3e9358 // PRQA S 3000 # Technical debt L2 id=00c1c4b18b418a7f4ae4-613cb5446ad6f265

    // adjust allocation counter
    m_allocated += f_count;

    // adjust sbrk
    m_brk       += aligned_count; // PRQA S 3705 # Technical debt L2 id=0158dd2033100531403e-658801485ca35334

    // returns saved sbrk
    return old_brk;
}

template <vfc::int32_t SizeValue, vfc::int32_t AlignValue>
inline
void    vfc::TLinearHeap<SizeValue, AlignValue>::free    (void* f_memblock_vp, size_type f_count)
{
    VFC_REQUIRE2(0 < f_count, "The number of bytes to free should be a positive number");
    VFC_REQUIRE2(nullptr != f_memblock_vp, "The pointer to the memory to free should not be a nullptr");

    // In case we are not building in debug mode, simply return and do nothing in case the number of bytes to free is 0
    if (f_count == 0)
    {
        return; // PRQA S 2880 # Technical debt L2 id=00e436c6feadddd54cae-30e69929267491ad
    }

    char_t* memblock_cp = static_cast<char_t*>(f_memblock_vp);
    size_t aligned_count = vfc::alignUp(f_count, AlignValue); // PRQA S 3000 # Technical debt L2 id=00c1ef533e9611804cb3-35728a2538b71697

    // Check that pointer f_memblock_vp and size f_count are identical to the parameters of the last malloc.
    VFC_REQUIRE2((memblock_cp + aligned_count) == m_brk, // PRQA S 3705 # Technical debt L2 id=00c10cad06f2941545ab-fd985fee14933457
                "The pointer and size to free must be identical to the parameters of the last allocation for this heap instance");

    // Decrement allocation count
    m_allocated -= f_count;

    // Reclaim the memory from the heap in case the free call was done in the proper order.
    // This is done as a fail safe in case the class is miss used. That is, if the user disables assertions and does not realize that
    // they are calling free in the wrong order, we prefer to have the linear heap run out of memory for new mallocs, than to have a
    // malloc call after an out-of-order free result in memory corruption.
    if ((memblock_cp + aligned_count) == m_brk) // PRQA S 3705 # Technical debt L2 id=00c1f543df671e374571-dde9a7aadaae5706
    {
        m_brk -= aligned_count; // PRQA S 3705 # Technical debt L2 id=0158e67ada3cd32a48f7-83e92181e8247dc2
    }
}

template <vfc::int32_t SizeValue, vfc::int32_t AlignValue>
inline
typename vfc::TLinearHeap<SizeValue, AlignValue>::size_type
vfc::TLinearHeap<SizeValue, AlignValue>::max_size    (void) const
{
    const char_t* end_p = static_cast<const char_t*>(m_storage.end());

    VFC_ASSERT2(intern::safePointerCompareSmallerEqual(m_brk, end_p), "The break pointer is outside of the given heap instance.");

    // qacpp-3705-R1: Providing memory management.

    // qacpp-2668: The `end_p` and `m_brk` pointers come from the same array `m_storage`, which is ensured in the `free` function.
    // Since it is ensured that the pointers come from our array, the size is calculated by subtraction.
    return static_cast<size_type>(end_p - m_brk); // PRQA S 3705 # R1 // PRQA S 2668
}

template <vfc::int32_t SizeValue, vfc::int32_t AlignValue>
inline
vfc::float32_t    vfc::TLinearHeap<SizeValue, AlignValue>::fragmentation    (void)    const
{
    const int32_t  used = Size-max_size();

    if (0 != used)
    {
        return 1.F-static_cast<float32_t>(allocated_size())/used; // PRQA S 3011 # Technical debt L4 id=00c10ef9d0a16e224bb3-2dbdfbe90593c914
    }
    else
    {
        return 0.;
    }
}

#endif //RB_VFC_LINEARHEAP_INL_INCLUDED
