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
/// @file  ippc_error_buffer.h
//=============================================================================

#ifndef IPPC_ERROR_H
#define IPPC_ERROR_H

#include <stdint.h>

#include "ippc/ippc_status.h"

//! Struct to store a reported error in.
typedef struct
{
    //!Id of the error
    EIppcError  m_errorid;
    //! Pointer to the first reported struct.
    const void* m_error_ptr_00;
    //! Pointer to the second reported struct.
    const void* m_error_ptr_01;
} SIppcError;

//! Size of the circular buffer.
#define IPPC_ERROR_BUFFER_SIZE (64U)

//! Circular buffer to store reported errors in.
typedef struct
{
    //! Error array
    SIppcError m_errors[IPPC_ERROR_BUFFER_SIZE];
    //! Next element written here.
    uint32_t   m_write_idx;
    //! Next element read from here.
    uint32_t   m_read_idx;
    //! Number of times circular buffer has overflown.
    uint32_t   m_overflow;
    //! Total number of errors reported.
    uint32_t   m_count;
} SIppcErrorBuffer;

//! Function used to initialize an error buffer.
//! @param f_buffer Pointer to the error buffer.
void ippc_error_buffer_init(SIppcErrorBuffer* const f_buffer);

//! Function used to get the number of errors in a buffer.
//! @param f_buffer Pointer to the error buffer.
//! @return The number of errors in the buffer.
uint32_t ippc_error_buffer_count(const SIppcErrorBuffer* const f_buffer);

//! Function used to pop one error struct out of the error buffer.
//! @param f_buffer Pointer to the error buffer.
//! @param f_error Pointer to an error struct that shall be filled.
//! @return Returns E_IPPC_OK on success or E_IPPC_FAIL if the buffer was empty.
EIppcStatus ippc_error_buffer_pop(SIppcErrorBuffer* const f_buffer, SIppcError* const f_error);

//! Function used to push one error into the error buffer.
//! @param f_buffer Pointer to the error buffer.
//! @param f_errorid Error ID enum.
//! @param f_error_ptr_00 Pointer towards object that caused the error.
//! @param f_error_ptr_01 Secondary pointer towards object that caused the error.
void ippc_error_buffer_push(SIppcErrorBuffer* const f_buffer,
                                   const EIppcError f_errorid,
                                  const void* const f_error_ptr_00,
                                  const void* const f_error_ptr_01);

//! Function used to push one error struct into the error buffer.
//! @param f_buffer Pointer to the error buffer.
//! @param f_error Pointer to the error struct.
void ippc_error_buffer_push_st(SIppcErrorBuffer* const f_buffer,
                                     const SIppcError* const f_error);
#endif //IPPC_ERROR_H
