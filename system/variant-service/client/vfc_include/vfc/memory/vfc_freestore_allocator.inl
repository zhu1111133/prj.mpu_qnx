/// @copyright Copyright (C) 2007-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file vfc_freestore_allocator.inl
/// @brief Generic heap allocator for objects of class ValueType.

#ifndef VFC_FREESTORE_ALLOCATOR_INL_INCLUDED
#define VFC_FREESTORE_ALLOCATOR_INL_INCLUDED

// libc
#include <new>  // used for operator new()

// core
#include "vfc/core/vfc_assert.hpp" // used for VFC_REQUIRE
#include "vfc/core/vfc_util.hpp" // used for nop()
#include "vfc/core/vfc_limits.hpp" // used for numeric_limits

template<class ValueType>
inline
typename vfc::TFreeStoreAllocator<ValueType>::pointer
vfc::TFreeStoreAllocator<ValueType>::address(reference f_arg)
{
    return (&f_arg);
}

template<class ValueType>
inline
typename vfc::TFreeStoreAllocator<ValueType>::const_pointer
vfc::TFreeStoreAllocator<ValueType>::address(const_reference f_arg)
{
    return (&f_arg); // PRQA S 4624 # Technical debt L2 id=00c190dfab846ce6458d-0a3efe2daf50a548
}

template<class ValueType>
inline
typename vfc::TFreeStoreAllocator<ValueType>::pointer
vfc::TFreeStoreAllocator<ValueType>::allocate(size_type f_count)
{
#ifdef VFC_ENABLE_MALLOC
    return static_cast<value_type*>(operator new(f_count * static_cast<size_type>(sizeof(value_type)))); // Warning qacpp-5118 - This warning should not occur when compiling target code // PRQA S 3038 # Technical debt L2 id=00c1deb3d5f52feb427a-6cce15b9c6c22ed5 // PRQA S 3103 # Technical debt L2 id=00c1f3efbe33e1264876-398fa7f15558d63b // PRQA S 3000 # Technical debt L2 id=00c1add91dd7f1f54108-65664cc103d0a325
#else
    vfc::nop(f_count);
    return 0;
#endif
}

template<class ValueType>
inline
typename vfc::TFreeStoreAllocator<ValueType>::pointer
vfc::TFreeStoreAllocator<ValueType>::allocate(size_type f_count, const void *)
{
    // ignoring allocation hint
    return (allocate(f_count));
}

template<class ValueType>
inline
void
vfc::TFreeStoreAllocator<ValueType>::construct(pointer f_ptr, const ValueType& f_arg)
{
    VFC_REQUIRE( nullptr != f_ptr );

    new (static_cast<void*>(f_ptr)) value_type(f_arg); // PRQA S 3128 # Technical debt L2 id=00c1c13baa248c734677-426de5e846e6ef76
}

template<class ValueType>
inline
void
vfc::TFreeStoreAllocator<ValueType>::destroy(pointer f_ptr)
{
    VFC_REQUIRE( nullptr != f_ptr );
    if (nullptr != f_ptr)
    {
        f_ptr->~value_type(); // PRQA S 3804 # Technical debt L2 id=00c1d3af406fe4b24c61-8ed3ebc23e026031
    }
}

template<class ValueType>
inline
void
vfc::TFreeStoreAllocator<ValueType>::deallocate(pointer f_ptr, size_type)
{
#ifdef VFC_ENABLE_MALLOC
    operator delete(f_ptr); // Warning qacpp-5118 - This warning should not occur when compiling target code // PRQA S 2721 # Technical debt L5 id=015857a6d5faab8e4586-007a4c7bade89a79
#else
    vfc::nop(f_ptr);
#endif
}

template<class ValueType>
inline
typename vfc::TFreeStoreAllocator<ValueType>::size_type
vfc::TFreeStoreAllocator<ValueType>::max_size()
{
    return (stlalias::numeric_limits<size_type>::max)() / sizeof (ValueType);
}

#endif //VFC_FREESTORE_ALLOCATOR_INL_INCLUDED
