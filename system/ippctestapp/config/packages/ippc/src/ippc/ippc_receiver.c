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
/// @file  ippc_receiver.c
//=============================================================================

#include <stddef.h>
#include <string.h>

#include "ippc/ippc_receiver.h"

//! Internal helper function used to check how many new chunks a receiver port has received.
//! @param f_receiver Pointer to the receiver struct.
//! @return Returns the number of new chunks received via the port.
static uint32_t ippc_receiver_has_data_intern(const SIppcReceiver* const f_receiver);

EIppcStatus ippc_receiver_attach(SIppcReceiver* const f_receiver,
                             SIppcReceiverMeta* const f_receiver_meta,
                                         const size_t f_chunk_size,
                                       const uint32_t f_keep_count)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (0UL == f_receiver_meta->m_buffer_meta || E_IPPC_RECEIVER_STATE_UNINITED == f_receiver_meta->m_state)
    {
        ippc_error_handler(E_IPPC_RECEIVER_NOT_CONNECTED, (void*)f_receiver_meta, (void*)f_receiver);
    }
    else
    {
        uint32_t idx_diff;
        status = E_IPPC_OK;

        if (0U != f_receiver_meta->m_attach_count)
        {
            //multiple attach detected for receiver port
            ippc_error_handler(E_IPPC_RECEIVER_MULTIPLE_ATTACH, (void*)f_receiver_meta, (void*)f_receiver);
        }

        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        f_receiver->m_buffer.m_meta = CAST_XAPTR_TO_PTR(SIppcBufferMeta*, f_receiver_meta->m_buffer_meta);
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        f_receiver->m_buffer.m_ptr = CAST_XAPTR_TO_PTR(void*, f_receiver->m_buffer.m_meta->m_ptr);
        f_receiver->m_meta = f_receiver_meta;
        //update indexes
        f_receiver_meta->m_keep_count = f_keep_count;
        f_receiver_meta->m_update_idx = f_receiver_meta->m_write_idx;
        idx_diff = ipcc_buffer_index_diff(f_receiver->m_buffer.m_meta,
                                          f_receiver_meta->m_update_idx,
                                          f_receiver_meta->m_read_idx);
        //determine how many elements to keep from past
        if (f_keep_count < idx_diff)
        {
            idx_diff = f_keep_count;
        }
        //keep maximum f_keep_count elements from past
        f_receiver_meta->m_read_idx   =
            ippc_buffer_index_wrap(f_receiver->m_buffer.m_meta,
                                   f_receiver_meta->m_update_idx - idx_diff);

        f_receiver_meta->m_state      = E_IPPC_RECEIVER_STATE_INIT;
        //make sure index update reaches memory before attach count increment
        IPPC_MEMORY_BARRIER();
        f_receiver_meta->m_attach_count++;

        // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
        if ((uint32_t)f_chunk_size != f_receiver->m_buffer.m_meta->m_chunk_size)
        {
            //interface size mismatch detected
            ippc_error_handler(E_IPPC_BUFFER_CHUNKSIZE_MISMATCH, (void*)f_receiver_meta, (void*)f_receiver);
            status = E_IPPC_FAIL;
        }
    }

    return status;
}

void ippc_receiver_detach(SIppcReceiver* const f_receiver)
{
    f_receiver->m_meta->m_read_idx = f_receiver->m_meta->m_write_idx;
    f_receiver->m_meta->m_attach_count = 0U;
    f_receiver->m_meta->m_detach_count++;
    f_receiver->m_meta = NULL;
    f_receiver->m_buffer.m_meta = NULL;
    f_receiver->m_buffer.m_ptr = NULL;
    f_receiver->m_buffer.m_debug = NULL;
}

static uint32_t ippc_receiver_has_data_intern(const SIppcReceiver* const f_receiver)
{
    return ipcc_buffer_index_diff(  f_receiver->m_buffer.m_meta,
                                    f_receiver->m_meta->m_update_idx,
                                    f_receiver->m_meta->m_read_idx);
}

