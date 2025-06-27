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
/// @file  ippc_shm.h
//=============================================================================

#ifndef IPPC_SHM_H
#define IPPC_SHM_H

#include "ippc/ippc_status.h"
#include "ippc_registry/ippc_registry.h"
#include "ippc_shm/ippc_shm_handler.h"

//! Function used to create a new shared memory object for a shared memory registry
//! @param f_handler Pointer to the shared memory handler struct
//! @param f_registry Pointer to the registry struct
//! @param f_shm Name of the shared memory object to create
//! @param f_size Size of the shared memory object to be created
//! @param f_entry_count The number of entries to reserve for the registry.
//! @return Returns E_IPPC_OK if the shared memory object was created successfully, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_create(SIppcShmHandler* const f_handler,
                              SIppcRegistry* const f_registry,
                                 const char* const f_shm,
                                      const size_t f_size,
                                    const uint32_t f_entry_count);

//! Function used to check if a shared memory object exists with a valid registry inside
//! @param f_shm Name of the shared memory object
//! @return Returns E_IPPC_OK if the shared memory object exists with a valid registry inside, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_exists(const char* const f_shm);

//! Attach registry to the registry meta data found inside a shared memory object
//! @param f_registry Pointer to the registry struct
//! @param f_shm Name of the shared memory object
//! @return Returns E_IPPC_OK if the attach was successful, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_attach_registry(SIppcRegistry* const f_registry, const char* const f_shm);

//! Helper function used to attach to registry type based off of a parameter.

//! If running on QNX and f_str contains a valid decimal or hexadecimal number the value is parsed
//! and the function attempts to attach to a physical registry located at the address specified by f_str.
//! If f_str does not contain a valid number or this function is called Linux, then f_str is treated as a
//! shared memory object name and the regular shared memory attach function is called.
//! @param f_registry Pointer to the registry struct
//! @param f_str Name of the shared memory object
//! @return Returns E_IPPC_OK if the attach was successful, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_attach_registry_string(SIppcRegistry* const f_registry, const char* const f_str);

//! Function used to close a registry.
//! This unmaps the registry from the current process but does not delete anything in the shared memory object.
//! @param f_registry Pointer to the registry struct
//! @return Returns E_IPPC_OK if the closure was successful, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_close_registry(SIppcRegistry* const f_registry);

//! Function used to unlink a named shared memory object.
//! If all references towards the shared memory object are closed this shall delete the shared memory object.
//! @param f_shm Name of the shared memory object
//! @return Returns E_IPPC_OK if the unlink was successful, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_unlink(const char* const f_shm);

// #ifdef __QNX__
//! Function used to create a new physical memory based registry
//! This function is only available on QNX.
//! @param f_handler Pointer to the shared memory handler struct
//! @param f_registry Pointer to the registry struct
//! @param f_addr Cross architectural pointer towards the shared memory region to use
//! @param f_size Size of the shared memory object to be created
//! @param f_entry_count The number of entries to reserve for the registry.
//! @return Returns E_IPPC_OK if the physical memory based registry was created successfully, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_create_physical(SIppcShmHandler* const f_handler,
                                       SIppcRegistry* const f_registry,
                                       const IPPC_XARCH_PTR f_addr,
                                               const size_t f_size,
                                             const uint32_t f_entry_count);

//! Function used to check if a physical memory based registry exists and is valid
//! This function is only available on QNX.
//! @param f_addr Cross architectural pointer towards the shared memory region to use
//! @return Returns E_IPPC_OK if the physical memory registry is valid, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_exists_physical(const IPPC_XARCH_PTR f_addr);

//! Attach registry to the registry meta data found at a physical address
//! This function is only available on QNX.
//! @param f_registry Pointer to the registry struct
//! @param f_addr Cross architectural pointer towards the shared memory region to use
//! @return Returns E_IPPC_OK if the attach was successful, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_attach_registry_physical(SIppcRegistry* const f_registry, const IPPC_XARCH_PTR f_addr);

//! Function used to close a registry.
//! This unmaps the registry from the current process but does not delete anything in the shared memory object.
//! This function is only available on QNX.
//! @param f_registry Pointer to the registry struct
//! @return Returns E_IPPC_OK if the closure was successful, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_close_registry_physical(SIppcRegistry* const f_registry);

//! Helper function used to map physical addresses into a process.
//! This function is only available on QNX.
//! @param f_addr Cross architectural pointer towards the shared memory region to use
//! @param f_size The size of the mapped physical memory
//! @param f_prot Determines whether this region is mapped as readonly or readwrite.
//! @param f_caching Determines whether this region is mapped as cached or non-cached memory
//! @return Returns a pointer towards the mapped physical section if the mapping was successful, NULL otherwise.
void* ippc_shm_map_physical(const IPPC_XARCH_PTR f_addr,
                                    const size_t f_size,
                             const EIppcProtMode f_prot,
                         const EIppcCachingState f_caching);

//! Helper functions used to unmap physical memory mappings.
//! This function is only available on QNX.
//! @param f_addr Pointer towards shared memory previously mapped with ippc_shm_map_physical()
//! @param f_size The size of the mapped physical memory
//! @return Returns E_IPPC_OK if the unmap successful, E_IPPC_FAIL otherwise.
EIppcStatus ippc_shm_munmap_physical(void* const f_addr, const size_t f_size);
// #endif //__QNX__

#endif //IPPC_SHM_H
