/// @copyright Copyright (C) 2007-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains the implementation of class TFixedMemPoolAllocator.
/// @author dkn2kor

#ifndef VFC_FIXEDMEMPOOL_ALLOCATOR_INL_INCLUDED
#define VFC_FIXEDMEMPOOL_ALLOCATOR_INL_INCLUDED

#include <new>                      // used for placement new()
#include "vfc/core/vfc_assert.hpp"  // used for VFC_ASSERT(), VFC_REQUIRE(), VFC_ENSURE()

template <class ValueType, vfc::int32_t SizeValue>
inline
vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::TFixedMemPoolAllocator(void) // PRQA S 2628 # Technical debt L2 id=00c138ac5e0fe48d472a-7cdc8d83692e7af3
: m_memPool()
{
    // intentionally left blank
}

template <class ValueType, vfc::int32_t SizeValue>
inline
void    vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::deallocate  (pointer f_ptr, size_type VFC_USE_VAR_ONLY_IN_ASSERTION(f_count))
{
    VFC_REQUIRE(1 == f_count);
    VFC_REQUIRE(nullptr != f_ptr);
    m_memPool.free(f_ptr);
}

template <class ValueType, vfc::int32_t SizeValue>
inline
typename vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::pointer
vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::allocate    (size_type VFC_USE_VAR_ONLY_IN_ASSERTION(f_count))
{
    VFC_REQUIRE(1 == f_count);

    value_type* const currPtr_p = static_cast<value_type*>(m_memPool.malloc(ElementSize)); // PRQA S 3038 # Technical debt L2 id=01c03b35d5a8f74a4ac3-d2386ae98ff15532 // PRQA S 3103 # Technical debt L2 id=01c058136c332a3d4d8b-19f029cb1722d824

    return currPtr_p;
}

template <class ValueType, vfc::int32_t SizeValue>
inline
typename vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::pointer
vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::allocate    (size_type f_count, const void*)
{
    return (allocate(f_count));
}

template <class ValueType, vfc::int32_t SizeValue>
inline
typename vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::pointer
vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::getBasePointer()
{
    // qacpp-3038-R2: Allocator use-case, alignment requirement of target type is ensured.
    return static_cast<pointer>(m_memPool.getBasePointer()); // PRQA S 3038 # R2
}

template <class ValueType, vfc::int32_t SizeValue>
inline
typename vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::const_pointer
vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::getBasePointer() const
{
    // qacpp-3038-R2: Allocator use-case, alignment requirement of target type is ensured.
    return static_cast<const_pointer>(m_memPool.getBasePointer()); // PRQA S 3103 # Technical debt L2 id=00c16b97de3c09574fc2-087adcd479b4834d // PRQA S 3038 # R2
}

template <class ValueType, vfc::int32_t SizeValue>
inline
typename vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::size_type
vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::max_size    (void)          const // PRQA S 4212 # Technical debt L2 id=00c18a16173545154131-e987fd226b89e715
{
    //return value of max_size() is constant at runtime
    return static_cast<size_type>(SizeValue);
}

template <class ValueType, vfc::int32_t SizeValue>
inline
typename vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::size_type
vfc::TFixedMemPoolAllocator<ValueType,SizeValue>::num_free_items(void)          const
{
    return static_cast<size_type>(SizeValue-m_memPool.getUsedChunks());
}

#endif //VFC_FIXEDMEMPOOL_ALLOCATOR_INL_INCLUDED