uint32_t ippc_receiver_has_data(const SIppcReceiver* const f_receiver)
{
    uint32_t result = 0U;
    printf("ippc_receiver_has_data f_receiver->m_meta->m_state :0x%x \n",f_receiver->m_meta->m_state);
    if (E_IPPC_RECEIVER_STATE_UPDATE  == f_receiver->m_meta->m_state ||
        E_IPPC_RECEIVER_STATE_HASDATA == f_receiver->m_meta->m_state)
    {
        f_receiver->m_meta->m_state = E_IPPC_RECEIVER_STATE_HASDATA;
        result = ippc_receiver_has_data_intern(f_receiver);
    }
    else
    {
        //interface API misuse detected
        ippc_error_handler(E_IPPC_RECEIVER_INCORRECT_API_USAGE, (const void*)f_receiver, NULL);
    }

    return result;
}

const void* ippc_receiver_get(const SIppcReceiver* const f_receiver, const uint32_t f_index)
{
    const void* result;

    if (E_IPPC_RECEIVER_STATE_HASDATA == f_receiver->m_meta->m_state)
    {
        if (f_index < ippc_receiver_has_data_intern(f_receiver))
        {
            //wrap index around circular buffer
            uint32_t index = ippc_buffer_index_wrap(f_receiver->m_buffer.m_meta,
                                                    f_index + f_receiver->m_meta->m_read_idx);
            result = ippc_get_elem_data(&f_receiver->m_buffer, index);
        }
        else
        {
            //invalid index passed to function
            result = NULL;
            ippc_error_handler(E_IPPC_RECEIVER_INVALID_INDEX, (const void*)f_receiver, NULL);
        }
    }
    else
    {
        //interface API misuse detected
        result = NULL;
        ippc_error_handler(E_IPPC_RECEIVER_INCORRECT_API_USAGE, (const void*)f_receiver, NULL);
    }

    return result;
}

const void* ippc_receiver_get_latest(const SIppcReceiver* const f_receiver)
{
    //get newest index
    uint32_t index = ippc_receiver_has_data_intern(f_receiver);
    index--;
    return ippc_receiver_get(f_receiver, index);
}

const SIppcBufferElemMeta* ippc_receiver_get_meta(const SIppcReceiver* const f_receiver, const uint32_t f_index)
{
    const SIppcBufferElemMeta* result;

    if (E_IPPC_RECEIVER_STATE_HASDATA == f_receiver->m_meta->m_state)
    {
        if (f_index < ippc_receiver_has_data_intern(f_receiver))
        {
            //wrap index around circular buffer
            uint32_t index = ippc_buffer_index_wrap(f_receiver->m_buffer.m_meta,
                                                    f_index + f_receiver->m_meta->m_read_idx);
            result = ippc_get_elem_meta(&f_receiver->m_buffer, index);
        }
        else
        {
            //invalid index passed to function
            result = NULL;
            ippc_error_handler(E_IPPC_RECEIVER_INVALID_INDEX, (const void*)f_receiver, NULL );
        }
    }
    else
    {
        //interface API misuse detected
        result = NULL;
        ippc_error_handler(E_IPPC_RECEIVER_INCORRECT_API_USAGE, (const void*)f_receiver, NULL);
    }

    return result;
}

const SIppcBufferElemMeta* ippc_receiver_get_latest_meta(const SIppcReceiver* const f_receiver)
{
    //get newest index
    uint32_t index = ippc_receiver_has_data_intern(f_receiver);
    index--;
    return ippc_receiver_get_meta(f_receiver, index);
}

