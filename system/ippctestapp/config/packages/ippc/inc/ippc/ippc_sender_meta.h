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
/// @file  ippc_sender_meta.h
//=============================================================================

#ifndef IPPC_SENDER_META_H
#define IPPC_SENDER_META_H

#include <stdint.h>

#include "ippc_hw/ippc_hw.h"
#include "ippc/ippc_buffer_meta.h"
#include "ippc/ippc_receiver_meta.h"

//! maximum number of receivers that can be attached to a sender
#define IPPC_SENDER_MAX_RECEIVERS (8U)

//! Enum to track correct API usage of sender port
typedef enum
{
    //! Initial state, port uninitialized
    E_IPPC_SENDER_STATE_UNINITED,
    //! Init function has been called
    E_IPPC_SENDER_STATE_INIT,
    //! Chunk has been reserved via reserve() function call
    E_IPPC_SENDER_STATE_RESERVED,
    //! Chunk has been delivered via deliver() function call
    E_IPPC_SENDER_STATE_DELIVERED
} EIppcSenderState;  // PRQA S 4641 # EIppc is a unique identifier to IPPC

//! Struct containing meta data for a sender port

//! For communication between cache incoherent domains, each instance of
//! this data struct shall be placed in an uncached normal memory region.
typedef struct
{
    //! Cross architectural pointer towards buffer meta data
	IPPC_XARCH_PTR m_buffer_meta;
    //! Variable used to track correct API usage
    EIppcSenderState m_state;
    //! Write index, newest valid element in circular buffer
	uint32_t m_write_idx;
    //! Number of times the reserve function was called
    uint32_t m_reserve_count;
    //! Number of times data was delivered, used to generate the sequence counters in the buffer
    uint32_t m_deliver_count;
    //! Minimum free chunks in the ring buffer during runtime
    uint32_t m_minfree;
    //! The index of the receiver that caused the minimum free to reach it smallest value
    uint32_t m_minfree_receiver_idx;
    //! Number of errors that occurred, this should never be anything other than 0
    uint32_t m_error_count;
    //! The number of times a receiver could not keep up with the sender, buffer overflow
    uint32_t m_overflow_count;
    //! The index of the receiver which could not keep up
    uint32_t m_overflow_receiver_idx;
    //! The number of receivers attached to the sender (0 - IPPC_SENDER_MAX_RECEIVERS)
    uint32_t m_receiver_count;
    //! The number of times a sender was attached to the sender meta data, should be either 0 or 1
    uint32_t m_attach_count;
    //! Cross architectural pointer array to receiver port meta data
    IPPC_XARCH_PTR m_receivers[IPPC_SENDER_MAX_RECEIVERS];
} SIppcSenderMeta;

//! Function used to connect a sender and receiver port.
//! @param f_sender Pointer to the sender meta data struct.
//! @param f_receiver Pointer to the receiver meta data struct.
//! @return Returns E_IPPC_OK on success or E_IPPC_FAIL if the initialization was unsuccessful.
EIppcStatus ippc_sender_meta_connect(SIppcSenderMeta* const f_sender, SIppcReceiverMeta* const f_receiver);

//! Function used to connect a sender and receiver port in systems where the memory map is not flat.
//! Currently primarily used in POSIX systems where the virtual address of a receiver port meta data
//! might differ from the actual physical location or buffer offset. On baremetal systems this is not needed
//! due to f_receiver and f_receiver_xarch being equal.
//! @param f_sender Pointer to the sender meta data struct.
//! @param f_receiver Pointer to the receiver meta data struct.
//! @param f_receiver_xarch Cross architectural pointer to the receiver meta data.
//! @return Returns E_IPPC_OK on success or E_IPPC_FAIL if the initialization was unsuccessful.
EIppcStatus ippc_sender_meta_connect_xarch(SIppcSenderMeta* const f_sender,
                                         SIppcReceiverMeta* const f_receiver,
                                             const IPPC_XARCH_PTR f_receiver_xarch);

//! Function used to initialize a sender meta data struct.
//! @param f_sender Pointer to the sender meta data struct.
//! @param f_buffer_meta Pointer to the buffer meta data struct.
//! @return Returns E_IPPC_OK on success or E_IPPC_FAIL if the initialization was unsuccessful.
EIppcStatus ippc_sender_meta_init(SIppcSenderMeta* const f_sender, const SIppcBufferMeta* const f_buffer_meta);

//! Function used to initialize a sender meta data struct where the buffer
//! is defined by a cross architectural pointer.
//! @param f_sender Pointer to the sender meta data struct.
//! @param f_buffer_meta Cross architectural pointer to the buffer meta data struct.
//! @return Returns E_IPPC_OK on success or E_IPPC_FAIL if the initialization was unsuccessful.
EIppcStatus ippc_sender_meta_init_xarch(SIppcSenderMeta* const f_sender, const IPPC_XARCH_PTR f_buffer_meta);

#endif //IPPC_SENDER_META_H
