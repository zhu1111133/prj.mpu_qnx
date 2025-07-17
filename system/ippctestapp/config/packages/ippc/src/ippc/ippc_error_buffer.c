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
/// @file  ippc_error_buffer.c
//=============================================================================

#include <string.h>

#include "ippc/ippc_error_buffer.h"

//! Internal function used to update error buffer meta data when pushing a new element
//! @param f_buffer Pointer to the error buffer.
static void ippc_error_buffer_push_intern(SIppcErrorBuffer* const f_buffer);

void ippc_error_buffer_init(SIppcErrorBuffer* const f_buffer)
{
    memset(f_buffer, 0, sizeof(SIppcErrorBuffer));
}

uint32_t ippc_error_buffer_count(const SIppcErrorBuffer* const f_buffer)
{
    uint32_t count;

    if (f_buffer->m_write_idx >= f_buffer->m_read_idx)
    {
        count = f_buffer->m_write_idx - f_buffer->m_read_idx;
    }
    else
    {
        count = f_buffer->m_write_idx + IPPC_ERROR_BUFFER_SIZE - f_buffer->m_read_idx;
    }

    return count;
}

EIppcStatus ippc_error_buffer_pop(SIppcErrorBuffer* const f_buffer, SIppcError* const f_error)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (0U != ippc_error_buffer_count(f_buffer))
    {
        f_error->m_errorid = f_buffer->m_errors[f_buffer->m_read_idx].m_errorid;
        f_error->m_error_ptr_00 = f_buffer->m_errors[f_buffer->m_read_idx].m_error_ptr_00;
        f_error->m_error_ptr_01 = f_buffer->m_errors[f_buffer->m_read_idx].m_error_ptr_01;
        f_buffer->m_read_idx++;

        //end of circular buffer reached
        if (IPPC_ERROR_BUFFER_SIZE <= f_buffer->m_read_idx)
        {
            f_buffer->m_read_idx = 0U;
        }

        status = E_IPPC_OK;
    }

    return status;
}

static void ippc_error_buffer_push_intern(SIppcErrorBuffer* const f_buffer)
{
    f_buffer->m_count++;
    f_buffer->m_write_idx++;

    //end of circular buffer reached
    if (IPPC_ERROR_BUFFER_SIZE <= f_buffer->m_write_idx)
    {
        f_buffer->m_write_idx = 0U;
    }

    //write index reached read index -> circular buffer overflow
    if (f_buffer->m_read_idx == f_buffer->m_write_idx)
    {
        f_buffer->m_overflow++;
    }
}

void ippc_error_buffer_push(SIppcErrorBuffer* const f_buffer,
                                         const EIppcError f_errorid,
                                        const void* const f_error_ptr_00,
                                        const void* const f_error_ptr_01)
{
    f_buffer->m_errors[f_buffer->m_write_idx].m_errorid = f_errorid;
    f_buffer->m_errors[f_buffer->m_write_idx].m_error_ptr_00 = f_error_ptr_00;
    f_buffer->m_errors[f_buffer->m_write_idx].m_error_ptr_01 = f_error_ptr_01;
    ippc_error_buffer_push_intern(f_buffer);
}

void ippc_error_buffer_push_st(SIppcErrorBuffer* const f_buffer,
                                     const SIppcError* const f_error)
{
    f_buffer->m_errors[f_buffer->m_write_idx] = *f_error;
    ippc_error_buffer_push_intern(f_buffer);
}
