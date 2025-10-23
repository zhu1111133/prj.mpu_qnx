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
/// @file  ippc_shm_handler.c
//=============================================================================

#include "ippc_shm/ippc_shm_handler.h"
#include "ippc/ippc_buffer_meta.h"
#include "ippc/ippc_sender_meta.h"
#include "ippc/ippc_receiver_meta.h"

//! Internal function used to initialize buffer meta data.
//! @param f_handler Pointer to the shared memory handler struct
//! @param f_registry Pointer to the registry struct
//! @param f_entry_count The number of entries to reserve for the registry.
//! @return Returns E_IPPC_OK if the shared memory handler was properly initialized, E_IPPC_FAIL otherwise.
static EIppcStatus ippc_shm_handler_init_intern(SIppcShmHandler* const f_handler,
                                                 SIppcRegistry* const  f_registry,
                                                        const uint32_t f_entry_count)
{
    SIppcAllocResult alloc_result;
    EIppcStatus status = E_IPPC_FAIL;

    f_handler->m_registry = f_registry;
    alloc_result = ippc_alloc_reserve(&f_handler->m_alloc, sizeof(SIppcRegistryMeta));

    //allocation result valid
    if (NULL != alloc_result.m_ptr)
    {
        // PRQA S 0316 1 # Cast from void* to SIppcRegistryMeta* is intentional and necessary
        f_handler->m_registry->m_meta = (SIppcRegistryMeta*)alloc_result.m_ptr;
        // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
        alloc_result = ippc_alloc_reserve(&f_handler->m_alloc, sizeof(SIppcRegistryEntry) * (size_t)f_entry_count);

        //allocation result valid
        if (NULL != alloc_result.m_ptr)
        {
            // PRQA S 0316 1 # Cast from void* to SIppcRegistryEntry* is intentional and necessary
            f_handler->m_registry->m_entries = (SIppcRegistryEntry*)alloc_result.m_ptr;
            ippc_registry_meta_init_xarch(f_handler->m_registry->m_meta, alloc_result.m_offset, f_entry_count);
            status = E_IPPC_OK;
        }
    }

    return status;
}

EIppcStatus ippc_shm_handler_init_shm(SIppcShmHandler* const f_handler,
                                        SIppcRegistry* const f_registry,
                                                 void* const f_ptr,
                                                const size_t f_size,
                                              const uint32_t f_entry_count)
{
    ippc_alloc_init(&f_handler->m_alloc, f_ptr, f_size, (size_t)0U);
    //shared memory address translation
    //this is a flat mmap at the moment
    f_registry->m_addrtr = E_IPPC_ADDRTR_SHMEM;
    // PRQA S 0316 1 # Cast from void* to uint8_t* is intentional and necessary
    f_registry->m_addrtr_ptr = (uint8_t*)f_ptr;
    return ippc_shm_handler_init_intern(f_handler,
                                        f_registry,
                                        f_entry_count);
}

EIppcStatus ippc_shm_handler_init_baremetal(SIppcShmHandler* const f_handler,
                                              SIppcRegistry* const f_registry,
                                                       void* const f_ptr,
                                                      const size_t f_size,
                                                    const uint32_t f_entry_count)
{
    ippc_alloc_init_offset(&f_handler->m_alloc, f_ptr, f_size, (size_t)0U, (size_t)f_ptr);
    //no address translatio needed for baremetal
    f_registry->m_addrtr = E_IPPC_ADDRTR_NONE;
    f_registry->m_addrtr_ptr = (uint8_t*)NULL;
    return ippc_shm_handler_init_intern(f_handler,
                                        f_registry,
                                        f_entry_count);
}

// #ifdef __QNX__
EIppcStatus ippc_shm_handler_init_physical(SIppcShmHandler* const f_handler,
                                             SIppcRegistry* const f_registry,
                                                      void* const f_ptr,
                                                     const size_t f_size,
                                                   const uint32_t f_entry_count,
                                             const IPPC_XARCH_PTR f_offset)
{
    // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
    ippc_alloc_init_offset(&f_handler->m_alloc, f_ptr, f_size, 0UL, (size_t)f_offset);
    //physical address translation for physical memory mapping
    f_registry->m_addrtr = E_IPPC_ADDRTR_PHYSICAL;
    f_registry->m_addrtr_ptr = (uint8_t*)NULL;
    return ippc_shm_handler_init_intern(f_handler,
                                        f_registry,
                                        f_entry_count);
}
// #endif

