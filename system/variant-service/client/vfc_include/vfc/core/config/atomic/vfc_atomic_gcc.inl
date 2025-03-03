/// @copyright (C) 2018-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.

#ifndef RB_VFC_ATOMIC_GCC_INL_INCLUDED
#define RB_VFC_ATOMIC_GCC_INL_INCLUDED

#if !defined(VFC_COMPILER_GCC)
    static_assert(false, "A _gcc.inl included not using GCC.");
#endif


namespace vfc { namespace intern {
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


template<>
inline bool
AtomicOps<uint32_t>::compare_exchange_weak( uint32_t& memory, uint32_t& expected, uint32_t desired,
                                            vfc::EMemoryOrder successOrder, vfc::EMemoryOrder failureOrder )
{
    // https://gcc.gnu.org/onlinedocs/gcc/_005f_005fatomic-Builtins.html
    // bool __atomic_compare_exchange_n (type *ptr, type *expected, type desired, bool weak, int success_memorder, int failure_memorder)
    return __atomic_compare_exchange_n(&memory, &expected, desired, true, successOrder, failureOrder);
}


template<>
inline bool
AtomicOps<uint64_t>::compare_exchange_weak( uint64_t& memory, uint64_t& expected, uint64_t desired,
                                            vfc::EMemoryOrder successOrder, vfc::EMemoryOrder failureOrder )
{
    // https://gcc.gnu.org/onlinedocs/gcc/_005f_005fatomic-Builtins.html
    // bool __atomic_compare_exchange_n (type *ptr, type *expected, type desired, bool weak, int success_memorder, int failure_memorder)
    return __atomic_compare_exchange_n(&memory, &expected, desired, true, successOrder, failureOrder);
}


template<>
inline uint32_t
AtomicOps<uint32_t>::exchange( uint32_t& memory, uint32_t desired, vfc::EMemoryOrder order )
{
    // https://gcc.gnu.org/onlinedocs/gcc/_005f_005fatomic-Builtins.html
    // type __atomic_exchange_n (type *ptr, type val, int memorder)
    return __atomic_exchange_n(&memory, desired, order);
}


template<>
inline uint64_t
AtomicOps<uint64_t>::exchange( uint64_t& memory, uint64_t desired, vfc::EMemoryOrder order )
{
    // https://gcc.gnu.org/onlinedocs/gcc/_005f_005fatomic-Builtins.html
    // type __atomic_exchange_n (type *ptr, type val, int memorder)
    return __atomic_exchange_n(&memory, desired, order);
}

#if defined (VFC_PLATFORM_IVS_ARM) \
    || defined (VFC_PLATFORM_IVS_ARM64) \
    || ((defined (VFC_PLATFORM_LINUX) || defined (VFC_PLATFORM_CYGWIN)) && (defined (VFC_PROCESSOR_ARM) || defined (VFC_PROCESSOR_ARM64)))
    template<> inline void Fence<DummyType>::seqCst()
    {
        // ARM A32 and T32 Instruction DMB 'Data Memory Barrier'.
        // DMB{cond} {option}
        // 'cond' is optional condition code.
        // 'option' is an optional limitation on the operation of the hint.
        // SY: Full system barrier operation. This is the default and can be omitted.
        // Note: gcc-10 needs "SY" to be given explicitly for aarch64.
        __asm volatile ("dmb sy" ::: "memory");
    }
#elif defined (VFC_PLATFORM_WIN32) \
    || (defined (VFC_PROCESSOR_IX86_64) && (defined (VFC_PLATFORM_QNX) || defined (VFC_PLATFORM_LINUX) || defined (VFC_PLATFORM_CYGWIN) ) )
    template<> inline void Fence<DummyType>::seqCst()
    {
        __asm volatile ("mfence" ::: "memory");
    }
#elif (defined (VFC_PLATFORM_LINUX) || defined (VFC_PLATFORM_CYGWIN)) && defined (VFC_PROCESSOR_ARMV6)
    template<> inline void Fence<DummyType>::seqCst()
    {
        __asm volatile("mcr p15, 0, %[zero], c7, c10, 5" :: [zero] "r"(0) : "memory");
    }
#elif defined (VFC_PLATFORM_IVS_TRICORE) && defined (VFC_COMPILER_HIGHTEC)
    template<> inline void Fence<DummyType>::seqCst()
    {
        __asm volatile ("dsync");
    }
#endif

#if defined (VFC_PLATFORM_WIN32) \
    || ( defined (VFC_PROCESSOR_IX86_64) && (defined (VFC_PLATFORM_QNX) || defined (VFC_PLATFORM_LINUX) || defined (VFC_PLATFORM_CYGWIN)) )
template<> inline void Fence<DummyType>::acqRel()
{
    // No barrier necessary on x86 target for acq/rel semantics.
}
#else
template<> inline void Fence<DummyType>::acqRel()
{
    Fence<>::seqCst();
}
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
}} // NS vfc::intern

#endif
