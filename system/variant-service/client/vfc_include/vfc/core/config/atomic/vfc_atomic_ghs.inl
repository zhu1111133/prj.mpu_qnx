/// @copyright (C) 2018-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.

#ifndef RB_VFC_ATOMIC_GHS_INL_INCLUDED
#define RB_VFC_ATOMIC_GHS_INL_INCLUDED

#if !defined(VFC_COMPILER_GHS)
    static_assert(false, "A _ghs.inl included not using Greenhills.");
#endif

#if defined(VFC_PLATFORM_IVS_TRICORE)
    #include <intrinsics.h>
#elif defined(VFC_PLATFORM_RH850)
    #include <ghs_barrier.h>
    #include <v800_ghs.h>
#elif defined(VFC_PLATFORM_IVS_ARM)
    #include <arm_ghs.h>
    #include <ghs_barrier.h>
#endif

namespace vfc { namespace intern {

#if defined(VFC_PLATFORM_IVS_TRICORE)

    template<>
    inline bool
    AtomicOps<uint32_t>::compare_exchange_weak( uint32_t& memory, uint32_t& expected, uint32_t desired,
                                                vfc::EMemoryOrder /*successOrder*/, vfc::EMemoryOrder /*failureOrder*/ )
    {
        // GHS intrinsics, "MULTI: Building Applications for Embedded TriCore" p. 728:
        // int __cmpswapw(int *memword, int value, int cmpval);

        static_assert( sizeof(int)==sizeof(uint32_t), "sizeof(int) is unexpected on Tricore!");

        // We cast because we really want to just have bitpatterns, no conversions!
        int* const mem_int = reinterpret_cast<int*>(&memory);
        const int desired_int = static_cast<int>(desired);
        const int expected_int = static_cast<int>(expected);

        const int mem_before = __cmpswapw(mem_int, desired_int, expected_int);

        if (mem_before == expected_int) {
            return true;
        } else {
            expected = static_cast<uint32_t>(mem_before);
            return false;
        }
    }


    template<>
    inline uint32_t
    AtomicOps<uint32_t>::exchange( uint32_t& memory, uint32_t desired, vfc::EMemoryOrder order )
    {
        // GHS intrinsics, "MULTI: Building Applications for Embedded TriCore" p. 728:
        // int __swapw(int *memword, int value);

        static_assert( sizeof(int)==sizeof(uint32_t), "sizeof(int) is unexpected on Tricore!");

        // We cast because we really want to just have bitpatterns, no conversions!
        int* const mem_int = reinterpret_cast<int*>(&memory);
        const int desired_int = static_cast<int>(desired);

        const int ret = __swapw( mem_int, desired_int );

        return static_cast<uint32_t>(ret);
    }
#elif defined(VFC_PLATFORM_RH850)

    inline int
    compare_exchange_weak_intern(uint32_t& memory, uint32_t& expected, uint32_t desired)
    {
        // GHS intrinsics, "MULTI: Building Applications for Embedded V850 and RH850" p. 838:
        // int __CAXI(int *, int, int);

        static_assert( sizeof(int)==sizeof(uint32_t), "sizeof(int) is unexpected on RH850!");

        // We cast because we really want to just have bitpatterns, no conversions!
        int* const mem_int = reinterpret_cast<int*>(&memory);
        const int desired_int = static_cast<int>(desired);
        const int expected_int = static_cast<int>(expected);

        const int mem_before = __CAXI(mem_int, expected_int, desired_int);

        return static_cast<uint32_t>(mem_before);
    }

    template<>
    inline bool
    AtomicOps<uint32_t>::compare_exchange_weak( uint32_t& memory, uint32_t& expected, uint32_t desired,
                                                vfc::EMemoryOrder /*successOrder*/, vfc::EMemoryOrder /*failureOrder*/ )
    {
        const uint32_t mem_before = compare_exchange_weak_intern(memory, expected, desired);

        if (mem_before == expected) {
            return true;
        } else {
            expected = mem_before;
            return false;
        }
    }

    template<>
    inline uint32_t
    AtomicOps<uint32_t>::exchange(uint32_t& memory, uint32_t desired, vfc::EMemoryOrder order)
    {
        return compare_exchange_weak_intern(memory, memory, desired);
    }

#elif defined(VFC_PLATFORM_IVS_ARM)

    // Definition of the assembly instructions used:
    // LDREX: Load-exclusive (see: https://developer.arm.com/documentation/dht0008/a/ch01s02s01)
    // STREX: Conditional store of a word to memory (see: https://developer.arm.com/documentation/dht0008/a/ch01s02s01)
    // STR: Store value to memory
    // CMP: Compare two operands
    // BNE: Branch-Not-Equal: Go to given branch if comparison (CMP) returns "not-equal"
    // BAL: Branch-Always-Executed: Unconditional branch which will always be executed
    // More about asm statements can be found here: http://www.ethernut.de/en/documents/arm-inline-asm.html    