EIppcStatus ippc_shm_handler_create(SIppcShmHandler* const f_handler,
                                            const uint32_t f_id,
                                              const size_t f_chunk_size,
                                            const uint32_t f_chunk_count,
                                            const uint32_t f_receiver_count)
{
    uint32_t i;
    EIppcStatus status = E_IPPC_FAIL;

    //check if receiver count is valid
    if (IPPC_SENDER_MAX_RECEIVERS >= f_receiver_count)
    {
        //check if registry is still modifiable
        if (E_IPPC_OK != ippc_registry_is_finalized(f_handler->m_registry))
        {
            SIppcAllocResult alloc_result_sender;
            SIppcAllocResult alloc_result_buffer;
            SIppcAllocResult alloc_result_buffer_data;

            // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
            uint32_t buffer_size = (uint32_t)IPPC_CALC_BUFFER_SIZE(f_chunk_size, f_chunk_count);

            alloc_result_sender = ippc_alloc_reserve(&f_handler->m_alloc, sizeof(SIppcSenderMeta));
            alloc_result_buffer = ippc_alloc_reserve(&f_handler->m_alloc, sizeof(SIppcBufferMeta));
            // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
            alloc_result_buffer_data = ippc_alloc_reserve(&f_handler->m_alloc, (size_t)buffer_size);

            //allocation results valid
            if (NULL != alloc_result_sender.m_ptr &&
                NULL != alloc_result_buffer.m_ptr &&
                NULL != alloc_result_buffer_data.m_ptr)
            {
                EIppcStatus status_buffer_init;
                EIppcStatus status_sender_init;
                // PRQA S 0316 1 # Cast from void* to SIppcSenderMeta* is intentional and necessary
                SIppcSenderMeta* sender_meta = (SIppcSenderMeta*)alloc_result_sender.m_ptr;
                // PRQA S 0316 1 # Cast from void* to SIppcBufferMeta* is intentional and necessary
                SIppcBufferMeta* buffer_meta = (SIppcBufferMeta*)alloc_result_buffer.m_ptr;

                status_buffer_init = ippc_buffer_meta_init_xarch(buffer_meta,
                                                     alloc_result_buffer_data.m_offset,
                                                     // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
                                                     (uint32_t)alloc_result_buffer_data.m_size,
                                                     // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
                                                     (uint32_t)f_chunk_size,
                                                     f_chunk_count,
                                                     E_IPPC_NON_CACHED);
                status_sender_init = ippc_sender_meta_init_xarch(sender_meta, alloc_result_buffer.m_offset);

                if (E_IPPC_OK == status_buffer_init && E_IPPC_OK == status_sender_init)
                {
                    for (i = 0; i < f_receiver_count; ++i)
                    {
                        SIppcAllocResult alloc_result_receiver = ippc_alloc_reserve(&f_handler->m_alloc, sizeof(SIppcReceiverMeta));

                        //allocation result valid
                        if (NULL != alloc_result_receiver.m_ptr)
                        {
                            // PRQA S 0316 1 # Cast from void* to SIppcReceiverMeta* is intentional and necessary
                            SIppcReceiverMeta* f_receiver_meta = (SIppcReceiverMeta*)alloc_result_receiver.m_ptr;
                            ippc_receiver_meta_init(f_receiver_meta);
                            status = ippc_sender_meta_connect_xarch(sender_meta, f_receiver_meta, alloc_result_receiver.m_offset);
                        }
                        else
                        {
                            ippc_error_handler(E_IPPC_SHM_HANDLER_CREATE_ERROR, (void*)f_handler, (void*)f_handler->m_registry);
                            status = E_IPPC_FAIL;
                        }
                    }
                }

                if (E_IPPC_OK == status)
                {
                    status = ippc_registry_add_xarch(f_handler->m_registry,
                                                     sender_meta,
                                                     alloc_result_sender.m_offset,
                                                     f_id);
                }
                else
                {
                    ippc_error_handler(E_IPPC_SHM_HANDLER_CREATE_ERROR, (void*)f_handler, (void*)f_handler->m_registry);
                }
            }
        }
        else
        {
            //registry already finalized and not allowed to be modified
            ippc_error_handler(E_IPPC_REGISTRY_FINALIZED, (void*)f_handler, (void*)f_handler->m_registry);
        }
    }
    else
    {
        //invalid parameters passed to function
        ippc_error_handler(E_IPPC_SHM_HANDLER_CREATE_ERROR, (void*)f_handler, (void*)f_handler->m_registry);
    }

    return status;
}

// #if defined(__QNX__) || defined(__linux__)
EIppcStatus ippc_shm_handler_create_sync(SIppcShmHandler* const f_handler,
                                                 const uint32_t f_sync_count)
{
    EIppcStatus status = E_IPPC_FAIL;

    //check if registry is still modifiable
    if (E_IPPC_OK != ippc_registry_is_finalized(f_handler->m_registry))
    {
        if (0UL == f_handler->m_registry->m_meta->m_syncs && 0U == f_handler->m_registry->m_meta->m_sync_count)
        {
            uint32_t i;
            SIppcAllocResult alloc_result_syncs;
            alloc_result_syncs = ippc_alloc_reserve(&f_handler->m_alloc, sizeof(SIppcSync) * f_sync_count);

            //allocation result valid
            if (NULL != alloc_result_syncs.m_ptr)
            {
                // PRQA S 0316 1 # Cast from void* to SIppcSync* is intentional and necessary
                SIppcSync* sync_array = (SIppcSync*)alloc_result_syncs.m_ptr;
                status = E_IPPC_OK;

                for (i = 0; i < f_sync_count; ++i)
                {
                    EIppcStatus ret = ippc_shm_sync_init(&sync_array[i]);

                    if (E_IPPC_OK != ret)
                    {
                        status = E_IPPC_FAIL;
                    }
                }

                if (E_IPPC_OK == status)
                {
                    f_handler->m_registry->m_syncs = sync_array;
                    f_handler->m_registry->m_meta->m_syncs = alloc_result_syncs.m_offset;
                    f_handler->m_registry->m_meta->m_sync_count = f_sync_count;
                }
            }
        }
    }
    else
    {
        //registry already finalized and not allowed to be modified
        ippc_error_handler(E_IPPC_REGISTRY_FINALIZED, (void*)f_handler, (void*)f_handler->m_registry);
    }

    return status;
}
// #endif
