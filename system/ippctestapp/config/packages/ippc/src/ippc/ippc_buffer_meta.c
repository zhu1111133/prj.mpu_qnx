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
/// @file  ippc_buffer_meta.c
//=============================================================================

#include "ippc/ippc_buffer_meta.h"

EIppcStatus ippc_buffer_meta_init_xarch(SIppcBufferMeta* const f_meta,
                                          const IPPC_XARCH_PTR f_addr,
                                                const uint32_t f_size,
                                                const uint32_t f_chunk_size,
                                                const uint32_t f_chunk_count,
                                       const EIppcCachingState f_caching)
{
	EIppcStatus status = E_IPPC_FAIL;

    //validate buffer parameters
	if (0UL != f_addr        &&
        0U  != f_size        &&
        0U  != f_chunk_size  &&
        0U  != f_chunk_count &&
     // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
     f_size == (uint32_t)IPPC_CALC_BUFFER_SIZE(f_chunk_size, f_chunk_count))
	{
        f_meta->m_ptr = f_addr;
        f_meta->m_size = f_size;
        f_meta->m_chunk_size = f_chunk_size;
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        f_meta->m_chunk_size_padded = (uint32_t)IPPC_ALIGN_CHUNK_SIZE(f_chunk_size);
        f_meta->m_chunk_meta_size = sizeof(SIppcBufferElemMeta);
        f_meta->m_chunk_count = f_chunk_count;
        f_meta->m_total_meta_size = sizeof(SIppcBufferStartMeta) + sizeof(SIppcBufferEndMeta);
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        f_meta->m_total_meta_size = f_meta->m_total_meta_size + (uint32_t)(sizeof(SIppcBufferElemMeta) * (size_t)f_chunk_count);
        f_meta->m_caching = f_caching;
        status = E_IPPC_OK;
	}
    else
    {
        //invalid buffer parameters
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        ippc_error_handler(E_IPPC_BUFFER_MISMATCH, f_meta, CAST_XAPTR_TO_PTR(void*, f_addr));
    }

	return status;
}

EIppcStatus ippc_buffer_meta_init(SIppcBufferMeta* const f_meta,
                                       const void* const f_addr,
                                          const uint32_t f_size,
                                          const uint32_t f_chunk_size,
                                          const uint32_t f_chunk_count,
                                 const EIppcCachingState f_caching)
{
    // PRQA S 3212 2 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
    return ippc_buffer_meta_init_xarch(f_meta,
                     CAST_PTR_TO_XAPTR(f_addr),
                                       f_size,
                                       f_chunk_size,
                                       f_chunk_count,
                                       f_caching);
}

EIppcStatus ippc_buffer_is_inited(const SIppcBufferMeta* const f_meta)
{
    EIppcStatus status = E_IPPC_FAIL;

    //check if buffer metadata is valid
    if (NULL != f_meta &&
         0UL != f_meta->m_ptr &&
          0U != f_meta->m_size &&
          0U != f_meta->m_chunk_count &&
          0U != f_meta->m_chunk_size &&
          0U != f_meta->m_chunk_size_padded)
    {
        status = E_IPPC_OK;
    }

    return status;
}

uint32_t ippc_buffer_index_wrap(const SIppcBufferMeta* const f_meta, const uint32_t f_idx)
{
    uint32_t result;

    //wrap index around circular buffers size
    if (f_meta->m_chunk_count <= f_idx)
    {
        result = f_idx % f_meta->m_chunk_count;
    }
    else
    {
        result = f_idx;
    }

    return result;
}

uint32_t ipcc_buffer_index_diff(const SIppcBufferMeta* const f_meta, const uint32_t f_idx0, const uint32_t f_idx1)
{
    uint32_t result;

    //calculute difference between 2 indexes wrapped around the limits of the circular buffer
    if (f_idx0 >= f_idx1)
    {
        result = f_idx0 - f_idx1;
    }
    else
    {
        result = f_idx0 + f_meta->m_chunk_count - f_idx1;
    }

    if (f_meta->m_chunk_count <= result)
    {
        //calculated index outside of valid boundaries, should not be possible unless meta data was corrupted externally
        ippc_error_handler(E_IPPC_BUFFER_INDEX_CORRUPT ,(const void*)f_meta, (const void*)NULL);
    }

    return result;
}
