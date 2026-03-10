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
/// @file  ippc_buffer.h
//=============================================================================

#ifndef IPPC_BUFFER_H
#define IPPC_BUFFER_H

#include <stdint.h>

#include "ippc/ippc_buffer_meta.h"

//! Buffer struct, provides local view towards buffer and buffer meta data
typedef struct
{
    //! Pointer towards buffer meta data
    SIppcBufferMeta* m_meta;
    //! Pointer towards buffer
    void* m_ptr;
    //! Pointer towards debug variable
    void* m_debug;
} SIppcBuffer;

//! Function used to verify the magic pattern at the start and end of the buffer.
//! @param f_buffer Pointer to buffer struct.
//! @return Returns E_IPPC_OK if the magic pattern is verified successfully, E_IPPC_FAIL otherwise.
EIppcStatus ipcc_buffer_consistency_check_boundary(const SIppcBuffer* const f_buffer);

//! Function used to verify if the magic pattern before a chunk is valid.
//! @param f_buffer Pointer to buffer struct.
//! @param f_idx Index of the chunk.
//! @return Returns E_IPPC_OK if the magic pattern is verified successfully, E_IPPC_FAIL otherwise.
EIppcStatus ipcc_buffer_consistency_check_elem(const SIppcBuffer* const f_buffer, uint32_t f_idx);

//! Function used to get a pointer to a specific meta data belonging to a chunk out of the buffer.
//! @param f_buffer Pointer to buffer struct.
//! @param f_idx Index of the chunk.
//! @return Returns a pointer to the meta data if the index was valid, otherwise returns a NULL pointer.
SIppcBufferElemMeta* ippc_get_elem_meta(const SIppcBuffer* const f_buffer, uint32_t f_idx);

//! Function used to get a pointer to a specific data chunk out of the buffer.
//! @param f_buffer Pointer to buffer struct.
//! @param f_idx Index of the chunk.
//! @return Returns a pointer to the chunk if the index was valid, otherwise returns a NULL pointer.
void* ippc_get_elem_data(const SIppcBuffer* const f_buffer, uint32_t f_idx);

//! Function used to setup buffer start/end/chunk magic pattern.
//! @param f_buffer Pointer to buffer struct.
void ippc_buffer_setup(const SIppcBuffer* const f_buffer);

#endif //IPPC_BUFFER_H
