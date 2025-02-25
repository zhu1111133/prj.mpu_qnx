/// @copyright (C) 2018-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef RB_VFC_ATOMIC_INL_INCLUDED
#define RB_VFC_ATOMIC_INL_INCLUDED

#include "vfc/core/vfc_config.hpp"
#include "vfc/core/vfc_metaprog.hpp"

#if !RB_BUILD_SCA()

    #ifdef VFC_COMPILER_AC6
    #include <arm_acle.h>
    #endif

    #if defined (VFC_COMPILER_VISUALC)
    #include <intrin.h>
    #endif

    #if defined (VFC_PLATFORM_IVS_TRICORE) && defined (VFC_COMPILER_GHS)
    #include <ghs_barrier.h>
    #include <intrinsics.h>
    #endif

    //libc
    #include <cstring>    // memset()

#endif

#include "vfc/core/vfc_util.hpp"

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
namespace vfc {
    namespace intern {

        template<typename ValueType>
        constexpr bool assertOnCall()
        {
            return !TIsSameTypeCV<ValueType, ValueType>::value;
        }

        struct DummyType{};

        template< typename ValType >
        struct AtomicOps
        {
            static_assert( TIsSameTypeCV<uint32_t,ValType>::value || TIsSameTypeCV<uint64_t,ValType>::value, "Calling AtomicOps with unwanted type.");

            // param1: memory, param2: expected, param3: desired, param4: success order, param5: failure order
            static bool compare_exchange_weak( ValType&, ValType&, ValType, vfc::EMemoryOrder, vfc::EMemoryOrder )
            {
                static_assert(assertOnCall<ValType>(), "Implement atomic compare-and-exchange semantic for your compiler.");
                return false;
            }

            // param1: memory, param2: desired, param3: order
            static ValType exchange( ValType&, ValType, vfc::EMemoryOrder )
            {
                static_assert(assertOnCall<ValType>(), "Implement atomic exchange semantic for your compiler.");
                return ValType();
            }

            static void storeRelease( ValType&, ValType )
            {
                static_assert(assertOnCall<ValType>(), "Implement atomic store semantic for your compiler.");
            }

            static void storeSeqCst( ValType&, ValType )
            {
                static_assert(assertOnCall<ValType>(), "Implement atomic store semantic for your compiler.");
            }

            static ValType loadAcquire( const ValType& )
            {
                static_assert(assertOnCall<ValType>(), "Implement atomic load semantic for your compiler.");
            }

            static ValType loadSeqCst( const ValType& )
            {
                static_assert(assertOnCall<ValType>(), "Implement atomic load semantic for your compiler.");
            }
        };


        template< typename Type = DummyType >
        struct Fence
        {
            static inline void
            seqCst()
            {
                static_assert(assertOnCall<Type>(), "Implement memory fences for your target (compiler, platform and/or processor).");
            }

            static inline void
            acqRel()
            {
                static_assert(assertOnCall<Type>(), "Implement memory fences for your target (compiler, platform and/or processor).");
            }
        };


    } // NS intern
} // NS vfc


#if RB_BUILD_SCA()
    // Platforms don't matter in SCA scans.
    #include "vfc/core/config/atomic/vfc_atomic_sca.inl"
#else

    #if defined(VFC_COMPILER_GCC)
        #include "vfc/core/config/atomic/vfc_atomic_gcc.inl"
    #endif

    #if defined(VFC_COMPILER_CLANG)
        #include "vfc/core/config/atomic/vfc_atomic_clang.inl"
    #endif

    #if defined(VFC_COMPILER_VISUALC)
        #include "vfc/core/config/atomic/vfc_atomic_msvc.inl"
    #endif

    #if defined(VFC_COMPILER_GHS)
        #include "vfc/core/config/atomic/vfc_atomic_ghs.inl"
    #endif

    #if defined(VFC_COMPILER_ARMRVCT) || defined(VFC_COMPILER_AC6)
        #include "vfc/core/config/atomic/vfc_atomic_armrvct.inl"
    #endif

    #if defined(VFC_COMPILER_DIAB)
        #include "vfc/core/config/atomic/vfc_atomic_diab.inl"
    #endif

    #if defined(VFC_COMPILER_TICCS)
        #include "vfc/core/config/atomic/vfc_atomic_ticgt.inl"
    #endif

    #if defined(VFC_COMPILER_CCARC)
        #include "vfc/core/config/atomic/vfc_atomic_arcv2hs.inl"
    #endif

#endif



///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
namespace vfc
{
    namespace intern
    {
#if !RB_BUILD_SCA()

        //=============================================================================
        // Stores and Loads
        //=============================================================================
#if defined (VFC_PROCESSOR_ARM64)
        //=============================================================================
        // Store

        template<vfc::int32_t DatasizeValue>
        struct TAtomicStlrAccess
        {
            template<class ValueType>
            static void armv8_atomic_stlr_sized(volatile ValueType* f_atom_p, ValueType f_value); // PRQA S 5219 # Technical debt L2 id=00c162227f5ade494a85-a3cdc3c74a100c2d
        };

