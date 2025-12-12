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
/// @file  ippc_registry.c
//=============================================================================

#include "ippc_registry/ippc_registry.h"

//! Internal function used to do address translation and to map shared memory into a process
//! @param f_registry Pointer to the registry struct
//! @param f_size Cross architectural pointer to be translated by the registry
//! @param f_size Size of the memory region to be translated
//! @param f_prot Used to specify the protection of a mapped region, can be either readonly or readwrite.
//! @param f_caching Used to specify the caching of a mapped region, can be either cached or non cached.
//! @return Returns a pointer to the translated memory region, or a NULL pointer if an error occurred
static void* ippc_registry_translate_address(const SIppcRegistry* const f_registry,
                                                   const IPPC_XARCH_PTR f_ptr,
                                                           const size_t f_size,
                                                    const EIppcProtMode f_prot,
                                                const EIppcCachingState f_caching);

//! Internal function used to do address translation and to map shared memory into a process
//! @param f_registry Pointer to the registry struct
//! @param f_buffer Pointer to the local buffer struct
//! @param f_entry Pointer to the registry entry struct
//! @param f_prot Used to specify the protection of a mapped buffer, can be either readonly or readwrite.
//! @return Returns E_IPPC_OK if the mapping of the buffer was successful, E_IPPC_FAIL otherwise.
static EIppcStatus ippc_registry_buffer_attach(const SIppcRegistry* const f_registry,
                                                       SIppcBuffer* const f_buffer,
                                          const SIppcRegistryEntry* const f_entry,
                                                      const EIppcProtMode f_prot);

//! Function used to check if a sender port was already added to the registry under a different ID before.
//! @param f_registry Pointer to the registry data struct
//! @param f_sender_meta_xarch Cross architectural pointer to the sender meta data.
//! @return Returns E_IPPC_OK if no duplicate exists, E_IPPC_FAIL otherwise.
static EIppcStatus ippc_registry_check_duplicate_port(const SIppcRegistry* const f_registry, const IPPC_XARCH_PTR f_sender_meta_xarch);


EIppcStatus ippc_registry_add_xarch(const SIppcRegistry* const f_registry,
                                  const SIppcSenderMeta* const f_sender_meta,
                                          const IPPC_XARCH_PTR f_sender_meta_xarch,
                                                const uint32_t f_id)
{
    EIppcStatus status = E_IPPC_FAIL;
    SIppcRegistryMeta* meta = f_registry->m_meta;

    if (E_IPPC_OK != ippc_registry_meta_is_finalized(meta))
    {
        if (meta->m_count < meta->m_count_max)
        {
            if (NULL == ippc_registry_find_entry(f_registry, f_id))
            {
                if (E_IPPC_OK == ippc_registry_check_duplicate_port(f_registry, f_sender_meta_xarch))
                {
                    uint32_t i;
                    SIppcRegistryEntry* entry = &f_registry->m_entries[meta->m_count];

                    entry->m_id = f_id;
                    entry->m_receiver_count = f_sender_meta->m_receiver_count;
                    entry->m_sender = f_sender_meta_xarch;
                    entry->m_buffer_meta = f_sender_meta->m_buffer_meta;

                    for (i = 0U; i < IPPC_SENDER_MAX_RECEIVERS; ++i)
                    {
                        entry->m_receivers[i] = f_sender_meta->m_receivers[i];
                    }

                    meta->m_count++;
                    status = E_IPPC_OK;
                }
                else
                {
                    //sender port meta data is already present in registry under a different ID
                    ippc_error_handler(E_IPPC_REGISTRY_DUPLICATE_SENDER, (const void*)f_registry, (const void*)f_sender_meta);
                }
            }
            else
            {
                //ID is already present in registry
                ippc_error_handler(E_IPPC_REGISTRY_DUPLICATE_ID, (const void*)f_registry, (const void*)f_sender_meta);
            }
        }
        else
        {
            //registry is full, no space for any more entries
            ippc_error_handler(E_IPPC_REGISTRY_FULL, (const void*)f_registry, (const void*)f_sender_meta);
        }
    }
    else
    {
        //registry already finalized and not allowed to be modified
        ippc_error_handler(E_IPPC_REGISTRY_FINALIZED, (const void*)f_registry, (const void*)f_sender_meta);
    }

    return status;
}