void ippc_receiver_cleanup(const SIppcReceiver* const f_receiver)
{
    f_receiver->m_meta->m_cleanup_count++;
    f_receiver->m_meta->m_receive_count += ippc_receiver_has_data_intern(f_receiver);

    if (E_IPPC_RECEIVER_STATE_UPDATE  == f_receiver->m_meta->m_state ||
        E_IPPC_RECEIVER_STATE_HASDATA  == f_receiver->m_meta->m_state)
    {
        f_receiver->m_meta->m_state = E_IPPC_RECEIVER_STATE_CLEANUP;
    }
    else
    {
        //interface API misuse detected
        ippc_error_handler(E_IPPC_RECEIVER_INCORRECT_API_USAGE, (const void*)f_receiver, NULL);
    }

    if (E_IPPC_RECEIVER_DISCARD_PAST == f_receiver->m_meta->m_keep_count)
    {
        f_receiver->m_meta->m_read_idx = f_receiver->m_meta->m_update_idx;
    }
    else
    {
        uint32_t idx_diff;

        idx_diff = ipcc_buffer_index_diff(f_receiver->m_buffer.m_meta,
                                          f_receiver->m_meta->m_update_idx,
                                          f_receiver->m_meta->m_read_idx);
        //determine how many elements to keep from past
        if (f_receiver->m_meta->m_keep_count < idx_diff)
        {
            idx_diff = f_receiver->m_meta->m_keep_count;
        }
        //keep maximum m_keep_count elements from past
        f_receiver->m_meta->m_read_idx =
            ippc_buffer_index_wrap(f_receiver->m_buffer.m_meta,
                                   f_receiver->m_meta->m_update_idx - idx_diff);
    }
}

void ippc_receiver_update(const SIppcReceiver* const f_receiver)
{
    //number of total chunks to work with this cycle (current + previous cycle)
    uint32_t chunk_count;
    //number of chunks kept from previous update / cleanup cycle
    //PRQA S 2981 1 #This variable is inited and used in 2 different branches, cleaner to init it to zero
    uint32_t chunk_count_kept = 0U;

    printf("ippc_receiver_update f_receiver->m_meta->m_state:0x%x \n",f_receiver->m_meta->m_state);
    if (E_IPPC_RECEIVER_STATE_INIT    == f_receiver->m_meta->m_state ||
        E_IPPC_RECEIVER_STATE_CLEANUP == f_receiver->m_meta->m_state)
    {
        f_receiver->m_meta->m_state = E_IPPC_RECEIVER_STATE_UPDATE;
        printf("ippc_receiver_update1 f_receiver->m_meta->m_state:0x%x \n",f_receiver->m_meta->m_state);
    }
    else
    {
        //interface API misuse detected
        ippc_error_handler(E_IPPC_RECEIVER_INCORRECT_API_USAGE, (const void*)f_receiver, NULL);
    }

    //determine number of chunks kept from previous update / cleanup cycle
    if (E_IPPC_RECEIVER_DISCARD_PAST != f_receiver->m_meta->m_keep_count)
    {
        chunk_count_kept = ipcc_buffer_index_diff(f_receiver->m_buffer.m_meta,
                                                  f_receiver->m_meta->m_update_idx,
                                                  f_receiver->m_meta->m_read_idx);
    }

    //update index
    f_receiver->m_meta->m_update_idx = f_receiver->m_meta->m_write_idx;
    printf("ippc_receiver_update f_receiver->m_meta->m_update_idx:0x%x ,f_receiver->m_meta->m_write_idx:0x%x \n",f_receiver->m_meta->m_update_idx,f_receiver->m_meta->m_write_idx);
    //determine received indexes
    chunk_count = ipcc_buffer_index_diff(f_receiver->m_buffer.m_meta,
                                         f_receiver->m_meta->m_update_idx,
                                         f_receiver->m_meta->m_read_idx);

    printf("ippc_receiver_update chunk_count:0x%x \n",chunk_count);
    if (chunk_count > f_receiver->m_meta->m_maxchunk_count)
    {
        //update max chunk count
        f_receiver->m_meta->m_maxchunk_count = chunk_count;
    }

    //calculate how many chunks to discard from previous cycle
    if (E_IPPC_RECEIVER_DISCARD_PAST != f_receiver->m_meta->m_keep_count)
    {
        //number of new chunks received this update / cleanup cycle
        uint32_t chunk_count_new = chunk_count - chunk_count_kept;
        //number of chunks to discard from previous cycle
        uint32_t chunk_count_discard;

        if (chunk_count_new >= f_receiver->m_meta->m_keep_count)
        {
            //discard all previously kept chunks
            chunk_count_discard = chunk_count_kept;
        }
        else
        {
            //how many chunks need to be kept in order to have m_keep_count number of chunks available at least
            uint32_t chunk_count_keep = f_receiver->m_meta->m_keep_count - chunk_count_new;

            if (chunk_count_kept > chunk_count_keep)
            {
                //number of chunks to discard
                chunk_count_discard = chunk_count_kept - chunk_count_keep;
            }
            else
            {
                //chunks cannot be discarded because we have m_keep_count or less number of chunks available total
                chunk_count_discard = 0U;
            }
        }

        f_receiver->m_meta->m_read_idx =
            ippc_buffer_index_wrap(f_receiver->m_buffer.m_meta,
                                   f_receiver->m_meta->m_read_idx + chunk_count_discard);
    }

    //perform caching operations when necessary
    if (E_IPPC_CACHED == f_receiver->m_buffer.m_meta->m_caching)
    {
        printf("ippc_receiver_update\n");
        uint32_t i;

        for (i = 0; i < ippc_receiver_has_data(f_receiver); ++i)
        {
            //cache cleaninv both payload and meta data
            const SIppcBufferElemMeta* elem_meta = ippc_receiver_get_meta(f_receiver, i);
            // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
            size_t size = sizeof(SIppcBufferElemMeta) + (size_t)f_receiver->m_buffer.m_meta->m_chunk_size_padded;
            IPPC_CACHE_CLEANINV(elem_meta, size);
        }
    }
    // printf("ippc_receiver_update f_receiver->m_meta->m_state:0x%x \n",f_receiver->m_meta->m_state);
}

