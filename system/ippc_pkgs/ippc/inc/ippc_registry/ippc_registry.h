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
/// @file  ippc_registry.h
//=============================================================================

#ifndef IPPC_REGISTRY_H
#define IPPC_REGISTRY_H

#include <stddef.h>
#include <stdint.h>

#include "ippc_registry/ippc_registry_meta.h"
#include "ippc_hw/ippc_hw.h"
#include "ippc_mta/ippc_observer.h"
#include "ippc/ippc_sender.h"
#include "ippc/ippc_status.h"

// #if defined(__QNX__) || defined(__linux__)
#include "ippc_shm/ippc_shm_sync.h"
// #endif

//! Enum used to define memory mapping used by a registry.
typedef enum
{
    //! Flat memory map, no translation, used for baremetal systems.
    E_IPPC_ADDRTR_NONE,
    //! Phyisical memory mapping.
    //! Physical addresses in the memory shall be mapped into a processes address space.
    //! This is only available on QNX.
    E_IPPC_ADDRTR_PHYSICAL,
    //! Shared memory mapping.
    //! Offsets inside of a shared memory object shall be mapped into a processes address space.
    //! This is available on QNX and Linux, used for registries that are created for process to process communication.
    E_IPPC_ADDRTR_SHMEM
} EIppcAddressTranslation; // PRQA S 4641 # EIppc is a unique identifier to IPPC

//! Struct used for local access towards registry meta data.
typedef struct
{
    //! Pointer towards registry metadata
    SIppcRegistryMeta*  m_meta;
    //! Pointer towards registry entries
    SIppcRegistryEntry* m_entries;
// #if defined(__QNX__) || defined(__linux__)
    //! Pointer towards semaphores. Only applicable for POSIX systems and shared memory object registries.
    SIppcSync*          m_syncs;
// #endif
    //! Address translation pointer. Only used for POSIX shared memory files.
    uint8_t*            m_addrtr_ptr;
    //! File descriptor. Only used for POSIX shared memory registries.
    int32_t             m_fd_shm;
    //! Variable used to determine address translation type
    EIppcAddressTranslation m_addrtr;
} SIppcRegistry;

//! Function used to add a port system to the registry via the sender meta data
//! A sender port must have all receiver ports connected to it before adding it to a registry.
//! @param f_registry Pointer to the registry data struct
//! @param f_sender_meta Pointer to the sender meta data
//! @param f_id ID assigned with the port system stored in the registry.
//! @return Returns E_IPPC_OK if adding the port system to the registry was successful, E_IPPC_FAIL otherwise.
EIppcStatus ippc_registry_add(const SIppcRegistry* const f_registry,
                            const SIppcSenderMeta* const f_sender_meta,
                                          const uint32_t f_id);

//! Function used to add a port system to the registry via the sender meta data using a cross architectural pointer.
//! This function is used in cases where address translation is needed and a local pointer might not match
//! the location of a port in a shared memory section.
//! A sender port must have all receiver ports connected to it before adding it to a registry.
//! @param f_registry Pointer to the registry data struct
//! @param f_sender_meta Pointer to the sender meta data
//! @param f_sender_meta_xarch Cross architectural pointer to the sender meta data.
//! Either a physical address or shared memory offset.
//! @param f_id ID assigned with the port system stored in the registry.
//! @return Returns E_IPPC_OK if adding the port system to the registry was successful, E_IPPC_FAIL otherwise.
EIppcStatus ippc_registry_add_xarch(const SIppcRegistry* const f_registry,
                                  const SIppcSenderMeta* const f_sender_meta,
                                          const IPPC_XARCH_PTR f_sender_meta_xarch,
                                                const uint32_t f_id);


//! Attach a registry struct to a registry meta data struct, no address translation used
//! @param f_registry Pointer to the registry struct
//! @param f_registry_meta Pointer to the registry meta data struct
//! @return Returns E_IPPC_OK if attaching the registry was successful, E_IPPC_FAIL otherwise.
EIppcStatus ippc_registry_attach(SIppcRegistry* const f_registry, SIppcRegistryMeta* const f_registry_meta);

//! Attach a registry struct to a registry meta data struct, no address translation used
//! @param f_registry Pointer to the registry struct
//! @param f_registry_meta Cross architectural pointer to the registry meta data struct
//! @return Returns E_IPPC_OK if attaching the registry was successful, E_IPPC_FAIL otherwise.
EIppcStatus ippc_registry_attach_xarch(SIppcRegistry* const f_registry, const IPPC_XARCH_PTR f_registry_meta);