EIppcStatus ippc_registry_add(const SIppcRegistry* const f_registry,
                            const SIppcSenderMeta* const f_sender_meta,
                                          const uint32_t f_id)
{
    // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
    return ippc_registry_add_xarch(f_registry, f_sender_meta, CAST_PTR_TO_XAPTR(f_sender_meta), f_id);
}

EIppcStatus ippc_registry_attach(SIppcRegistry* const f_registry, SIppcRegistryMeta* const f_registry_meta)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (NULL != f_registry &&
        NULL != f_registry_meta &&
         0UL != f_registry_meta->m_entries &&
         E_IPPC_OK == ippc_registry_meta_valid(f_registry_meta))
    {
        f_registry->m_meta = f_registry_meta;
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        f_registry->m_entries = CAST_XAPTR_TO_PTR(SIppcRegistryEntry*, f_registry_meta->m_entries);
        f_registry->m_fd_shm = -1;
        f_registry->m_addrtr = E_IPPC_ADDRTR_NONE;
        f_registry->m_addrtr_ptr = NULL;
// #if defined(__QNX__) || defined(__linux__)
        f_registry->m_syncs = NULL;
// #endif
        status = E_IPPC_OK;
    }
    else
    {
        //parameters or registry metadata invalid
        ippc_error_handler(E_IPPC_REGISTRY_INVALID, (const void*)f_registry, (const void*)f_registry_meta);
    }

    return status;
}

EIppcStatus ippc_registry_attach_xarch(SIppcRegistry* const f_registry, const IPPC_XARCH_PTR f_registry_meta)
{
    // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
    return ippc_registry_attach(f_registry, CAST_XAPTR_TO_PTR(SIppcRegistryMeta*, f_registry_meta));
}

void ippc_registry_finalize(const SIppcRegistry* const f_registry)
{
    ippc_registry_meta_finalize(f_registry->m_meta);
}

EIppcStatus ippc_registry_is_finalized(const SIppcRegistry* const f_registry)
{
    return ippc_registry_meta_is_finalized(f_registry->m_meta);
}

SIppcRegistryEntry* ippc_registry_find_entry(const SIppcRegistry* const f_registry, const uint32_t f_id)
{
    uint32_t i;
    SIppcRegistryEntry* entry = NULL;

    for (i = 0U; i < f_registry->m_meta->m_count; ++i)
    {
        if (f_id == f_registry->m_entries[i].m_id)
        {
            entry = &f_registry->m_entries[i];
            break;
        }
    }

    return entry;
}

static EIppcStatus ippc_registry_check_duplicate_port(const SIppcRegistry* const f_registry, const IPPC_XARCH_PTR f_sender_meta_xarch)
{
    uint32_t i;
    EIppcStatus status = E_IPPC_OK;

    for (i = 0U; i < f_registry->m_meta->m_count; ++i)
    {
        if (f_sender_meta_xarch == f_registry->m_entries[i].m_sender)
        {
            status = E_IPPC_FAIL;
            break;
        }
    }

    return status;
}

// #if defined(__QNX__)
#include "ippc_shm/ippc_shm.h"
// #endif

