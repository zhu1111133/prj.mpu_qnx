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
/// @file  ippc_sender.h
//=============================================================================

#ifndef IPPC_SENDER_H
#define IPPC_SENDER_H

#include <stdint.h>

#include "ippc/ippc_sender_meta.h"
#include "ippc/ippc_buffer.h"
#include "ippc/ippc_receiver.h"

//!Ippc sender port struct. Contains pointers to sender and receiver meta data as well as a buffer info struct.
typedef struct
{
    //! Pointer to sender meta data
    SIppcSenderMeta* m_meta;
    //! Buffer struct storing local view on buffer
	SIppcBuffer m_buffer;
    //! Array of receiver meta data pointers
    SIppcReceiverMeta* m_receivers[IPPC_SENDER_MAX_RECEIVERS];
} SIppcSender;

//! Function used to attach a sender port to a sender meta data struct
//! @param f_sender Pointer to the sender struct.
//! @param f_sender_meta Pointer to the sender meta data struct.
//! @param f_chunk_size The size of the data chunk for this port. Used for automatic interface size checking.
//! If this parameter does not match what the sender meta data expects an error is raised via ippc_error_handler().
//! @return Returns E_IPPC_OK on success or E_IPPC_FAIL if the attach was unsuccessful.
EIppcStatus ippc_sender_attach(SIppcSender* const f_sender,
                           SIppcSenderMeta* const f_sender_meta,
                                     const size_t f_chunk_size);

//! Function part of the zero copy API.
//! Used reserve a data chunk from the buffer.
//! On multiple consecutive calls without calling deliver()
//! this function will always return a pointer to the same chunk.
//! @param f_sender Pointer to the sender struct.
//! @return Returns a pointer towards the reserved data chunk.
void* ippc_sender_reserve(const SIppcSender* const f_sender);

//! Function part of the zero copy API.
//! Used to deliver a previously reserved data chunk.
//! @param f_sender Pointer to the sender struct.
void ippc_sender_deliver(const SIppcSender* const f_sender);

//! Function used to check if a receiver is ready to receive data
//! @param f_sender Pointer to the sender struct.
//! @param f_receiver_idx Index of the receiver to check
//! @return Returns E_IPPC_OK if the receiver is ready (0 != m_attach_count), E_IPPC_FAIL otherwise.
EIppcStatus ippc_sender_receiver_ready(const SIppcSender* const f_sender, const uint32_t f_receiver_idx);

//! Function used to check if all receivers are ready to receive data
//! @param f_sender Pointer to the sender struct.
//! @return Returns E_IPPC_OK if all receivers are ready (0 != m_attach_count), E_IPPC_FAIL otherwise.
EIppcStatus ippc_sender_receivers_ready(const SIppcSender* const f_sender);

//! Function part of the copy API.
//! Copies a local source buffer into a chunk and then delivers it.
//! This API can be used when zero copy is not needed.
//! @param f_sender Pointer to the sender struct.
//! @param f_src Pointer to the source buffer.
//! @param f_size Size of the source buffer.
//! Shall be of equal size of the data type that is transmitted by the port.
//! @return Returns E_IPPC_OK on successful copy, or E_IPPC_FAIL in case of a failure
//! for example when the size parameter exceed the internal chunk size.
EIppcStatus ippc_sender_write(const SIppcSender* const f_sender, const void* const f_src, const size_t f_size);

#endif //IPPC_SENDER_H