//! Finalize registry.
//! A finalized registry cannot be changed via API calls anymore, adding more ports after this is not possible.
//! A registry needs to be finalized before it can be used.
//! @param f_registry Pointer to the registry struct
void ippc_registry_finalize(const SIppcRegistry* const f_registry);

//! Checks whether a registry is finalized.
//! @param f_registry Pointer to the registry struct
//! @return Returns E_IPPC_OK if the registry is finalized, E_IPPC_FAIL otherwise.
EIppcStatus ippc_registry_is_finalized(const SIppcRegistry* const f_registry);

//! Find the entry in the registry corresponding to the given ID.
//! @param f_registry Pointer to the registry struct
//! @param f_id The ID to search for
//! @return Returns a pointer to the entry if found.
//! If an entry with a matching ID is not present in the registry a NULL pointer is returned.
SIppcRegistryEntry* ippc_registry_find_entry(const SIppcRegistry* const f_registry, const uint32_t f_id);

//! Translate an address into a pointer via the registries address translation method, returning a readonly pointer.
//! Can be used by tools to gather information and statistics from a registry without risking data corruption.
//! @param f_registry Pointer to the registry struct
//! @param f_ptr Cross architectural pointer to be translated by the registry
//! @param f_size Size of the memory region to be translated
//! @return Returns a pointer to the translated memory region, or a NULL pointer if an error occurred
const void* ippc_registry_translate_address_readonly(const SIppcRegistry* const f_registry,
                                                           const IPPC_XARCH_PTR f_ptr,
                                                                   const size_t f_size);

//! Attach a sender port to a port system with the corresponding ID.
//! @param f_registry Pointer to the registry struct
//! @param f_sender Pointer to the sender port struct
//! @param f_id The ID of the port system to attach to
//! @param f_chunk_size The size of the interface in use by the port system.
//! This is used to verify that the interface sizes match on all sides.
//! @return Returns E_IPPC_OK if the sender port was attached successfully, E_IPPC_FAIL if an occurred.
EIppcStatus ippc_registry_sender_attach(const SIppcRegistry* const f_registry,
                                                SIppcSender* const f_sender,
                                                    const uint32_t f_id,
                                                      const size_t f_chunk_size);

//! Attach a receiver port to a port system with the corresponding ID.
//! @param f_registry Pointer to the registry struct
//! @param f_receiver Pointer to the receiver port struct
//! @param f_id The ID of the port system to attach to
//! @param f_receiver_index The index of the receiver port.
//! Valid values are [0-N] where N is the number of receivers attached to a sender minus one.
//! @param f_chunk_size The size of the interface in use by the port system.
//! This is used to verify that the interface sizes match on all sides.
//! @param f_keep_count Number of elements to keep between update / cleanup cycles
//! @return Returns E_IPPC_OK if the receiver port was attached successfully, E_IPPC_FAIL if an occurred.
EIppcStatus ippc_registry_receiver_attach(const SIppcRegistry* const f_registry,
                                                SIppcReceiver* const f_receiver,
                                                      const uint32_t f_id,
                                                      const uint32_t f_receiver_index,
                                                        const size_t f_chunk_size,
                                                      const uint32_t f_keep_count);

//! Attach an observer port to a port system with the corresponding ID.
//! This is used for non-intrusive measurement of the port system.
//! @param f_registry Pointer to the registry struct
//! @param f_observer Pointer to the observer port struct
//! @param f_id The ID of the port system to attach to
//! @return Returns E_IPPC_OK if the observer port was attached successfully, E_IPPC_FAIL if an occurred.
EIppcStatus ippc_registry_observer_attach(const SIppcRegistry* const f_registry,
                                                SIppcObserver* const f_observer,
                                                      const uint32_t f_id);
// #if defined(__QNX__) || defined(__linux__)
//! Attach a sync object pointer to a sync object in a shared memory registry.
//! This function is only available on Linux or QNX and is only usable for shared memory registries.
//! @param f_registry Pointer to the registry struct
//! @param f_sync Pointer to a synch struct pointer.
//! @param f_id The ID of the sync object to attach to
//! @return Returns E_IPPC_OK if the sync object was attached successfully, E_IPPC_FAIL if an occurred.
EIppcStatus ippc_registry_sync_attach(const SIppcRegistry* const f_registry,
                                               SIppcSync** const f_sync,
                                                  const uint32_t f_id);
// #endif //defined(__QNX__) || defined(__linux__)
#endif //IPPC_REGISTRY_H