static void* ippc_registry_translate_address(const SIppcRegistry* const f_registry,
                                                   const IPPC_XARCH_PTR f_ptr,
                                                           const size_t f_size,
                                                    const EIppcProtMode f_prot,
                                                const EIppcCachingState f_caching)
{
    void* result = NULL;
// #ifndef __QNX__
    (void)f_size;
    (void)f_prot;
    (void)f_caching;
// #endif

    if (E_IPPC_ADDRTR_NONE == f_registry->m_addrtr)
    {
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        result = CAST_XAPTR_TO_PTR(void*, f_ptr);
    }
// #ifdef __QNX__
    else if (E_IPPC_ADDRTR_PHYSICAL == f_registry->m_addrtr)
    {
        result = ippc_shm_map_physical(f_ptr, f_size, f_prot, f_caching);
    }
// #endif
    else if (E_IPPC_ADDRTR_SHMEM == f_registry->m_addrtr)
    {
        result = (void*)&f_registry->m_addrtr_ptr[f_ptr];
    }
    else
    {
        //error
    }

    if (NULL == result)
    {
        //address translation failed
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        ippc_error_handler(E_IPPC_REGISTRY_ADDRTRANS_FAILED, (const void*)f_registry, CAST_XAPTR_TO_PTR(const void*, f_ptr));
    }

    return result;
}

const void* ippc_registry_translate_address_readonly(const SIppcRegistry* const f_registry,
                                                           const IPPC_XARCH_PTR f_ptr,
                                                                   const size_t f_size)
{
    return ippc_registry_translate_address(f_registry,
                                           f_ptr,
                                           f_size,
                                           E_IPPC_RD,
                                           E_IPPC_NON_CACHED);
}

static EIppcStatus ippc_registry_buffer_attach(const SIppcRegistry* const f_registry,
                                                       SIppcBuffer* const f_buffer,
                                          const SIppcRegistryEntry* const f_entry,
                                                      const EIppcProtMode f_prot)
{
    EIppcStatus status = E_IPPC_FAIL;
    // PRQA S 0316 1 # Cast from void* to SIppcBufferMeta* is intentional and necessary
    f_buffer->m_meta = (SIppcBufferMeta*)ippc_registry_translate_address(f_registry,
                                                                         f_entry->m_buffer_meta,
                                                                         sizeof(SIppcBufferMeta),
                                                                         E_IPPC_RD,
                                                                         E_IPPC_NON_CACHED);

    if (NULL != f_buffer->m_meta)
    {
        f_buffer->m_ptr = ippc_registry_translate_address(f_registry,
                                                          f_buffer->m_meta->m_ptr,
                                                          f_buffer->m_meta->m_size,
                                                          f_prot,
                                                          f_buffer->m_meta->m_caching);
    }

    f_buffer->m_debug = NULL;

    if (NULL != f_buffer->m_meta && NULL != f_buffer->m_ptr)
    {

        status = E_IPPC_OK;
    }

    return status;
}