        template<>
        struct TAtomicStlrAccess<8>
        {
            template<class ValueType>
            static void armv8_atomic_stlr_sized(volatile ValueType* f_atom_p, ValueType f_value) // PRQA S 5219 # Technical debt L2 id=00c11bffd1a2c4634ff0-fcf1a2460032fafb
            {
                __asm volatile ("stlr %x1, %0" : "=Q" (*f_atom_p) : "r" (f_value) : "memory"); // PRQA S 5219 # Technical debt L2 id=00c1abd5bdec3a7a4763-88d407cebf3e2711
            }
        };
        template<>
        struct TAtomicStlrAccess<4>
        {
            template<class ValueType>
            static void armv8_atomic_stlr_sized(volatile ValueType* f_atom_p, ValueType f_value) // PRQA S 5219 # Technical debt L2 id=00c12ce96d38cb00484d-fcf1a2460032fafb
            {
                __asm volatile ("stlr %w1, %0" : "=Q" (*f_atom_p) : "r" (f_value) : "memory"); // PRQA S 5219 # Technical debt L2 id=00c13e4dca83192549c6-2c0a9fdf5f792c88
            }
        };
        template<>
        struct TAtomicStlrAccess<2>
        {
            template<class ValueType>
            static void armv8_atomic_stlr_sized(volatile ValueType* f_atom_p, ValueType f_value) // PRQA S 5219 # Technical debt L2 id=00c1c6d046740ddc47a6-fcf1a2460032fafb
            {
                __asm volatile ("stlrh %w1, %0" : "=Q" (*f_atom_p) : "r" (f_value) : "memory"); // PRQA S 5219 # Technical debt L2 id=00c11e74f3bc99624fc7-cfd32ea646b9c3ec
            }
        };
        template<>
        struct TAtomicStlrAccess<1>
        {
            template<class ValueType>
            static void armv8_atomic_stlr_sized(volatile ValueType* f_atom_p, ValueType f_value) // PRQA S 5219 # Technical debt L2 id=00c1ce9c5ec601ed44c6-fcf1a2460032fafb
            {
                __asm volatile ("stlrb %w1, %0" : "=Q" (*f_atom_p) : "r" (f_value) : "memory"); // PRQA S 5219 # Technical debt L2 id=00c18ddf08ec9bfb4adb-b0ea04e095f58e6f
            }
        };


        template<typename ValueType> inline
        void armv8_atomic_stlr(volatile ValueType* f_atom_p, ValueType f_value) // PRQA S 5219 # Technical debt L2 id=00c1ab93092bcd754161-08e8d19df09f70bb
        {
            TAtomicStlrAccess<sizeof(ValueType)>::armv8_atomic_stlr_sized(f_atom_p, f_value);
        }

        //=============================================================================
        // Load

        template<vfc::int32_t DatasizeValue>
        struct TAtomicLdarAccess
        {
            template<class ValueType>
            static ValueType armv8_atomic_ldar_sized(volatile ValueType* f_atom_p); // PRQA S 5219 # Technical debt L2 id=00c1bfb728930c154130-d83814d6b84e8898
        };

        template<>
        struct TAtomicLdarAccess<8>
        {
            template<class ValueType>
            static ValueType armv8_atomic_ldar_sized(volatile ValueType* f_atom_p) // PRQA S 5219 # Technical debt L2 id=00c10d76198fedc74f4a-fab6ea54b64ea4b6
            {
                typename vfc::TRemoveCV<ValueType>::type ret = 0;
                __asm volatile ("ldar %x0, %1" : "=r" (ret) : "Q" (*f_atom_p) : "memory"); // PRQA S 5219 # Technical debt L2 id=00c1d6be480960da4358-9e9f645c8cfd1bb9
                return ret;
            }
        };
        template<>
        struct TAtomicLdarAccess<4>
        {
            template<class ValueType>
            static ValueType armv8_atomic_ldar_sized(volatile ValueType* f_atom_p) // PRQA S 5219 # Technical debt L2 id=00c1b0b1490353ba4881-fab6ea54b64ea4b6
            {
                typename vfc::TRemoveCV<ValueType>::type ret = 0;
                __asm volatile ("ldar %w0, %1" : "=r" (ret) : "Q" (*f_atom_p) : "memory"); // PRQA S 5219 # Technical debt L2 id=00c172da459f09ce4dd3-091750a563c0fa3b
                return ret;
            }
        };
        template<>
        struct TAtomicLdarAccess<2>
        {
            template<class ValueType>
            static ValueType armv8_atomic_ldar_sized(volatile ValueType* f_atom_p) // PRQA S 5219 # Technical debt L2 id=00c17deb371105fd48f2-fab6ea54b64ea4b6
            {
                typename vfc::TRemoveCV<ValueType>::type ret = 0;
                __asm volatile ("ldarh %w0, %1" : "=r" (ret) : "Q" (*f_atom_p) : "memory"); // PRQA S 5219 # Technical debt L2 id=00c127cda54c83334c46-09d326cf6442b0b0
                return ret;
            }
        };
        template<>
        struct TAtomicLdarAccess<1>
        {
            template<class ValueType>
            static ValueType armv8_atomic_ldar_sized(volatile ValueType* f_atom_p) // PRQA S 5219 # Technical debt L2 id=00c1d4b321a4573b4f31-fab6ea54b64ea4b6
            {
                typename vfc::TRemoveCV<ValueType>::type ret = 0;
                __asm volatile ("ldarb %w0, %1" : "=r" (ret) : "Q" (*f_atom_p) : "memory"); // PRQA S 5219 # Technical debt L2 id=00c19b1177f194ff4a99-04e22bd0bf547073
                return ret;
            }
        };

