/// @copyright Copyright (C) 2006-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains one allocator class for a fixed-size contiguous memory
///        block and related operators.
/// @author ZVH2HI (CR/AEM)
/// @swcomponent vfc

#ifndef VFC_FIXEDBLOCK_ALLOCATOR_INL_INCLUDED
#define VFC_FIXEDBLOCK_ALLOCATOR_INL_INCLUDED

#include <new>                      // used for placement new()
#include "vfc/core/vfc_assert.hpp"  // used for VFC_ASSERT(), VFC_REQUIRE(), VFC_ENSURE()
#include "vfc/core/vfc_util.hpp"    // used for nop

template <class ValueType, vfc::int32_t SizeValue>
inline
vfc::TFixedBlockAllocator<ValueType,SizeValue>::TFixedBlockAllocator(void)
: m_memblock(), m_brk(begin())
{
    // intentionally left blank
}

template <class ValueType, vfc::int32_t SizeValue>
inline
void vfc::TFixedBlockAllocator<ValueType,SizeValue>::deallocate (pointer const f_ptr, size_type f_count)
{
    VFC_REQUIRE2(0 <= f_count, "f_count must not be negative!");

    // check if pointer lies in our range
    VFC_REQUIRE2(intern::safePointerCompareGreaterEqual(f_ptr, begin()) == true // PRQA S 3705 # Technical debt L2 id=00c16b8432b56601450c-1e67461d49b41d21
        && ((f_ptr+f_count) == m_brk), "f_ptr or count are out of range!");

    // check if the specified memory block is the last allocated block
    if ( (f_ptr + f_count) == m_brk ) // PRQA S 3705 # Technical debt L2 id=00c18cb264d11f6345f7-3ae2d98a7fe54f3e
    {
        // it is, so it is safe to reclaim memory
        m_brk -= f_count; // PRQA S 3705 # Technical debt L2 id=01583118bd6edd6a4e22-6c5fc35625415c07
    }

    VFC_ENSURE(intern::safePointerCompareSmallerEqual(begin(), m_brk) == true);
}

template <class ValueType, vfc::int32_t SizeValue>
inline
typename vfc::TFixedBlockAllocator<ValueType,SizeValue>::pointer
vfc::TFixedBlockAllocator<ValueType,SizeValue>::allocate (size_type f_count)
{
    VFC_REQUIRE2((0 <= f_count), "size_type value must not be negative!");

    // this is a pre-condition which can be checked by caller -> assert()
    // because we are implementing a memory allocation function we return a 0 pointer instead

    // Does not check remaining memoryblocks.
    if (f_count > num_free_items())
    {
        return nullptr;
    }

    // backup brk pointer
    const pointer oldbrk = m_brk;

    // and adjust it to the end of the allocated area
    m_brk += f_count; // PRQA S 3705 # Technical debt L2 id=0158e914cc8c93f84125-c21286640f28b881

    VFC_ENSURE(intern::safePointerCompareGreaterEqual(end(), m_brk) == true);

    return oldbrk;
}

template <class ValueType, vfc::int32_t SizeValue>
inline
typename vfc::TFixedBlockAllocator<ValueType,SizeValue>::pointer
vfc::TFixedBlockAllocator<ValueType,SizeValue>::allocate (size_type f_count, const void*)
{
    return (allocate(f_count));
}

// qacpp-3038-R2: Allocator use-case, alignment requirement of target type is ensured.
template <class ValueType, vfc::int32_t SizeValue>
inline
typename vfc::TFixedBlockAllocator<ValueType,SizeValue>::size_type
vfc::TFixedBlockAllocator<ValueType,SizeValue>::num_free_items(void) const
{
    const_pointer const end_p = static_cast<const_pointer>(m_memblock.end()); // PRQA S 3038 # R2
    VFC_ASSERT2(intern::safePointerCompareSmallerEqual(m_brk, end_p) == true,
                "m_brk is out of the reserved range!");
    return static_cast<size_type>(end_p - m_brk); // PRQA S 2668 # Technical debt L5 id=00c13db88f820e314cca-0375bad056d9433f // PRQA S 3705 # Technical debt L2 id=00c1d5f3e54655484239-b922bcbb2a5bf7ba
}

template <class ValueType, vfc::int32_t SizeValue>
inline
typename vfc::TFixedBlockAllocator<ValueType,SizeValue>::pointer
vfc::TFixedBlockAllocator<ValueType,SizeValue>::begin(void)
{
    return static_cast<pointer>(m_memblock.begin()); // PRQA S 3038 # R2
}

template <class ValueType, vfc::int32_t SizeValue>
inline
typename vfc::TFixedBlockAllocator<ValueType,SizeValue>::const_pointer
vfc::TFixedBlockAllocator<ValueType,SizeValue>::begin(void) const
{
    return static_cast<const_pointer>(m_memblock.begin()); // PRQA S 3038 # R2
}

template <class ValueType, vfc::int32_t SizeValue>
inline
typename vfc::TFixedBlockAllocator<ValueType,SizeValue>::pointer
vfc::TFixedBlockAllocator<ValueType,SizeValue>::end(void)
{
    return static_cast<pointer>(m_memblock.end()); // PRQA S 3038 # R2
}

template <class ValueType, vfc::int32_t SizeValue>
inline
typename vfc::TFixedBlockAllocator<ValueType,SizeValue>::const_pointer
vfc::TFixedBlockAllocator<ValueType,SizeValue>::end(void) const
{
    return static_cast<const_pointer>(m_memblock.end()); // PRQA S 3038 # R2
}

#endif //VFC_FIXEDBLOCK_ALLOCATOR_INL_INCLUDED