EIppcStatus ippc_receiver_check_overflow(const SIppcReceiver* const f_receiver)
{
    EIppcStatus status;

    if (E_IPPC_RECEIVER_STATE_CLEANUP == f_receiver->m_meta->m_state)
    {
        uint32_t overflow_count = f_receiver->m_meta->m_overflow_count;

        if (overflow_count == f_receiver->m_meta->m_overflow_ack)
        {
            //no overflow occurred between cleanup and update
            status = E_IPPC_OK;
        }
        else
        {
            //overflow occurred between clean and update
            status = E_IPPC_FAIL;
            //ACK overflow error on receiver side
            f_receiver->m_meta->m_overflow_ack = overflow_count;
        }
    }
    else
    {
        //interface API misuse detected
        status = E_IPPC_FAIL;
        ippc_error_handler(E_IPPC_RECEIVER_INCORRECT_API_USAGE, (const void*)f_receiver, NULL);
    }

    return status;
}

EIppcStatus ippc_receiver_read(const SIppcReceiver* const f_receiver, void* const f_dest, const size_t f_size)
{
    EIppcStatus status = E_IPPC_FAIL;
    size_t size = f_size;

    ippc_receiver_update(f_receiver);

    if (0U != ippc_receiver_has_data(f_receiver))
    {
        const void* chunk = ippc_receiver_get_latest(f_receiver);

        //make sure f_size is smaller or equal than the chunk size
        // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
        if (f_size > (size_t)f_receiver->m_buffer.m_meta->m_chunk_size)
        {
            //if f_size is larger than the chunk size only read chunk size data and return back with E_IPPC_FAIL
            // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
            size = (size_t)f_receiver->m_buffer.m_meta->m_chunk_size;
        }
        else
        {
            status = E_IPPC_OK;
        }

        // PRQA S 1496 1 # Boundary check is performed both on the source and the destination before the memcpy
        memcpy(f_dest, chunk, size);
    }

    ippc_receiver_cleanup(f_receiver);

    return status;
}
