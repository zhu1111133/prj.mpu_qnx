/// @copyright Copyright (C) 2006-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.

#ifndef VFC_HASH_INL_INCLUDED
#define VFC_HASH_INL_INCLUDED

#include "vfc/core/vfc_static_assert.hpp"

template<class ValueType>
void vfc::serialHash(vfc::hash_type& f_prevhash, const ValueType& f_nextObjToHash)
{
    const vfc::THash<ValueType> l_hash{};

    // Magic number 0x9E3779B9 is the reciprocal of the golden ratio
    static constexpr vfc::hash_type reciprocalGoldenRatio = 0x9E3779B9U;
    // 1/phi = 0,6180339887 as hexadecimal representation. It is inserted,
    // because the bits within phi are not correlated, to have a random change
    // of each bit, independent of the input seed:
    // qacpp-2921-R1: Loss of leading bits is considered and intended.
    f_prevhash ^= l_hash.operator()(f_nextObjToHash) + reciprocalGoldenRatio + (f_prevhash << 6) + (f_prevhash >> 2); // PRQA S 2921 # R1

    static_assert(static_cast<vfc::size_t>(4) == sizeof(vfc::hash_type), "The implementation is bound to a 32-bit hash type");
}

template<class ValueType>
vfc::hash_type vfc::intern::TGenericContainerHash<ValueType>::operator()(const ValueType& f_val) const
{
    vfc::hash_type hv = 0;
    using Iter = typename ValueType::const_iterator;
    const Iter end  = f_val.end();
    for(Iter it = f_val.begin(); it != end; ++it)
    {
        vfc::serialHash(hv, *it);
    }
    return hv;
}

#endif // VFC_HASH_INL_INCLUDED