EIppcStatus ippc_registry_sender_attach(const SIppcRegistry* const f_registry,
                                                SIppcSender* const f_sender,
                                                    const uint32_t f_id,
                                                      const size_t f_chunk_size)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (E_IPPC_OK == ippc_registry_is_finalized(f_registry))
    {
        const SIppcRegistryEntry* entry = ippc_registry_find_entry(f_registry, f_id);

        if (NULL != entry)
        {
            // PRQA S 0316 1 # Cast from void* to SIppcSenderMeta* is intentional and necessary
            f_sender->m_meta = (SIppcSenderMeta*)ippc_registry_translate_address(f_registry,
                                                                                 entry->m_sender,
                                                                                 sizeof(SIppcSenderMeta),
                                                                                 E_IPPC_RW,
                                                                                 E_IPPC_NON_CACHED);

            if (NULL != f_sender->m_meta)
            {
                uint32_t i;
                status = E_IPPC_OK;

                if (0U != f_sender->m_meta->m_attach_count)
                {
                    //multiple sender ports try to attach to the same sender meta data
                    //this will still attach, because if an app crashed and wants to reattach that is a valid use case
                    //error is still reported however because we want to know about that
                    ippc_error_handler(E_IPPC_SENDER_MULTIPLE_ATTACH, (const void*)f_registry, (const void*)f_sender);
                }

                f_sender->m_meta->m_attach_count++;

                for (i = 0; i < IPPC_SENDER_MAX_RECEIVERS; ++i)
                {
                    f_sender->m_receivers[i] = NULL;
                }

                for (i = 0U; i < f_sender->m_meta->m_receiver_count; ++i)
                {
                    // PRQA S 0316 1 # Cast from void* to SIppcReceiverMeta* is intentional and necessary
                    f_sender->m_receivers[i] = (SIppcReceiverMeta*)ippc_registry_translate_address(f_registry,
                                                                                                   entry->m_receivers[i],
                                                                                                   sizeof(SIppcReceiverMeta),
                                                                                                   E_IPPC_RW,
                                                                                                   E_IPPC_NON_CACHED);

                    if (NULL == f_sender->m_receivers[i])
                    {
                        status = E_IPPC_FAIL;
                    }
                }

                if (E_IPPC_OK == status)
                {
                    status = ippc_registry_buffer_attach(f_registry,
                                                        &f_sender->m_buffer,
                                                         entry,
                                                         E_IPPC_RW);

                    if (E_IPPC_OK == status)
                    {
                        ippc_buffer_setup(&f_sender->m_buffer);

                        // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
                        if ((uint32_t)f_chunk_size != f_sender->m_buffer.m_meta->m_chunk_size)
                        {
                            //interface size mismatch detected
                            ippc_error_handler(E_IPPC_BUFFER_CHUNKSIZE_MISMATCH, (const void*)f_registry, (const void*)f_sender);
                            status = E_IPPC_FAIL;
                        }
                    }
                }
            }
        }
    }
    else
    {
        //registry invalid or not yet finalized
        ippc_error_handler(E_IPPC_REGISTRY_NOT_FINALIZED, (const void*)f_registry, (const void*)f_sender);
    }

    return status;
}

EIppcStatus ippc_registry_receiver_attach(const SIppcRegistry* const f_registry,
                                                SIppcReceiver* const f_receiver,
                                                      const uint32_t f_id,
                                                      const uint32_t f_receiver_index,
                                                        const size_t f_chunk_size,
                                                      const uint32_t f_keep_count)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (E_IPPC_OK == ippc_registry_is_finalized(f_registry))
    {
        const SIppcRegistryEntry* entry = ippc_registry_find_entry(f_registry, f_id);

        if (NULL != entry)
        {
            if (f_receiver_index < entry->m_receiver_count)
            {
                // PRQA S 0316 2 # Cast from void* to SIppcReceiverMeta* is intentional and necessary
                f_receiver->m_meta =
                 (SIppcReceiverMeta*)ippc_registry_translate_address(f_registry,
                                                                     entry->m_receivers[f_receiver_index],
                                                                     sizeof(SIppcReceiverMeta),
                                                                     E_IPPC_RW,
                                                                     E_IPPC_NON_CACHED);

                if (NULL != f_receiver->m_meta)
                {
                    uint32_t idx_diff;

                    if (0U != f_receiver->m_meta->m_attach_count)
                    {
                        ippc_error_handler(E_IPPC_RECEIVER_MULTIPLE_ATTACH, (const void*)f_registry, (const void*)f_receiver);
                    }


                    status = ippc_registry_buffer_attach(f_registry,
                                                        &f_receiver->m_buffer,
                                                         entry,
                                                         E_IPPC_RD);

                    if (E_IPPC_OK == status &&
                        // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
                       (uint32_t)f_chunk_size != f_receiver->m_buffer.m_meta->m_chunk_size)
                    {
                        //interface size mismatch detected
                        ippc_error_handler(E_IPPC_BUFFER_CHUNKSIZE_MISMATCH, (const void*)f_registry, (const void*)f_receiver);
                        status = E_IPPC_FAIL;
                    }

                    //update indexes
                    f_receiver->m_meta->m_keep_count = f_keep_count;
                    f_receiver->m_meta->m_update_idx = f_receiver->m_meta->m_write_idx;
                    idx_diff = ipcc_buffer_index_diff(f_receiver->m_buffer.m_meta,
                                                      f_receiver->m_meta->m_update_idx,
                                                      f_receiver->m_meta->m_read_idx);
                    //determine how many elements to keep from past
                    if (f_keep_count < idx_diff)
                    {
                        idx_diff = f_keep_count;
                    }
                    //keep maximum f_keep_count elements from past
                    f_receiver->m_meta->m_read_idx   =
                        ippc_buffer_index_wrap(f_receiver->m_buffer.m_meta,
                                               f_receiver->m_meta->m_update_idx - idx_diff);

                    f_receiver->m_meta->m_state      = E_IPPC_RECEIVER_STATE_INIT;
                    IPPC_MEMORY_BARRIER();
                    f_receiver->m_meta->m_attach_count++;
                }
            }
            else
            {
                //receiver index invalid
                ippc_error_handler(E_IPPC_REGISTRY_INVALID_RECEIVER, (const void*)f_registry, (const void*)f_receiver);
            }
        }
    }
    else
    {
        //registry invalid or not yet finalized
        ippc_error_handler(E_IPPC_REGISTRY_NOT_FINALIZED, (const void*)f_registry, (const void*)f_receiver);
    }
    printf("kyv5kor: status ippc_registry_receiver_attach :0x%x \n",status);
    return status;
}

