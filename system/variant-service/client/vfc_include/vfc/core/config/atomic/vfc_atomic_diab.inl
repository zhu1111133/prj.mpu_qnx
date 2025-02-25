/// @copyright (C) 2018-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.

#ifndef RB_VFC_ATOMIC_DIAB_INL_INCLUDED
#define RB_VFC_ATOMIC_DIAB_INL_INCLUDED

#if !defined(VFC_COMPILER_DIAB)
    static_assert(false, "A _diab.inl included not using Diab.");
#endif

namespace vfc { namespace intern {
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#if defined (VFC_PLATFORM_EPPC)
    template<> inline void Fence<DummyType>::seqCst()
    {
        __asm volatile ("msync");
    }

    template<> inline void Fence<DummyType>::acqRel()
    {
        Fence<>::seqCst();
    }
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
}} // NS vfc::intern

#endif
