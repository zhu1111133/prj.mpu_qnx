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
/// @file  ippc_shm_handler.h
//=============================================================================

#ifndef IPPC_SHM_HANDLER_H
#define IPPC_SHM_HANDLER_H

#include <stdint.h>

#include "ippc/ippc_status.h"
#include "ippc_shm/ippc_alloc.h"
#include "ippc_registry/ippc_registry.h"

//! Shared memory allocator struct
typedef struct
{
    //! IPPC allocator struct
    SIppcAlloc m_alloc;
    //! Pointer towards registry
    SIppcRegistry* m_registry;
} SIppcShmHandler;

//! Macro to calculate the meta data size of a registry that can store a certain amount of port systems.
//! Can be used both at compile time and runtime.
//! @param f_entry_count The number of entries that the registry can store.
//! @return Returns the number of bytes needed to store the registry metadata.
#define IPPC_SHM_HANDLER_GET_REGISTRY_SIZE(f_entry_count) (sizeof(SIppcRegistryMeta) + \
(sizeof(SIppcRegistryEntry) * (size_t)f_entry_count))

//! Macro to calculate size of port system in shared memory
//! Can be used both at compile time and runtime.
//! @param f_chunk_size The size of a chunk in the buffer. Recommended to use sizeof() for this parameter.
//! @param f_chunk_count The number of chunks in the buffer
//! @param f_receiver_count The number of receivers attached to the sender port.
//! @return Returns the number of bytes needed to store the port system.
#define IPPC_SHM_HANDLER_GET_SIZE(f_chunk_size, f_chunk_count, f_receiver_count) ( \
sizeof(SIppcSenderMeta) + sizeof(SIppcBufferMeta) + \
(sizeof(SIppcReceiverMeta) * (size_t)f_receiver_count) + \
IPPC_CALC_BUFFER_SIZE(f_chunk_size, f_chunk_count))

//! Macro used to calculate the space occupied by the synchronization objects.
//! Can be used both at compile time and runtime.
//! Only applicable on POSIX systems and in shared memory based registries!
//! @param f_sync_count The numbef of synchronization objects.
//! @return Returns the amount of bytes needed to store the synchronization objects.
#define IPPC_SHM_HANDLER_GET_SYNC_SIZE(f_sync_count) (sizeof(SIppcSync) * (size_t)f_sync_count)

//! Function used to initialize buffer meta data and then create an empty registry in the shared memory.
//! Registries and shared memories created by this function use shared memory address translation.
//! @param f_handler Pointer to the shared memory handler struct
//! @param f_registry Pointer to the registry struct
//! @param f_ptr Pointer to the buffer that can be used my the shared memory allocator
//! @param f_size Size of the buffer used by the shared memory allocator
//! @param f_entry_count The number of entries to reserve for the registry.
//! @return Returns E_IPPC_OK if the shared memory handler was properly initialized, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_handler_init_shm(SIppcShmHandler* const f_handler,
                                        SIppcRegistry* const f_registry,
                                                 void* const f_ptr,
                                                const size_t f_size,
                                              const uint32_t f_entry_count);

//! Function used to initialize buffer meta data and then create an empty registry in the shared memory.
//! Registries and shared memories created by this function do not use address translation and assume a flat memory map.
//! @param f_handler Pointer to the shared memory handler struct
//! @param f_registry Pointer to the registry struct
//! @param f_ptr Pointer to the buffer that can be used my the shared memory allocator
//! @param f_size Size of the buffer used by the shared memory allocator
//! @param f_entry_count The number of entries to reserve for the registry.
//! @return Returns E_IPPC_OK if the shared memory handler was properly initialized, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_handler_init_baremetal(SIppcShmHandler* const f_handler,
                                              SIppcRegistry* const f_registry,
                                                       void* const f_ptr,
                                                      const size_t f_size,
                                                    const uint32_t f_entry_count);
// #ifdef __QNX__
//! Function used to initialize buffer meta data and then create an empty registry in the shared memory.
//! Registries and shared memories created by this function use physical memory address translation.
//! The address translation used by this function relies on QNX APIs and as such is only available on QNX.
//! @param f_handler Pointer to the shared memory handler struct
//! @param f_registry Pointer to the registry struct
//! @param f_ptr Pointer to the buffer that can be used my the shared memory allocator
//! @param f_size Size of the buffer used by the shared memory allocator
//! @param f_entry_count The number of entries to reserve for the registry.
//! @param f_offset The physical offset to apply to every allocated element.
//! @return Returns E_IPPC_OK if the shared memory handler was properly initialized, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_handler_init_physical(SIppcShmHandler* const f_handler,
                                             SIppcRegistry* const f_registry,
                                                      void* const f_ptr,
                                                     const size_t f_size,
                                                   const uint32_t f_entry_count,
                                             const IPPC_XARCH_PTR f_offset);
// #endif

//! Function used to create a port system via the shared memory allocator.
//! @param f_handler Pointer to the shared memory handler struct
//! @param f_id The ID of the port system. This ID can be later used to attach to ports via the registry.
//! @param f_chunk_size The size of a chunk in the buffer. Recommended to use sizeof() for this parameter.
//! @param f_chunk_count The number of chunks in the buffer
//! @param f_receiver_count The number of receivers attached to the sender port.
//! @return Returns E_IPPC_OK if the port system was created successfully, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_handler_create(SIppcShmHandler* const f_handler,
                                            const uint32_t f_id,
                                              const size_t f_chunk_size,
                                            const uint32_t f_chunk_count,
                                            const uint32_t f_receiver_count);

// #if defined(__QNX__) || defined(__linux__)
//! Function used to create synchronization objects via the shared memory allocator.
//! This function can only be called once with the correct amount of sync objects. Successive calls shall fail!
//! This function is only available on POSIX systems and can only be used on a shared memory based registry.
//! @param f_handler Pointer to the shared memory handler struct
//! @param f_sync_count The number of sync objects to create.
//! @return Returns E_IPPC_OK if the port system was created successfully, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_handler_create_sync(SIppcShmHandler* const f_handler,
                                                 const uint32_t f_sync_count);
// #endif //defined(__QNX__) || defined(__linux__)

#endif //IPPC_SHM_HANDLER_H
