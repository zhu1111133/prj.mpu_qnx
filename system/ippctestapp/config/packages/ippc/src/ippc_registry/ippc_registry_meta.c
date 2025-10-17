//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//=============================================================================
//  P R O J E C T   I N F O R M A T I O N
//-----------------------------------------------------------------------------
//     Projectname: IPPC
//  Target systems: cross platform
//       Compilers: ISO C compliant or higher
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: Balazs Bellon
//  Department: XC-AS/EPS1
//=============================================================================
/// @file  ippc_registry_meta.c
//=============================================================================

#include "ippc_registry/ippc_registry_meta.h"

//! Internal macro used to define the magic pattern at the beginning of a registry
#define MAGIC_PATTERN_REGISTRY_START        (0xA55AF5A0U)
//! Internal macro used to define the magic pattern at the end of a registry
#define MAGIC_PATTERN_REGISTRY_END          (0x0A5F5AA5U)
//! Internal macro used to define the magic pattern for a finalized registry
#define MAGIC_PATTERN_REGISTRY_FINALIZED    (0xF05AA50FU)

void ippc_registry_meta_init_xarch(SIppcRegistryMeta* const f_registry_meta,
                                       const IPPC_XARCH_PTR f_entry_array,
                                             const uint32_t f_count_max)
{
    f_registry_meta->m_entries             = f_entry_array;
    f_registry_meta->m_syncs               = (uint64_t)0U;
    f_registry_meta->m_count               = 0U;
    f_registry_meta->m_count_max           = f_count_max;
    f_registry_meta->m_sync_count          = 0U;
    f_registry_meta->m_finalized           = 0U;
    IPPC_MEMORY_BARRIER();
    //make sure finalized flag is set to 0U before the magic pattern is valid
    f_registry_meta->m_magic_pattern_start = MAGIC_PATTERN_REGISTRY_START;
    f_registry_meta->m_magic_pattern_end   = MAGIC_PATTERN_REGISTRY_END;
}

void ippc_registry_meta_init(SIppcRegistryMeta* const f_registry_meta,
                      const SIppcRegistryEntry* const f_entry_array,
                                       const uint32_t f_count_max)
{
    // PRQA S 3212 2 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
    ippc_registry_meta_init_xarch(f_registry_meta,
                CAST_PTR_TO_XAPTR(f_entry_array),
                                  f_count_max);

}

void ippc_registry_meta_finalize(SIppcRegistryMeta* const f_registry_meta)
{
    //make sure all values reach memory before the finalized flag is valid
    IPPC_MEMORY_BARRIER();
    f_registry_meta->m_finalized = MAGIC_PATTERN_REGISTRY_FINALIZED;
    //make sure data is in consistent after finalize is finished
    IPPC_SYNC_BARRIER();
}

EIppcStatus ippc_registry_meta_is_finalized(const SIppcRegistryMeta* const f_registry_meta)
{
    EIppcStatus status = E_IPPC_FAIL;
    // printf("Size of SIppcRegistryMeta: %zu\n", sizeof(SIppcRegistryMeta));
    // printf("Offset m_magic_pattern_start: %zu\n", offsetof(SIppcRegistryMeta, m_magic_pattern_start));
    // printf("Offset m_entries: %zu\n", offsetof(SIppcRegistryMeta, m_entries));
    // printf("Offset m_syncs: %zu\n", offsetof(SIppcRegistryMeta, m_syncs));
    // printf("Offset m_count: %zu\n", offsetof(SIppcRegistryMeta, m_count));
    // printf("Offset m_count_max: %zu\n", offsetof(SIppcRegistryMeta, m_count_max));
    // printf("Offset m_sync_count: %zu\n", offsetof(SIppcRegistryMeta, m_sync_count));
    // printf("Offset m_finalized: %zu\n", offsetof(SIppcRegistryMeta, m_finalized));
    // printf("Offset m_magic_pattern_end: %zu\n", offsetof(SIppcRegistryMeta, m_magic_pattern_end));

    // printf("f_registry_meta->m_magic_pattern_start:0x%lx, f_registry_meta->m_entries:0x%lx \n",f_registry_meta->m_magic_pattern_start,f_registry_meta->m_entries);
    // printf("f_registry_meta->m_syncs:0x%lx, f_registry_meta->m_count:0x%lx,f_registry_meta->m_count_max:0x%lx \n",f_registry_meta->m_syncs,f_registry_meta->m_count,f_registry_meta->m_count_max);
    // printf(" f_registry_meta->m_sync_count:0x%lx \n", f_registry_meta->m_sync_count);
    // printf("f_registry_meta->m_finalized:0x%lx ,f_registry_meta->m_magic_pattern_end :0x%lx \n",f_registry_meta->m_finalized,f_registry_meta->m_magic_pattern_end);
    //printf("f_registry_meta->m_reserved:0x%x,f_registry_meta->m_reserved1:0x%x \n", f_registry_meta->m_reserved, f_registry_meta->m_reserved1);
    if (MAGIC_PATTERN_REGISTRY_FINALIZED == f_registry_meta->m_finalized &&
        E_IPPC_OK == ippc_registry_meta_valid(f_registry_meta))
    {
        status = E_IPPC_OK;
    }

    return status;
}

EIppcStatus ippc_registry_meta_valid(const SIppcRegistryMeta* const f_registry_meta)
{
    EIppcStatus status = E_IPPC_FAIL;
    // printf("f_registry_meta->m_magic_pattern_start:0x%lx,f_registry_meta->m_magic_pattern_end:0x%x \n",f_registry_meta->m_magic_pattern_start,f_registry_meta->m_magic_pattern_end);
    if (MAGIC_PATTERN_REGISTRY_START == f_registry_meta->m_magic_pattern_start &&
          MAGIC_PATTERN_REGISTRY_END == f_registry_meta->m_magic_pattern_end)
    {
        status = E_IPPC_OK;
    }

    return status;
}