        template<typename ValueType> inline
        ValueType armv8_atomic_ldar(volatile ValueType* f_atom_p) // PRQA S 5219 # Technical debt L2 id=00c1de7830ac89d9474d-9fe769f5fffa79c1
        {
            typename vfc::TRemoveCV<ValueType>::type ret = 0;
            ret = TAtomicLdarAccess<sizeof(ValueType)>::armv8_atomic_ldar_sized(f_atom_p);
            return ret;
        }

#endif


#if defined (VFC_PLATFORM_EPPC) && defined(VFC_COMPILER_DIAB)

asm  vfc::int32_t ppc_load_atomic_word(volatile void* f_param) // PRQA S 5219 # Technical debt L2 id=00c101f1362bdc464567-86eeaab4aa3f4612
{
% reg f_param; lab _ld_loop

_ld_loop:
    lwz r3, 0(f_param)
    cmpw    r3, f_param
    bne _ld_loop
    isync
}
asm  vfc::int16_t ppc_load_atomic_halfword(volatile void* f_param) // PRQA S 5219 # Technical debt L2 id=00c1ed7dcbce3f18471b-200caaa9d5970da1
{
% reg f_param; lab _ld_loop

_ld_loop:
    lhz r3, 0(f_param)
    cmpw    r3, f_param
    bne _ld_loop
    isync
}
asm  vfc::int8_t ppc_load_atomic_byte(volatile void* f_param) // PRQA S 5219 # Technical debt L2 id=00c10aeb9faa9f954e7f-0f9aa23331c5ba68
{
% reg f_param; lab _ld_loop

_ld_loop:
    lbz r3, 0(f_param)
    cmpw    r3, f_param
    bne _ld_loop
    isync
}

#endif // #if defined (VFC_PLATFORM_EPPC) && defined(VFC_COMPILER_DIAB)

#if defined (VFC_PLATFORM_EPPC) && defined(VFC_COMPILER_GHS)
// To ensure atomicity the "isync" instruction is used.
// It causes the processor to wait for all previous instructions to complete (instruction pipeline flush).
// See https://www.ibm.com/support/knowledgecenter/ssw_aix_71/com.ibm.aix.alangref/idalangref_isync_ics_instrs.htm
asm  vfc::int32_t ppc_load_atomic_word(volatile void* f_param) // PRQA S 5219 # Technical debt L2 id=00c1572e09616fd0493b-86eeaab4aa3f4612
{
% reg f_param; lab _ld_loop

_ld_loop:
    e_lwz   r3, 0(f_param)
    cmpw    r3, f_param
    se_bne  _ld_loop
    se_isync
}
asm  vfc::int16_t ppc_load_atomic_halfword(volatile void* f_param) // PRQA S 5219 # Technical debt L2 id=00c17e28f20f74284a0c-200caaa9d5970da1
{
% reg f_param; lab _ld_loop

_ld_loop:
    e_lhz   r3, 0(f_param)
    cmpw    r3, f_param
    se_bne  _ld_loop
    se_isync
}
asm  vfc::int8_t ppc_load_atomic_byte(volatile void* f_param) // PRQA S 5219 # Technical debt L2 id=00c184529f7d191f4b9f-0f9aa23331c5ba68
{
% reg f_param; lab _ld_loop

_ld_loop:
    e_lbz   r3, 0(f_param)
    cmpw    r3, f_param
    se_bne  _ld_loop
    se_isync
}

#endif // if defined (VFC_PLATFORM_EPPC) && defined(VFC_COMPILER_GHS)


#if defined (VFC_PLATFORM_EPPC) && (defined(VFC_COMPILER_DIAB) || defined(VFC_COMPILER_GHS))

        template<vfc::int32_t DatasizeValue>
        struct TAtomicLoadAccess
        {
            template<class ValueType>
            static ValueType atomic_load_sized(volatile ValueType* f_atom_p); // PRQA S 5219 # Technical debt L2 id=00c1f672a9aab01841b9-401099dcb8a9abcd
        };

        template<>
        struct TAtomicLoadAccess<4>
        {
            template<class ValueType>
            static ValueType atomic_load_sized(volatile ValueType* f_atom_p) // PRQA S 5219 # Technical debt L2 id=00c1ec7373949b0449f1-134d6c5b1e4924b8
            {
                typename vfc::TRemoveCV<ValueType>::type ret = 0;
                ret = (typename vfc::TRemoveCV<ValueType>::type)(ppc_load_atomic_word(const_cast<vfc::TRemoveCV<ValueType>::type*>(f_atom_p)));
                return ret;
            }
        };
        template<>
        struct TAtomicLoadAccess<2>
        {
            template<class ValueType>
            static ValueType atomic_load_sized(volatile ValueType* f_atom_p) // PRQA S 5219 # Technical debt L2 id=00c11d9fc3739af94125-134d6c5b1e4924b8
            {
                typename vfc::TRemoveCV<ValueType>::type ret = 0;
                ret = (typename vfc::TRemoveCV<ValueType>::type)(ppc_load_atomic_halfword(const_cast<vfc::TRemoveCV<ValueType>::type*>(f_atom_p)));
                return ret;
            }
        };
        template<>
        struct TAtomicLoadAccess<1>
        {
            template<class ValueType>
            static ValueType atomic_load_sized(volatile ValueType* f_atom_p) // PRQA S 5219 # Technical debt L2 id=00c1ef3d52e4c3a64b61-134d6c5b1e4924b8
            {
                typename vfc::TRemoveCV<ValueType>::type ret = 0;
                ret = (typename vfc::TRemoveCV<ValueType>::type)(ppc_load_atomic_byte(const_cast<vfc::TRemoveCV<ValueType>::type*>(f_atom_p)));
                return ret;
            }
        };

