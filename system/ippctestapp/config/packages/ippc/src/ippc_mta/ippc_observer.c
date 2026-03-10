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
/// @file  ippc_observer.c
//=============================================================================

#include "ippc_mta/ippc_observer.h"

EIppcStatus ippc_observer_attach(SIppcObserver* const f_observer,
                         const SIppcSenderMeta* const f_sender_meta)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (NULL != f_observer && NULL != f_sender_meta)
    {
        f_observer->m_sender_meta    = f_sender_meta;
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        f_observer->m_buffer.m_meta  = CAST_XAPTR_TO_PTR(SIppcBufferMeta*, f_sender_meta->m_buffer_meta);
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        f_observer->m_buffer.m_ptr   = CAST_XAPTR_TO_PTR(void*, f_observer->m_buffer.m_meta->m_ptr);
        f_observer->m_update_idx     = f_observer->m_sender_meta->m_write_idx;
        f_observer->m_read_idx       = f_observer->m_update_idx;
        f_observer->m_deliver_count  = f_observer->m_sender_meta->m_deliver_count;
        f_observer->m_cleanup_count  = 0U;
        f_observer->m_receive_count  = 0U;
        f_observer->m_maxchunk_count = 0U;
        f_observer->m_error_count    = 0U;
        f_observer->m_overflow_count = 0U;
        f_observer->m_interr_count   = 0U;
        status = E_IPPC_OK;
    }

    return status;
}

uint32_t ippc_observer_has_data(const SIppcObserver* const f_observer)
{
    return ipcc_buffer_index_diff(  f_observer->m_buffer.m_meta,
                                    f_observer->m_update_idx,
                                    f_observer->m_read_idx);
}

const void* ippc_observer_get(const SIppcObserver* const f_observer, const uint32_t f_index)
{
    const void* result;

    if (f_index < ippc_observer_has_data(f_observer))
    {
        //wrap index around circular buffer
        uint32_t index = ippc_buffer_index_wrap(f_observer->m_buffer.m_meta,
                                                f_index + f_observer->m_read_idx);
        result = ippc_get_elem_data(&f_observer->m_buffer, index);
    }
    else
    {
        result = NULL;
        //invalid index passed to function
        ippc_error_handler(E_IPPC_OBSERVER_INVALID_INDEX, (const void*)f_observer, NULL);
    }

    return result;
}

const SIppcBufferElemMeta* ippc_observer_get_meta(const SIppcObserver* const f_observer, const uint32_t f_index)
{
    const SIppcBufferElemMeta* result;

    if (f_index < ippc_observer_has_data(f_observer))
    {
        //wrap index around circular buffer
        uint32_t index = ippc_buffer_index_wrap(f_observer->m_buffer.m_meta,
                                                f_index + f_observer->m_read_idx);
        result = ippc_get_elem_meta(&f_observer->m_buffer, index);
    }
    else
    {
        //invalid index passed to function
        result = NULL;
        ippc_error_handler(E_IPPC_OBSERVER_INVALID_INDEX, (const void*)f_observer, NULL);
    }

    return result;
}

void ippc_observer_cleanup(SIppcObserver* const f_observer)
{
    uint32_t update_read_diff;
    uint32_t write_read_diff;
    uint32_t deliver_count_diff;

    update_read_diff = ipcc_buffer_index_diff(f_observer->m_buffer.m_meta, f_observer->m_update_idx, f_observer->m_read_idx);
    write_read_diff = ipcc_buffer_index_diff(f_observer->m_buffer.m_meta, f_observer->m_sender_meta->m_write_idx, f_observer->m_read_idx);
    deliver_count_diff = ipcc_buffer_index_diff(f_observer->m_buffer.m_meta, f_observer->m_sender_meta->m_deliver_count, f_observer->m_deliver_count);

    if (write_read_diff < update_read_diff ||
        f_observer->m_buffer.m_meta->m_chunk_count <= deliver_count_diff)
    {
        //observer was not fast enough and sender has caught up with observer
        f_observer->m_interr_count++;
        ippc_error_handler(E_IPPC_OBSERVER_DATA_INTEGRITY, (const void*)f_observer, NULL);
    }

    f_observer->m_cleanup_count++;
    f_observer->m_receive_count += ippc_observer_has_data(f_observer);
    f_observer->m_read_idx = f_observer->m_update_idx;
}

void ippc_observer_update(SIppcObserver* const f_observer)
{
    uint32_t deliver_count_diff;
    uint32_t chunk_count;

    deliver_count_diff = ipcc_buffer_index_diff(f_observer->m_buffer.m_meta, f_observer->m_sender_meta->m_deliver_count, f_observer->m_deliver_count);

    if (f_observer->m_buffer.m_meta->m_chunk_count <= deliver_count_diff)
    {
        //observer was not update frequently enough, missed data
        ippc_error_handler(E_IPPC_OBSERVER_OVERFLOW, (const void*)f_observer, NULL);
    }

    //update metadata
    f_observer->m_deliver_count = f_observer->m_sender_meta->m_deliver_count;
    f_observer->m_update_idx = f_observer->m_sender_meta->m_write_idx;
    //determine received indexes
    chunk_count = ipcc_buffer_index_diff(f_observer->m_buffer.m_meta, f_observer->m_update_idx, f_observer->m_read_idx);

    if (chunk_count > f_observer->m_maxchunk_count)
    {
        f_observer->m_maxchunk_count = chunk_count;
    }

    //perform caching operations when necessary
    if (E_IPPC_CACHED == f_observer->m_buffer.m_meta->m_caching)
    {
        uint32_t i;

        for (i = 0; i < ippc_observer_has_data(f_observer); ++i)
        {
            //cache cleaninv both payload and meta data
            const SIppcBufferElemMeta* elem_meta = ippc_observer_get_meta(f_observer, i);
            // PRQA S 3212 1 # The cast is not redundant in case the code is used on both 32 and 64 bit targets
            const size_t size = sizeof(SIppcBufferElemMeta) + (size_t)f_observer->m_buffer.m_meta->m_chunk_size_padded;
            IPPC_CACHE_CLEANINV(elem_meta, size);
        }
    }
}
