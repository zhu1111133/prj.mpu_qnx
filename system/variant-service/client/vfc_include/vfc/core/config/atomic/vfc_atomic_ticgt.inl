/// @copyright (C) 2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.

#ifndef RB_VFC_ATOMIC_TICGT_INL_INCLUDED
#define RB_VFC_ATOMIC_TICGT_INL_INCLUDED

#if !defined(VFC_COMPILER_TICCS)
    static_assert(false, "A _ticgt.inl included not using TICGT");
#endif


namespace vfc
{
namespace intern
{
    inline bool compare_exchange_weak_intern( uint32_t& memory, uint32_t& expected, uint32_t& desired )
    {
        // According to TI's C6000 Embedded Application Binary Interface
        // documentation (available here: https://www.ti.com/lit/pdf/sprab89)
        // function parameters with size less or equal than 32bit are passed
        // in the registers A4, B4, A6, B6, A8, B8, A10, B10, A12, B12.
        // This means:
        // memory   in A4
        // expected in B4
        // desired  in A6

        // the instructions for atomic operations need B Registers so we need
        // so we need to move A6 and A4 to B5 & B7
        __asm volatile(
            "           MV       .L2X      A6,B7           ; move desired to B7\n"
            "           MV       .L2X      A4,B5           ; move memory to B5\n"
        );

        // atomic operations as described in https://www.ti.com/lit/pdf/SPRU732
        __asm volatile(
            "cas:                                          ; here with memory in B5          \n"
            "                                              ; old (expected) value in B4      \n"
            "                                              ; and new (desired) value in B7   \n"
            "           LL                 *B5,B6          ; load−linked, lock location      \n"
            "           NOP                4                                                 \n"
            "           CMPEQ              B6,B4,B2        ; compare with expected value     \n"
            "   [!B2]   B return_FALSE                     ; fail because not equal to old   \n"
            "   [B2]    SL                 B7,*B8          ; update value to store           \n"
            "           NOP                4                                                 \n"
            "           CMTL               *B8,B1          ; Commit the stored value         \n"
            "           NOP                4               ;                                 \n"
            "   [!B1]   BNOP               cas,5           ; commit failed so try again      \n"
            "           NOP                4               ;                                 \n"
            "           MVK      .S1       1,A4            ; return true in A4               \n"
            "           RETNOP             B3,5            ;                                 \n"
            "return_FALSE:                                 ;                                 \n"
            "           ZERO     .L1       A4              ;                                 \n"
            "           RETNOP             B3,5            ; return false in A4              \n"
        );

        return false; // unused statement as the inline assembly already does the return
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
AtomicOps<uint32_t>::exchange( uint32_t& memory, uint32_t desired, vfc::EMemoryOrder order )
{
    return intern::compare_exchange_weak_intern(memory, memory, desired);
}


template<> inline void Fence<DummyType>::seqCst()
{
    _mfence();
}

template<> inline void Fence<DummyType>::acqRel()
{
    Fence<>::seqCst();
}

} // namespace intern
} // namespace vfc
#endif // RB_VFC_ATOMIC_TICGT_INL_INCLUDED