    template<>
    inline bool
    AtomicOps<uint32_t>::compare_exchange_weak( uint32_t& memory, uint32_t& expected, uint32_t desired,
                                                vfc::EMemoryOrder successOrder, vfc::EMemoryOrder failureOrder )
    {
        // Failure order: Memory synchronization ordering for the load operation if the comparison fails
        // cannot be release or acquire-release order and cannot be stronger than success order
        VFC_REQUIRE2(failureOrder != vfc::EMemoryOrder::MemoryOrderRelease, "Cannot be Release memory order");
        VFC_REQUIRE2(failureOrder != vfc::EMemoryOrder::MemoryOrderAcqRel, "Cannot be Acquire-Release memory order");
        VFC_REQUIRE2(failureOrder <= successOrder, "Failure order cannot be stronger than success order.");

        // Define variables for assembly
        uint32_t atomicResult = 1;  // indicates if CAS was successful (=0) or failed (=1)
        uint32_t oldValue = 0;
        uint32_t* memory_p = &memory;
        uint32_t* expected_p = &expected;
        
        // Memory fence (failure order)
        vfc::atomic_thread_fence(failureOrder);
        
        __asm volatile(
            "   LDREX   %[oldValue_s], [%[memory_s]]                        \n\t"
            "   CMP     %[oldValue_s], %[expectedValue_s]                   \n\t"
            "   BNE     b_failed_cmp                                        \n\t"
            "   STREX   %[atomicResult_s], %[desired_s], [%[memory_s]]      \n\t"
            "   BAL     exit                                                \n\t"
            "   b_failed_cmp:                                               \n\t"
            "       STR     %[oldValue_s], [%[expected_s]]                  \n\t"
            "   exit:                                                       \n\t"
            : [atomicResult_s] "+r" (atomicResult), [oldValue_s] "+r" (oldValue)
            : [memory_s] "r" (memory_p), [expected_s] "r" (expected_p), [expectedValue_s] "r" (expected), [desired_s] "r" (desired)
            : "cc", "memory"
        );
        
        // Success Order: Memory synchronization ordering for the read-modify-write operation when CMP and STREX were successful.
        // All values are permitted.
        if (0 == atomicResult) {
            vfc::atomic_thread_fence(successOrder);
        }
        
        // The 'STREX' instruction returns '0' on success and '1' on failure
        return !static_cast<bool>(atomicResult);
    }

    template<>
    inline uint32_t
    AtomicOps<uint32_t>::exchange(uint32_t& memory, uint32_t desired, vfc::EMemoryOrder order)
    {
        uint32_t* memory_p = &memory;
        uint32_t atomicResult = 1;
        uint32_t oldValue = 0;

        // Memory fence
        vfc::atomic_thread_fence(order);

        do{
            __asm volatile(
                "       LDREX   %[oldValue_s], [%[memory_s]]                    \n\t"
                "       STREX   %[atomicResult_s], %[desired_s], [%[memory_s]]  \n\t"
                : [oldValue_s] "+r" (oldValue), [atomicResult_s] "=r" (atomicResult)
                : [memory_s] "r" (memory_p), [desired_s] "r" (desired)
                : "cc", "memory"
            );
        } while (atomicResult != 0);

        // Memory fence
        vfc::atomic_thread_fence(order);
        return oldValue;
    }

#else
    // other platforms not yet supported!
#endif

#if defined(VFC_PLATFORM_RH850)
    template<> inline void Fence<DummyType>::seqCst()
    {
        // "MULTI: Building Applications for Embedded V850 and RH850" p. 853:
        // Adds a barrier that forces all loads, stores, and low-level operations sequenced before the barrier to occur
        // in instruction execution order before the barrier, and all loads, stores, and low-level operations sequenced
        // after the barrier to occur in instruction execution order after the barrier.
        //__memory_changed();

        // Old ASM instruction:
        __asm volatile ("syncm");
    }
#elif defined(VFC_PLATFORM_IVS_TRICORE)
    template<>
    inline
    void Fence<DummyType>::seqCst()
    {
        // GHS intrinsics, "MULTI: Building Applications for Embedded TriCore" p. 727:
        // The instruction inserted has the same name as the intrinsic function.
        __dsync();
    }
#elif defined(VFC_PLATFORM_IVS_ARM)
    template<> inline void Fence<DummyType>::seqCst()
    {
        __asm volatile ("dmb" ::: "memory");
    }
#elif defined (VFC_PLATFORM_EPPC)
    template<> inline void Fence<DummyType>::seqCst()
    {
        asm ("msync");
    }
#endif

template<>
inline void
Fence<DummyType>::acqRel()
{
    Fence<>::seqCst();
}

}} // NS vfc::intern

#endif
