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
/// @file  ippc_sender.c
//=============================================================================

#include <stddef.h>
#include <string.h>

#include "ippc/ippc_sender.h"

EIppcStatus ippc_sender_attach(SIppcSender* const f_sender,
                           SIppcSenderMeta* const f_sender_meta,
                                     const size_t f_chunk_size)
{
    EIppcStatus status = E_IPPC_FAIL;
    uint32_t i;

    if (0UL == f_sender_meta->m_buffer_meta || E_IPPC_SENDER_STATE_UNINITED == f_sender_meta->m_state)
    {
        //sender meta not in correct state
        ippc_error_handler(E_IPPC_SENDER_NOT_INITED, (void*)f_sender_meta, (void*)f_sender);
    }
    else
    {
        if (0U != f_sender_meta->m_attach_count)
        {
            //multiple attach to sender meta data
            ippc_error_handler(E_IPPC_SENDER_MULTIPLE_ATTACH, (void*)f_sender_meta, (void*)f_sender);
        }

        f_sender_meta->m_attach_count++;
        f_sender->m_meta = f_sender_meta;
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        f_sender->m_buffer.m_meta = CAST_XAPTR_TO_PTR(SIppcBufferMeta*, f_sender_meta->m_buffer_meta);
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        f_sender->m_buffer.m_ptr = CAST_XAPTR_TO_PTR(void*, f_sender->m_buffer.m_meta->m_ptr);
        //initialize buffer magic values for overflow / overwrite detection
        ippc_buffer_setup(&f_sender->m_buffer);

        for (i = 0; i < IPPC_SENDER_MAX_RECEIVERS; ++i)
        {
            //map receiver port meta data to receiver port array
            // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
            f_sender->m_receivers[i] = CAST_XAPTR_TO_PTR(SIppcReceiverMeta*, f_sender->m_meta->m_receivers[i]);
        }

        // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
        if ((uint32_t)f_chunk_size != f_sender->m_buffer.m_meta->m_chunk_size)
        {
            //interface size mismatch detected
            ippc_error_handler(E_IPPC_BUFFER_CHUNKSIZE_MISMATCH, (const void*)f_sender_meta, (const void*)f_sender);
        }
        else
        {
            status = E_IPPC_OK;
        }
    }

    return status;
}

void* ippc_sender_reserve(const SIppcSender* const f_sender)
{
    uint32_t i;
    uint32_t deliver_index;
    //get new chunk from ring buffer
    void* data_ptr = ippc_get_elem_data(&f_sender->m_buffer, f_sender->m_meta->m_write_idx);

    if (NULL == data_ptr)
    {
        //this should never happen unless the meta data is corrupted externally, increment error counter and report error
        f_sender->m_meta->m_error_count++;
        ippc_error_handler(E_IPPC_SENDER_RESERVE_FAILED, (const void*)f_sender, NULL);
        return NULL;
    }

    f_sender->m_meta->m_reserve_count++;
    f_sender->m_meta->m_state = E_IPPC_SENDER_STATE_RESERVED;
    deliver_index = ippc_buffer_index_wrap(f_sender->m_buffer.m_meta, f_sender->m_meta->m_write_idx + 1U);

    //detect sample in use by receiverports
    for (i = 0U; i < f_sender->m_meta->m_receiver_count && i < IPPC_SENDER_MAX_RECEIVERS; ++i)
    {
        if (NULL != f_sender->m_receivers[i])
        {
            if (0U != f_sender->m_receivers[i]->m_attach_count)
            {
                uint32_t minfree;
                SIppcReceiverMeta* receiver_meta = f_sender->m_receivers[i];

                //overflow occurred
                if (deliver_index == receiver_meta->m_read_idx)
                {
                    uint32_t receiver_overflow_count;
                    uint32_t receiver_overflow_ack;

                    //store receiver metadata before reporting error
                    receiver_overflow_count = receiver_meta->m_overflow_count;
                    receiver_overflow_ack = receiver_meta->m_overflow_ack;
                    //set minfree to 0 since overflow occurred
                    minfree = 0U;
                    //increment overflow counter on both sender and receiver side
                    receiver_meta->m_overflow_count++;
                    f_sender->m_meta->m_overflow_count++;
                    //store which receiver triggered the overflow
                    f_sender->m_meta->m_overflow_receiver_idx = i;
                    //increment error counter
                    f_sender->m_meta->m_error_count++;

                    //only report error if it is new, no need to report an already reported misbehavior
                    //this will make sure that the error is only reported once per acknowledge and won't flood the error buffers
                    if (receiver_overflow_ack == receiver_overflow_count)
                    {
                        //report overflow error
                        ippc_error_handler(E_IPPC_SENDER_RESERVE_OVERFLOW, (const void*)f_sender, (const void*)receiver_meta);
                    }
                }
                else
                {
                    //calculated chunks in use by receiver i
                    minfree = ipcc_buffer_index_diff(f_sender->m_buffer.m_meta, deliver_index, receiver_meta->m_read_idx);
                    minfree = f_sender->m_buffer.m_meta->m_chunk_count - minfree;
                }

                if (minfree < f_sender->m_meta->m_minfree)
                {
                    //store minfree value
                    f_sender->m_meta->m_minfree              = minfree;
                    //store which receiver caused the lowest minfree
                    f_sender->m_meta->m_minfree_receiver_idx = i;
                }
            }
        }
        else
        {
            //invalid receiver
            ippc_error_handler(E_IPPC_SENDER_RECEIVER_INVALID, (const void*)f_sender, NULL);
        }
    }

    return data_ptr;
}