EIppcStatus ippc_registry_observer_attach(const SIppcRegistry* const f_registry,
                                                SIppcObserver* const f_observer,
                                                      const uint32_t f_id)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (E_IPPC_OK == ippc_registry_is_finalized(f_registry))
    {
        const SIppcRegistryEntry* entry = ippc_registry_find_entry(f_registry, f_id);

        if (NULL != entry)
        {
            // PRQA S 0316 1 # Cast from void* to SIppcReceiverMeta* is intentional and necessary
            f_observer->m_sender_meta = (SIppcSenderMeta*)ippc_registry_translate_address(f_registry,
                                                                                          entry->m_sender,
                                                                                          sizeof(SIppcSenderMeta),
                                                                                          E_IPPC_RD,
                                                                                          E_IPPC_NON_CACHED);

            if (NULL != f_observer->m_sender_meta)
            {
                status = ippc_registry_buffer_attach(f_registry,
                                                    &f_observer->m_buffer,
                                                     entry,
                                                     E_IPPC_RD);
                f_observer->m_update_idx     = f_observer->m_sender_meta->m_write_idx;
                f_observer->m_read_idx       = f_observer->m_update_idx;
                f_observer->m_deliver_count  = f_observer->m_sender_meta->m_deliver_count;
                f_observer->m_cleanup_count  = 0U;
                f_observer->m_receive_count  = 0U;
                f_observer->m_maxchunk_count = 0U;
                f_observer->m_error_count    = 0U;
                f_observer->m_overflow_count = 0U;
                f_observer->m_interr_count   = 0U;
            }
        }
    }
    else
    {
        //registry invalid or not yet finalized
        ippc_error_handler(E_IPPC_REGISTRY_NOT_FINALIZED, (const void*)f_registry, (const void*)f_observer);
    }

    return status;
}

// #if defined(__QNX__) || defined(__linux__)
EIppcStatus ippc_registry_sync_attach(const SIppcRegistry* const f_registry,
                                               SIppcSync** const f_sync,
                                                  const uint32_t f_id)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (NULL != f_registry->m_syncs && f_id < f_registry->m_meta->m_sync_count)
    {
        *f_sync = &f_registry->m_syncs[f_id];
        status = E_IPPC_OK;
    }

    return status;
}
// #endif
