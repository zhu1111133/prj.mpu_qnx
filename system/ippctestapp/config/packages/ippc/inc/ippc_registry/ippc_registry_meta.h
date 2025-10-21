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
/// @file  ippc_registry_meta.h
//=============================================================================

#ifndef IPPC_REGISTRY_META_H
#define IPPC_REGISTRY_META_H

#include <stdint.h>

#include "ippc_hw/ippc_hw.h"
#include "ippc/ippc_sender_meta.h"

//! Struct used to store entries for a registry
typedef struct
{
    //! ID of the entry
    uint32_t m_id;
    //! Number of receivers
    uint32_t m_receiver_count;
    //! Cross architectural pointer towards the sender port
    IPPC_XARCH_PTR m_sender;
    //! Cross architectural pointer towards the buffer
    IPPC_XARCH_PTR m_buffer_meta;
    //! Array of cross architectural pointers towards the receivers
    IPPC_XARCH_PTR m_receivers[IPPC_SENDER_MAX_RECEIVERS];
} SIppcRegistryEntry;

//! Registry meta data

//! This struct describes the entire structure / memory layout of a registry.
//! As long as this struct stays at the same position in memory the registry will remain functional
//! regardless of any other memory layout changes.
typedef struct
{
    //! Magic pattern at the beginning of the registry meta data
    uint32_t m_magic_pattern_start;
    // uint32_t m_reserved;
    //! Cross architectural pointer towards the array of registry entries
    IPPC_XARCH_PTR m_entries;
    //! Cross architectural pointer towards the array of synch objects.
    //! This is only applicable for shared memory registries used exclusively on POSIX systems
    IPPC_XARCH_PTR m_syncs;
    //! The number of entries in the registry
    uint32_t m_count;
    //! The maximum number of entries in the registry
    uint32_t m_count_max;
    //! The number of semaphores attached to the registry. Always 0 for any registry used on non-POSIX systems.
    uint32_t m_sync_count;
    //! Finalized flag, used to indicate registry is ready to be used and cannot be modified anymore
    uint32_t m_finalized;
    //! Magic pattern at the end of the registry meta data
    uint32_t m_magic_pattern_end;
} SIppcRegistryMeta;

//! Initialize registry meta data
//! @param f_registry_meta Pointer to the registry meta data struct
//! @param f_entry_array Pointer to the array of registry entries
//! @param f_count_max Number of entries in the registry entry array, the capacity of the registry
void ippc_registry_meta_init(SIppcRegistryMeta* const f_registry_meta,
                      const SIppcRegistryEntry* const f_entry_array,
                                       const uint32_t f_count_max);

//! Initialize registry meta data where the entry array is specified via a cross architectural pointer
//! @param f_registry_meta Pointer to the registry meta data struct
//! @param f_entry_array Cross architectural pointer to the array of registry entries
//! @param f_count_max Number of entries in the registry entry array, the capacity of the registry
void ippc_registry_meta_init_xarch(SIppcRegistryMeta* const f_registry_meta,
                                       const IPPC_XARCH_PTR f_entry_array,
                                             const uint32_t f_count_max);

//! Finalize registry meta data.
//! A finalized registry cannot be changed via API calls anymore, adding more ports after this is not possible.
//! A registry needs to be finalized before it can be used.
//! @param f_registry_meta Pointer to the registry meta data struct
void ippc_registry_meta_finalize(SIppcRegistryMeta* const f_registry_meta);

//! Checks whether a registry meta data is finalized.
//! @param f_registry_meta Pointer to the registry meta data struct
//! @return Returns E_IPPC_OK if the registry is finalized, E_IPPC_FAIL otherwise.
EIppcStatus ippc_registry_meta_is_finalized(const SIppcRegistryMeta* const f_registry_meta);

//! Checks whether the start and end magic pattern is correct in a registry meta data struct.
//! @param f_registry_meta Pointer to the registry meta data struct
//! @return Returns E_IPPC_OK if the registry meta data magic pattern is valid, E_IPPC_FAIL otherwise.
EIppcStatus ippc_registry_meta_valid(const SIppcRegistryMeta* const f_registry_meta);

#endif //IPPC_REGISTRY_META_H