void ippc_sender_deliver(const SIppcSender* const f_sender)
{
    if (E_IPPC_SENDER_STATE_RESERVED == f_sender->m_meta->m_state)
    {
        uint32_t i;
        uint32_t write_idx = f_sender->m_meta->m_write_idx;
        uint32_t deliver_count = f_sender->m_meta->m_deliver_count;
        //get meta data for newest chunk
        SIppcBufferElemMeta* elem_metadata = ippc_get_elem_meta(&f_sender->m_buffer,
                                                                 write_idx);
        //update sequence counter
        elem_metadata->m_seq_cntr = deliver_count;

        if (E_IPPC_NON_CACHED == f_sender->m_buffer.m_meta->m_caching)
        {
            //perform memory barrier to guarantee data makes it to memory before the index update
            //this is not needed when a cache operation is performed, since those already have memory barriers at the end
            IPPC_MEMORY_BARRIER();
        }
        else
        {
            //perform cache clean operation on payload and meta data
            // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
            size_t size = sizeof(SIppcBufferElemMeta) + (size_t)f_sender->m_buffer.m_meta->m_chunk_size_padded;
            IPPC_CACHE_CLEAN(elem_metadata, size);
        }

        //update local metadata and indexes
        deliver_count++;
        write_idx++;
        write_idx = ippc_buffer_index_wrap(f_sender->m_buffer.m_meta,
                                           write_idx);
        f_sender->m_meta->m_deliver_count = deliver_count;
        f_sender->m_meta->m_write_idx = write_idx;

        //update receiver port indexes
        for (i = 0U; i < f_sender->m_meta->m_receiver_count && i < IPPC_SENDER_MAX_RECEIVERS; ++i)
        {
            if (NULL != f_sender->m_receivers[i])
            {
                f_sender->m_receivers[i]->m_write_idx = write_idx;
            }
            else
            {
                //invalid receiver port detected
                ippc_error_handler(E_IPPC_SENDER_RECEIVER_INVALID, (const void*)f_sender, NULL);
            }
        }

        //update port internal state
        f_sender->m_meta->m_state = E_IPPC_SENDER_STATE_DELIVERED;

        //perform sync barrier to guarantee data is consistent when the deliver function exits
        //this allows event based triggers to work reliably right after the deliver
        IPPC_SYNC_BARRIER();

        //detect buffer overflow mistakes
        if (E_IPPC_OK != ipcc_buffer_consistency_check_boundary(&f_sender->m_buffer) ||
            E_IPPC_OK != ipcc_buffer_consistency_check_elem(&f_sender->m_buffer, write_idx))
        {
            //buffer overflow or external overwrite detected, report error
            ippc_error_handler(E_IPPC_SENDER_DELIVER_CONSISTANCY_FAILED, (const void*)f_sender, NULL);
        }
    }
    else
    {
        //interface API misuse detected
        ippc_error_handler(E_IPPC_SENDER_INCORRECT_API_USAGE, (const void*)f_sender, NULL);
    }
}

EIppcStatus ippc_sender_receiver_ready(const SIppcSender* const f_sender, const uint32_t f_receiver_idx)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (f_receiver_idx < f_sender->m_meta->m_receiver_count)
    {
        //check if receiver was attached
        if (0U != f_sender->m_receivers[f_receiver_idx]->m_attach_count)
        {
            status = E_IPPC_OK;
        }
    }

    return status;
}

EIppcStatus ippc_sender_receivers_ready(const SIppcSender* const f_sender)
{
    uint32_t i;
    EIppcStatus status = E_IPPC_OK;

    for (i = 0; i < f_sender->m_meta->m_receiver_count; ++i)
    {
        //check if all receivers have been attached
        if (E_IPPC_OK != ippc_sender_receiver_ready(f_sender, i))
        {
            status = E_IPPC_FAIL;
        }
    }

    return status;
}

EIppcStatus ippc_sender_write(const SIppcSender* const f_sender, const void* const f_src, const size_t f_size)
{
    EIppcStatus status = E_IPPC_FAIL;
    size_t size = f_size;
    void* chunk = ippc_sender_reserve(f_sender);

    //make sure f_size is smaller or equal than the chunk size
    // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
    if (f_size > (size_t)f_sender->m_buffer.m_meta->m_chunk_size)
    {
        //if f_size is larger than the chunk size only write chunk size data and return back with E_IPPC_FAIL
        // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
        size = (size_t)f_sender->m_buffer.m_meta->m_chunk_size;
    }
    else
    {
        status = E_IPPC_OK;
    }

    // PRQA S 1496 1 # Boundary check is performed both on the source and the destination before the memcpy
    memcpy(chunk, f_src, size);
    ippc_sender_deliver(f_sender);
    return status;
}
