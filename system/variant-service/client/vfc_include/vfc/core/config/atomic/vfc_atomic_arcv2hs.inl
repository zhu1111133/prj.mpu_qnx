/// @copyright (C) 2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.

#ifndef RB_VFC_ATOMIC_TICGT_INL_INCLUDED
#define RB_VFC_ATOMIC_TICGT_INL_INCLUDED

#include "vfc/core/vfc_math.hpp"

#if defined(VFC_PROCESSOR_AV2HS_CORE4)
    #include <arc/arc_intrinsics.h>
#endif

#if !defined(VFC_COMPILER_CCARC)
    static_assert(false, "A _arcv2hs.inl included not using CCARC compiler");
#endif


namespace vfc
{
namespace intern
{
    inline bool compare_exchange_weak_intern( uint32_t& memory, uint32_t& expected, uint32_t& desired )
    {
        // From MetaWare C/C++ Programmer's Guide Example 18-15 "Using GCC __asm__ in an Atomic Exchange with Memory"

        static_assert(sizeof(long)>=sizeof(uint32_t),"unsigned long should be able to hold uint32_t");

        unsigned long with = desired;
        volatile void *ptr = reinterpret_cast<void*>(&memory);

        _dsync();
        if (vfc::isEqual(memory, expected))
        {
            // uses assembly command EX b,[c] - atomic exchange
            __asm__ volatile (" ex %0, [%1]"
            : "=r" (with),"=r"(ptr)
            : "0" (with), "1" (ptr)
            : "memory" );

            return true;
        }
        else
        {
            expected = memory;
            return false;
        }
    }


template<>
inline bool
AtomicOps<uint32_t>::compare_exchange_weak( uint32_t& memory, uint32_t& expected, uint32_t desired,
                                            vfc::EMemoryOrder, vfc::EMemoryOrder)
{
    return compare_exchange_weak_intern(memory, expected, desired);
}


template<>
inline uint32_t
AtomicOps<uint32_t>::exchange( uint32_t& memory, uint32_t desired, vfc::EMemoryOrder)
{
    const uint32_t old = memory;
    const bool ret = intern::compare_exchange_weak_intern(memory, memory, desired);
    vfc::nop(ret);
    return old;
}


template<> inline void Fence<DummyType>::seqCst()
{
    _dsync();
}

template<> inline void Fence<DummyType>::acqRel()
{
    Fence<>::seqCst();
}

} // namespace intern
} // namespace vfc
#endif // RB_VFC_ATOMIC_TICGT_INL_INCLUDED
