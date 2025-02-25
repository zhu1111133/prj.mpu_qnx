/// @copyright (C) 2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.

#ifndef RB_VFC_ATOMIC_SCA_INL_INCLUDED
#define RB_VFC_ATOMIC_SCA_INL_INCLUDED

static_assert(RB_BUILD_SCA(), "This file is just to be included during static code analysis.");


namespace vfc { namespace intern {
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


/// For static code analysis thread-safety and atomic operations are not needed.
/// It just has to understand the code and be able follow the data.

namespace pseudo
{
    template< typename ValType >
    bool compare_exchange_weak( ValType& memory, ValType& expected, ValType desired )
    {
        const ValType prev = memory;
        if( prev == expected )
        {
            memory = desired;
            return true;
        }
        else
        {
            expected = prev;
            return false;
        }
    }

    template< typename ValType >
    ValType exchange( ValType& memory, ValType desired )
    {
        const ValType prev = memory;
        memory = desired;
        return prev;
    }
} // NS pseudo


template<>
inline bool
AtomicOps<uint32_t>::compare_exchange_weak( uint32_t& memory, uint32_t& expected, uint32_t desired,
                                            vfc::EMemoryOrder /*successOrder*/, vfc::EMemoryOrder /*failureOrder*/ )
{
    return pseudo::compare_exchange_weak(memory, expected, desired);
}


template<>
inline bool
AtomicOps<uint64_t>::compare_exchange_weak( uint64_t& memory, uint64_t& expected, uint64_t desired,
                                            vfc::EMemoryOrder /*successOrder*/, vfc::EMemoryOrder /*failureOrder*/ )
{
    return pseudo::compare_exchange_weak(memory, expected, desired);
}


template<>
inline uint32_t
AtomicOps<uint32_t>::exchange( uint32_t& memory, uint32_t desired, vfc::EMemoryOrder /* order */ )
{
    return pseudo::exchange(memory, desired);
}


template<>
inline uint64_t
AtomicOps<uint64_t>::exchange( uint64_t& memory, uint64_t desired, vfc::EMemoryOrder /* order */ )
{
    return pseudo::exchange(memory, desired);
}


template<>
inline void
AtomicOps<uint32_t>::storeRelease( uint32_t& memory, uint32_t val )
{
    memory = val;
}


template<>
inline void
AtomicOps<uint64_t>::storeRelease( uint64_t& memory, uint64_t val )
{
    memory = val;
}


template<>
inline void
AtomicOps<uint32_t>::storeSeqCst( uint32_t& memory, uint32_t val )
{
    memory = val;
}


template<>
inline void
AtomicOps<uint64_t>::storeSeqCst( uint64_t& memory, uint64_t val )
{
    memory = val;
}


template<>
inline uint32_t
AtomicOps<uint32_t>::loadAcquire( const uint32_t& memory )
{
    return memory;
}


template<>
inline uint64_t
AtomicOps<uint64_t>::loadAcquire( const uint64_t& memory )
{
    return memory;
}


template<>
inline uint32_t
AtomicOps<uint32_t>::loadSeqCst( const uint32_t& memory )
{
    return memory;
}


template<>
inline uint64_t
AtomicOps<uint64_t>::loadSeqCst( const uint64_t& memory )
{
    return memory;
}


template<> inline void Fence<DummyType>::seqCst()
{
    // No fences needed for SCA
}


template<> inline void Fence<DummyType>::acqRel()
{
    // No fences needed for SCA
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
}} // NS vfc::intern

#endif // RB_VFC_ATOMIC_SCA_INL_INCLUDED
