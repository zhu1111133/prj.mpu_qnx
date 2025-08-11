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
/// @file  ippc_alloc.c
//=============================================================================

#include "ippc_shm/ippc_alloc.h"
#include "ippc/ippc_status.h"

void ippc_alloc_init(SIppcAlloc* const f_alloc,
                           void* const f_ptr,
                          const size_t f_size,
                          const size_t f_alignment)
{
    // PRQA S 0316 1 # Cast from void* to uint8_t* is intentional and necessary
    f_alloc->m_ptr = (uint8_t*)f_ptr;
    f_alloc->m_offset = (size_t)0U;
    f_alloc->m_size = f_size;
    f_alloc->m_alignment = f_alignment;
    f_alloc->m_write_idx = (size_t)0U;
    f_alloc->m_error = 0U;
}

void ippc_alloc_init_offset(SIppcAlloc* const f_alloc,
                                  void* const f_ptr,
                                 const size_t f_size,
                                 const size_t f_alignment,
                                 const size_t f_offset)
{
    ippc_alloc_init(f_alloc, f_ptr, f_size, f_alignment);
    f_alloc->m_offset = f_offset;
}

SIppcAllocResult ippc_alloc_reserve(SIppcAlloc* const f_alloc, const size_t f_size)
{
    SIppcAllocResult result;

    //perform alignment if needed
    if ((size_t)1U < f_alloc->m_alignment)
    {
        //calculate byte difference between current write index and alignment
        size_t alignment = f_alloc->m_write_idx % f_alloc->m_alignment;

        //apply alignment to write index
        if ((size_t)0U != alignment)
        {
            f_alloc->m_write_idx += f_alloc->m_alignment - alignment;
        }

        //check if aligned write index is within buffer boundaries
        if (f_alloc->m_size < f_alloc->m_write_idx)
        {
            //aligned write index not within buffer boundaries, set write index to buffer size (buffer full)
            f_alloc->m_write_idx = f_alloc->m_size;
        }
    }

    //verify if buffer has enough free space for request
    if (f_size + f_alloc->m_write_idx <= f_alloc->m_size)
    {
        result.m_offset = f_alloc->m_write_idx;
        result.m_ptr    = (void*)&f_alloc->m_ptr[f_alloc->m_write_idx];
        result.m_size   = f_size;
        result.m_offset += f_alloc->m_offset;
        f_alloc->m_write_idx += f_size;
    }
    else
    {
        //not enough free space in buffer
        result.m_offset = (size_t)0U;
        result.m_ptr    = NULL;
        result.m_size   = (size_t)0U;
        f_alloc->m_error++;
        ippc_error_handler(E_IPPC_ALLOC_OUT_OF_MEMORY, (void*)f_alloc, NULL);
    }

    return result;
}

size_t ippc_alloc_get_write_idx(const SIppcAlloc* const f_alloc)
{
    return f_alloc->m_write_idx;
}

size_t ippc_alloc_get_size(const SIppcAlloc* const f_alloc)
{
    return f_alloc->m_size;
}