        template<typename ValueType> inline
        ValueType ppc_load_atomic_generic(volatile ValueType* f_atom_p) // PRQA S 5219 # Technical debt L2 id=00c151f97991d0b54991-58eed987824e5783
        {
            typename vfc::TRemoveCV<ValueType>::type ret = 0;
            ret = TAtomicLoadAccess<sizeof(ValueType)>::atomic_load_sized(f_atom_p);
            return ret;
        }

#endif // #if defined (VFC_PLATFORM_EPPC) && (defined(VFC_COMPILER_DIAB) || defined(VFC_COMPILER_GHS))

        template<typename ValueType>
        inline
        void atomic_store_release(volatile ValueType* f_atom_p, ValueType f_value) // PRQA S 5219 # Technical debt L2 id=00c1891358d717f0475f-9fb3d0816994f5af
        {
#if defined (VFC_PLATFORM_IVS_ARM) \
    || defined (VFC_PLATFORM_EPPC) \
    || defined (VFC_PLATFORM_RH850)
            Fence<>::acqRel();
            *f_atom_p = f_value;
#elif defined (VFC_PLATFORM_IVS_ARM64)
#   if defined(VFC_COMPILER_AC6) || defined (VFC_COMPILER_GCC)
            armv8_atomic_stlr(f_atom_p, f_value);
#   else
            static_assert(false, "Implement store-release semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_WIN32)
#   if defined(VFC_COMPILER_VISUALC)
            // compiler barrier for msvc
            _ReadWriteBarrier();
            *f_atom_p = f_value;
#   elif defined(VFC_COMPILER_GCC) || defined(VFC_COMPILER_CLANG)
            // compiler barrier for gcc
            asm volatile("" ::: "memory"); // PRQA S 5219 # Technical debt L2 id=00c1ee846498eca24ff9-9526b9cf4cd35b16
            *f_atom_p = f_value;
#   else
            static_assert(false, "Implement store-release semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_QNX)
#   if defined (VFC_COMPILER_GCC)
#       if defined (VFC_PROCESSOR_IX86_64)
            // compiler barrier for gcc
            asm volatile("" ::: "memory"); // PRQA S 5219 # Technical debt L2 id=00c12edb0f8db4cc41d8-9526b9cf4cd35b16
            *f_atom_p = f_value;
#       else
            static_assert(false, "Implement store-release semantic for your processor.");
#       endif
#   else
        static_assert(false, "Implement store-release semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_LINUX) || defined (VFC_PLATFORM_CYGWIN)
#   if (defined(VFC_COMPILER_GCC ) || defined (VFC_COMPILER_CLANG))
#       if defined (VFC_PROCESSOR_IX86_64)
            // compiler barrier for gcc
            asm volatile("" ::: "memory"); // PRQA S 5219 # Technical debt L2 id=00c12aaf522af9e74599-9526b9cf4cd35b16
            *f_atom_p = f_value;
#       elif defined (VFC_PROCESSOR_ARM)
            Fence<>::acqRel();
            *f_atom_p = f_value;
#       elif defined (VFC_PROCESSOR_ARM64)
            armv8_atomic_stlr(f_atom_p, f_value);
#       else
            static_assert(false, "Implement load-seq_cst semantic for your processor.");
#       endif
#   elif (defined (VFC_COMPILER_ARMRVCT) || defined (VFC_COMPILER_AC6))
#       if defined (VFC_PROCESSOR_ARM)
            Fence<>::acqRel();
            *f_atom_p = f_value;
#       elif defined (VFC_PROCESSOR_ARM64)
            armv8_atomic_stlr(f_atom_p, f_value);
#       else
            static_assert(false, "Implement memory barrier for your processor.");
#       endif
#   else
        static_assert(false, "Implement load-seq_cst semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_IVS_TRICORE)
#   if defined (VFC_COMPILER_HIGHTEC)
            Fence<>::acqRel();
            *f_atom_p = f_value;
            Fence<>::acqRel();
            __asm volatile ("isync"); // PRQA S 5219 # Technical debt L2 id=00c12a910f7d3407434c-6bf5c19117882d32
#   elif defined (VFC_COMPILER_GHS)
            Fence<>::acqRel();
            *f_atom_p = f_value;
            Fence<>::acqRel();
            __asm volatile ("isync"); // PRQA S 5219 # Technical debt L2 id=00c1a5c5f7def1194f49-6bf5c19117882d32
#   else
            static_assert(false, "Implement store-release semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_ST_TIC6X)
#   if defined(VFC_COMPILER_TICCS)
            _mfence();
            *f_atom_p = f_value;
            _mfence();
#   endif
#elif defined (VFC_PLATFORM_ARCV2_CORE4)
#   if defined(VFC_COMPILER_CCARC)
            Fence<>::seqCst();
            *f_atom_p = f_value;
            Fence<>::seqCst();
#   endif
#else // catch-all
    static_assert(false, "Implement store-release semantic for your platform.");
#endif // Target
        }

        template<typename ValueType>
        inline
        void atomic_store_seq_cst(volatile ValueType* f_atom_p, ValueType f_value) // PRQA S 5219 # Technical debt L2 id=00c14ea0087bcab74261-8be74d1561591a78
        {
#if defined (VFC_PLATFORM_IVS_ARM) || defined (VFC_PLATFORM_RH850)
            Fence<>::seqCst();
            *f_atom_p = f_value;
            Fence<>::seqCst();
#elif defined (VFC_PLATFORM_IVS_ARM64)
#   if defined(VFC_COMPILER_AC6) || defined(VFC_COMPILER_GCC)
            armv8_atomic_stlr(f_atom_p, f_value);
#   else
            static_assert(false, "Implement store-sequential consistency semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_WIN32) || defined (VFC_PLATFORM_QNX)
            *f_atom_p = f_value;
            Fence<>::seqCst();
#elif defined (VFC_PLATFORM_LINUX) || defined (VFC_PLATFORM_CYGWIN)
#   if (defined(VFC_COMPILER_GCC ) || defined (VFC_COMPILER_CLANG))
#       if defined (VFC_PROCESSOR_IX86_64)
            *f_atom_p = f_value;
            Fence<>::seqCst();
#       elif defined (VFC_PROCESSOR_ARM)
            Fence<>::seqCst();
            *f_atom_p = f_value;
            Fence<>::seqCst();
#       elif defined (VFC_PROCESSOR_ARM64) //ARMV6 is missing!
            armv8_atomic_stlr(f_atom_p, f_value);
#       else
            static_assert(false, "Implement load-seq_cst semantic for your processor.");
#       endif
#   elif (defined (VFC_COMPILER_ARMRVCT) || defined (VFC_COMPILER_AC6))
#       if defined (VFC_PROCESSOR_ARM)
            Fence<>::seqCst();
            *f_atom_p = f_value;
            Fence<>::seqCst();
#       elif defined (VFC_PROCESSOR_ARM64)
            armv8_atomic_stlr(f_atom_p, f_value);
#       else
            static_assert(false, "Implement memory barrier for your processor.");
#       endif
#   else
        static_assert(false, "Implement load-seq_cst semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_EPPC)
            Fence<>::seqCst();
            *f_atom_p = f_value;
#elif defined (VFC_PLATFORM_IVS_TRICORE)
            Fence<>::seqCst();
            *f_atom_p = f_value;
            Fence<>::seqCst();
            __asm volatile ("isync"); // PRQA S 5219 # Technical debt L2 id=00c1f58ca4117d904580-6bf5c19117882d32
#elif defined (VFC_PLATFORM_ST_TIC6X)
#   if defined(VFC_COMPILER_TICCS)
            _mfence();
            *f_atom_p = f_value;
            _mfence();
#   endif
#elif defined (VFC_PLATFORM_ARCV2_CORE4)
#   if defined(VFC_COMPILER_CCARC)
            Fence<>::seqCst();
            *f_atom_p = f_value;
            Fence<>::seqCst();
#   endif
#else // catch-all
    static_assert(false, "Implement store-sequential consistency semantic for your platform.");
#endif // Target
        }


        template<typename ValueType>
        inline
        ValueType atomic_load_acquire(volatile ValueType* f_atom_p) // PRQA S 5219 # Technical debt L2 id=00c18cacb5abbb5a4f29-6ac4afed3eb4526c
        {
#if defined (VFC_PLATFORM_IVS_ARM)
            typename vfc::TRemoveCV<ValueType>::type ret = 0;
            ret = *f_atom_p;
            Fence<>::acqRel();
            return ret;
#elif defined (VFC_PLATFORM_IVS_ARM64)
#   if defined(VFC_COMPILER_AC6) || defined(VFC_COMPILER_GCC)
            return armv8_atomic_ldar(f_atom_p);
#   else
            static_assert(false, "Implement load-aqcuire semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_WIN32)
#   if defined(VFC_COMPILER_VISUALC)
            ValueType ret = *f_atom_p;
            // compiler barrier for msvc
            _ReadWriteBarrier();
            return ret;
#   elif defined(VFC_COMPILER_GCC) || defined(VFC_COMPILER_CLANG)
            ValueType ret = *f_atom_p;
            // compiler barrier for gcc
            asm volatile("" ::: "memory"); // PRQA S 5219 # Technical debt L2 id=00c1852c2c8716c44beb-9526b9cf4cd35b16
            return ret;
#   else
            static_assert(false, "Implement load-aqcuire semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_QNX)
#   if defined (VFC_COMPILER_GCC)
#       if defined (VFC_PROCESSOR_IX86_64)
            ValueType ret = *f_atom_p;
            // compiler barrier for gcc
            asm volatile("" ::: "memory"); // PRQA S 5219 # Technical debt L2 id=00c1eec4803588f0459a-9526b9cf4cd35b16
            return ret;
#       else
            static_assert(false, "Implement load-aqcuire semantic for your processor.");
#       endif
#   else
        static_assert(false, "Implement load-aqcuire semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_LINUX) || defined (VFC_PLATFORM_CYGWIN)
#   if (defined(VFC_COMPILER_GCC ) || defined (VFC_COMPILER_CLANG))
#       if defined (VFC_PROCESSOR_IX86_64)
            ValueType ret = *f_atom_p;
            // compiler barrier for gcc
            asm volatile("" ::: "memory"); // PRQA S 5219 # Technical debt L2 id=00c15c02ce43b0204330-9526b9cf4cd35b16
            return ret;
#       elif defined (VFC_PROCESSOR_ARM)
            typename vfc::TRemoveCV<ValueType>::type ret = 0;
            ret = *f_atom_p;
            Fence<>::acqRel();
            return ret;
#       elif defined (VFC_PROCESSOR_ARM64)
            return armv8_atomic_ldar(f_atom_p);
#       else
            static_assert(false, "Implement load-seq_cst semantic for your processor.");
#       endif
#   elif (defined (VFC_COMPILER_ARMRVCT) || defined (VFC_COMPILER_AC6))
#       if defined (VFC_PROCESSOR_ARM)
            typename vfc::TRemoveCV<ValueType>::type ret = 0;
            ret = *f_atom_p;
            Fence<>::acqRel();
            return ret;
#       elif defined (VFC_PROCESSOR_ARM64)
            return armv8_atomic_ldar(f_atom_p);
#       else
            static_assert(false, "Implement memory barrier for your processor.");
#       endif
#   else
        static_assert(false, "Implement load-seq_cst semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_EPPC)
#   if defined (VFC_COMPILER_DIAB)
        return ppc_load_atomic_generic(f_atom_p);
#   elif defined (VFC_COMPILER_GHS)
        return ppc_load_atomic_generic(f_atom_p);
#   else
        static_assert(false, "Implement load-aqcuire semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_RH850)
#   if defined (VFC_COMPILER_GHS)
        ValueType ret = *f_atom_p;
        return ret;
#   else
        static_assert(false, "Implement load-aqcuire semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_IVS_TRICORE)
#   if defined (VFC_COMPILER_HIGHTEC)
        ValueType ret = *f_atom_p;
        return ret;
#   elif defined (VFC_COMPILER_GHS)
        ValueType ret = *f_atom_p;
        return ret;
#   else
        static_assert(false, "Implement load-aqcuire semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_ST_TIC6X)
#   if defined(VFC_COMPILER_TICCS)
        ValueType ret = *f_atom_p;
        return ret;
#   endif
#elif defined (VFC_PLATFORM_ARCV2_CORE4)
#   if defined(VFC_COMPILER_CCARC)
        typename vfc::TRemoveCV<ValueType>::type ret = 0;
        ret = *f_atom_p;
        Fence<>::acqRel();
        return ret;
#   endif
#else
    static_assert(false, "Implement load-aqcuire semantic for your platform.");
#endif
        }

        template<typename ValueType>
        inline
        ValueType atomic_load_seq_cst(volatile ValueType* f_atom_p) // PRQA S 5219 # Technical debt L2 id=00c18b20db8c63374941-e951f2c753ca38ea
        {
#if defined (VFC_PLATFORM_IVS_ARM)
            typename vfc::TRemoveCV<ValueType>::type ret = 0;
            Fence<>::seqCst();
            ret = *f_atom_p;
            Fence<>::seqCst();
            return ret;
#elif defined (VFC_PLATFORM_IVS_ARM64)
#   if defined(VFC_COMPILER_AC6) || defined(VFC_COMPILER_GCC)
            return armv8_atomic_ldar(f_atom_p);
#   else
        static_assert(false, "Implement load-seq_cst semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_EPPC)
        Fence<>::seqCst();
        return ppc_load_atomic_generic(f_atom_p);
#elif defined (VFC_PLATFORM_WIN32)
#   if defined(VFC_COMPILER_VISUALC)
            ValueType ret = *f_atom_p;
            // compiler barrier for msvc
            _ReadWriteBarrier();
            return ret;
#   elif defined(VFC_COMPILER_GCC) || defined(VFC_COMPILER_CLANG)
            ValueType ret = *f_atom_p;
            // compiler barrier for gcc
            asm volatile("" ::: "memory"); // PRQA S 5219 # Technical debt L2 id=00c1c6c31620e80747ab-9526b9cf4cd35b16
            return ret;
#   else
        static_assert(false, "Implement load-seq_cst semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_QNX)
#   if defined (VFC_COMPILER_GCC)
#       if defined (VFC_PROCESSOR_IX86_64)
            ValueType ret = *f_atom_p;
            // compiler barrier for gcc
            asm volatile("" ::: "memory"); // PRQA S 5219 # Technical debt L2 id=00c1c9ee9aacfd6a4efe-9526b9cf4cd35b16
            return ret;
#       else
            static_assert(false, "Implement load-seq_cst semantic  for your processor.");
#       endif
#   else
        static_assert(false, "Implement load-seq_cst semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_LINUX) || defined (VFC_PLATFORM_CYGWIN)
#   if (defined(VFC_COMPILER_GCC ) || defined (VFC_COMPILER_CLANG))
#       if defined (VFC_PROCESSOR_IX86_64)
            ValueType ret = *f_atom_p;
            // compiler barrier for gcc
            asm volatile("" ::: "memory"); // PRQA S 5219 # Technical debt L2 id=00c1b2cd490f02524d21-9526b9cf4cd35b16
            return ret;
#       elif defined (VFC_PROCESSOR_ARM)
            typename vfc::TRemoveCV<ValueType>::type ret = 0;
            Fence<>::seqCst();
            ret = *f_atom_p;
            Fence<>::seqCst();
            return ret;
#       elif defined (VFC_PROCESSOR_ARM64)
            return armv8_atomic_ldar(f_atom_p);
#       else
            static_assert(false, "Implement load-seq_cst semantic for your processor.");
#       endif
#   elif (defined (VFC_COMPILER_ARMRVCT) || defined (VFC_COMPILER_AC6))
#       if defined (VFC_PROCESSOR_ARM)
            typename vfc::TRemoveCV<ValueType>::type ret = 0;
            Fence<>::seqCst();
            ret = *f_atom_p;
            Fence<>::seqCst();
            return ret;
#       elif defined (VFC_PROCESSOR_ARM64)
            return armv8_atomic_ldar(f_atom_p);
#       else
            static_assert(false, "Implement memory barrier for your processor.");
#       endif
#   else
        static_assert(false, "Implement load-seq_cst semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_RH850)
#   if defined (VFC_COMPILER_GHS)
        ValueType ret = *f_atom_p;
        __asm volatile ("syncp"); // PRQA S 5219 # Technical debt L2 id=00c1aee47786d15b4344-4a8dd05f4f9a23fe
        return ret;
#   else
        static_assert(false, "Implement load-seq_cst semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_IVS_TRICORE)
#   if defined (VFC_COMPILER_HIGHTEC)
        ValueType ret = *f_atom_p;
        return ret;
#   elif defined (VFC_COMPILER_GHS)
        // the load needs no special instructions but the compiler
        // must not reorder reads for MemoryOrderSeqCst
        __memory_changed();
        ValueType ret = *f_atom_p;
        __memory_changed();
        return ret;
#   else
        static_assert(false, "Implement load-seq_cst semantic for your compiler.");
#   endif
#elif defined (VFC_PLATFORM_ST_TIC6X)
#   if defined(VFC_COMPILER_TICCS)
        _mfence();
        ValueType ret = *f_atom_p;
        _mfence();
        return ret;
#   endif
#elif defined (VFC_PLATFORM_ARCV2_CORE4)
#   if defined(VFC_COMPILER_CCARC)
        Fence<>::seqCst();
        ValueType ret = *f_atom_p;
        Fence<>::seqCst();
        return ret;
#   endif
#else
    static_assert(false, "Implement load-seq_cst semantic for your platform.");
#endif
        }


        template<typename ValueType>
        inline
        void atomic_store(volatile ValueType* f_atom_p, ValueType f_value, vfc::EMemoryOrder f_memorder) // PRQA S 5219 # Technical debt L2 id=00c1ef795714e0814a05-d2e84cbb59be44dd
        {
            switch (f_memorder)
            {
                case MemoryOrderRelaxed:
                {
                    *f_atom_p = f_value;
                    break;
                }
                case MemoryOrderRelease:
                {
                    atomic_store_release(f_atom_p, f_value);
                    break;
                }
                case MemoryOrderSeqCst:
                {
                    atomic_store_seq_cst(f_atom_p, f_value);
                    break;
                }
                default:
                {
                    VFC_ASSERT(false); // invalid memory order for store
                    break; // PRQA S 2880 # Technical debt L2 id=00c167bdb0d96186402b-619148898b1df507
                }
            }
        }

        template<typename ValueType>
        inline
        ValueType atomic_load(volatile const ValueType* const f_atom_p, vfc::EMemoryOrder f_memorder) // PRQA S 5219 # Technical debt L2 id=00c1d3ff9836d1aa4415-eac7347712c889fa
        {
            ValueType ret = 0;

            switch (f_memorder)
            {
                case MemoryOrderRelaxed:
                {
                    ret = *f_atom_p;
                    break;
                }
                case MemoryOrderConsume:  // not optimized yet, use acquire
                case MemoryOrderAcquire:
                {
                    ret = atomic_load_acquire(f_atom_p);
                    break;
                }
                case MemoryOrderSeqCst:
                {
                    ret = atomic_load_seq_cst(f_atom_p);
                    break;
                }
                default:
                {
                    VFC_ASSERT(false); // invalid memory order for store
                    break; // PRQA S 2880 # Technical debt L2 id=00c189db5a44d9cb4086-619148898b1df507
                }
            }

            return ret;
        }

#endif // RB_BUILD_SCA()

    } // namespace intern closed
} // namespace vfc closed


inline
void  vfc::atomic_thread_fence()
{
    atomic_thread_fence(MemoryOrderSeqCst);
}

inline
void vfc::atomic_thread_fence(EMemoryOrder memorder)
{
    switch (memorder)
        {
            case MemoryOrderRelaxed:
            {
                // no barrier on no architecture
                break;
            }
            case MemoryOrderConsume:
            {
                intern::Fence<>::acqRel();
                break;
            }
            case MemoryOrderAcquire:
            {
                intern::Fence<>::acqRel();
                break;
            }
            case MemoryOrderRelease:
            {
                intern::Fence<>::acqRel();
                break;
            }
            case MemoryOrderAcqRel:
            {
                intern::Fence<>::acqRel();
                break;
            }
            case MemoryOrderSeqCst:
            {
                intern::Fence<>::seqCst();
                break;
            }
            default:
            {
                VFC_ASSERT(false); // invalid memory order for fence
                break; // PRQA S 2880 # Technical debt L2 id=00c1ffd290e251c84c79-619148898b1df507
            }
        }
}




namespace vfc {

/////////////
// TAtomicInt
template<typename ValueType>
inline
TAtomicInt<ValueType>::TAtomicInt(ValueType value)
{
    m_value = value;
}

template<typename ValueType>
inline
ValueType TAtomicInt<ValueType>::load() const
{
    return load(MemoryOrderSeqCst);
}

template<typename ValueType>
inline
ValueType TAtomicInt<ValueType>::load(EMemoryOrder order) const
{
#if RB_BUILD_SCA()
    // For SCA all ops are trivial, disregard order
    vfc::nop(order);
    return intern::AtomicOps<ValueType>::loadAcquire( m_value );
#else
    return intern::atomic_load(&m_value, order);
#endif
}

template<typename ValueType>
inline
void TAtomicInt<ValueType>::store(ValueType value)
{
    return store(value,MemoryOrderSeqCst);
}

template<typename ValueType>
inline
void TAtomicInt<ValueType>::store(ValueType value, EMemoryOrder order)
{
#if RB_BUILD_SCA()
    // For SCA all ops are trivial, disregard order
    vfc::nop(order);
    intern::AtomicOps<ValueType>::storeRelease( m_value, value );
#else
    intern::atomic_store(&m_value, value, order);
#endif
}


// Free functions
template<typename ValueType>
bool atomic_compare_exchange_weak(TAtomicInt<ValueType>& memory, ValueType& expected, ValueType desired,
                                  EMemoryOrder successOrder, EMemoryOrder failureOrder)
{
    VFC_REQUIRE2(failureOrder != EMemoryOrder::MemoryOrderRelease,
            "The failure memory ordering cannot be Release, as this part is only an atomic load operation");
    VFC_REQUIRE2(failureOrder != EMemoryOrder::MemoryOrderAcqRel,
            "The failure memory ordering cannot be Acquire and Release, as this part is only an atomic load operation");
    VFC_REQUIRE2(failureOrder <= successOrder,
            "The failure memory ordering cannot specify a stronger ordering than the success memory ordering");

    return intern::AtomicOps<ValueType>::compare_exchange_weak(memory.m_value, expected, desired, successOrder, failureOrder);
}

template<typename ValueType>
bool atomic_compare_exchange_weak(TAtomicInt<ValueType>& memory, ValueType& expected, ValueType desired)
{
    return atomic_compare_exchange_weak(memory, expected, desired, EMemoryOrder::MemoryOrderSeqCst, EMemoryOrder::MemoryOrderSeqCst);
}

template<typename ValueType>
ValueType atomic_exchange(TAtomicInt<ValueType> &obj, ValueType desired,
                          EMemoryOrder order)
{
    return intern::AtomicOps<ValueType>::exchange(obj.m_value, desired, order);
}

template<typename ValueType>
ValueType atomic_exchange(TAtomicInt<ValueType>& obj, ValueType desired)
{
    return atomic_exchange(obj, desired, EMemoryOrder::MemoryOrderSeqCst);
}


/////////////
// TAtomicPtr
template<typename ValueType>
inline
TAtomicPtr<ValueType>::TAtomicPtr(ValueType* f_ptr)
 : m_atomicInt(reinterpret_cast<uintptr_t>(f_ptr)) // PRQA S 3044 # Technical debt L2 id=00c1c2fa35c9629e4c77-4cb8a4ca00e5b2f5
{
}

template<typename ValueType>
inline
ValueType* TAtomicPtr<ValueType>::load() const
{
    return load(MemoryOrderSeqCst);
}

template<typename ValueType>
inline
ValueType* TAtomicPtr<ValueType>::load(EMemoryOrder order) const
{
    return reinterpret_cast<ValueType*>(m_atomicInt.load(order)); // PRQA S 3045 # Technical debt L2 id=00c13643c931fe714162-cfe8413ccd72e470
}

template<typename ValueType>
inline
void TAtomicPtr<ValueType>::store(ValueType* ptr)
{
    store(ptr, MemoryOrderSeqCst);
}

template<typename ValueType>
inline
void TAtomicPtr<ValueType>::store(ValueType* ptr, EMemoryOrder order)
{
    m_atomicInt.store(reinterpret_cast<uintptr_t>(ptr), order); // PRQA S 3044 # Technical debt L2 id=00c1efecb9bbc1a2438b-e151a21f173dbecb
}


// Free functions
template<typename ValueType>
bool atomic_compare_exchange_weak(TAtomicPtr<ValueType>& memory, ValueType*& expected, ValueType* desired,
                                  EMemoryOrder successOrder, EMemoryOrder failureOrder)
{
    VFC_REQUIRE2(failureOrder != EMemoryOrder::MemoryOrderRelease,
            "The failure memory ordering cannot be Release, as this part is only an atomic load operation");
    VFC_REQUIRE2(failureOrder != EMemoryOrder::MemoryOrderAcqRel,
            "The failure memory ordering cannot be Acquire and Release, as this part is only an atomic load operation");
    VFC_REQUIRE2(failureOrder <= successOrder,
            "The failure memory ordering cannot specify a stronger ordering than the success memory ordering");

    const uintptr_t desired_int = reinterpret_cast<uintptr_t>(desired); // PRQA S 3044 # Technical debt L2 id=00c1a139bd98419947bc-fbd43191e1a94e81
    uintptr_t* expected_ref = reinterpret_cast<uintptr_t*>(&expected); // PRQA S 3030 # Technical debt L4 id=00c1fac0c597a7994fac-2d064733ce35401f
    return atomic_compare_exchange_weak(memory.m_atomicInt, *expected_ref, desired_int, successOrder, failureOrder);
}

template<typename ValueType>
bool atomic_compare_exchange_weak(TAtomicPtr<ValueType>& memory, ValueType*& expected, ValueType* desired)
{
    return atomic_compare_exchange_weak(memory, expected, desired, EMemoryOrder::MemoryOrderSeqCst, EMemoryOrder::MemoryOrderSeqCst);
}

template<typename ValueType>
ValueType* atomic_exchange(TAtomicPtr<ValueType>& obj, ValueType* desired, EMemoryOrder order)
{
    const uintptr_t desired_int = reinterpret_cast<uintptr_t>(desired); // PRQA S 3044 # Technical debt L2 id=00c14c38087197db46d9-fbd43191e1a94e81
    const uintptr_t ret = atomic_exchange(obj.m_atomicInt, desired_int, order);
    return reinterpret_cast<ValueType*>(ret);
}

template<typename ValueType>
ValueType* atomic_exchange(TAtomicPtr<ValueType>& obj, ValueType* desired)
{
    return atomic_exchange(obj, desired, EMemoryOrder::MemoryOrderSeqCst);
}

} // NS vfc
#endif //VFC_ATOMIC_INL_INCLUDED
