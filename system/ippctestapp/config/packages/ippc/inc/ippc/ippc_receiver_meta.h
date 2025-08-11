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
/// @file  ippc_receiver_meta.h
//=============================================================================

#ifndef IPPC_RECEIVER_META_H
#define IPPC_RECEIVER_META_H

#include <stdint.h>

#include "ippc_hw/ippc_hw.h"


typedef enum
{
    //! Initial state, port uninitialized
    E_IPPC_RECEIVER_STATE_UNINITED,
    //! Init function has been called
    E_IPPC_RECEIVER_STATE_INIT,
    //! Update function has been called, port is ready to provide data
    E_IPPC_RECEIVER_STATE_UPDATE,
    //! Has data check has happened, data is ready to be accessed
    E_IPPC_RECEIVER_STATE_HASDATA,
    //! Cleanup function has been called, all processed data chunks were released
    E_IPPC_RECEIVER_STATE_CLEANUP
} EIppcReceiverState; // PRQA S 4641 # EIppc is a unique identifier to IPPC

//! Struct containing meta data for a receiver port

//! For communication between cache incoherent domains, each instance of
//! this data struct shall be placed in an uncached normal memory region.
typedef struct
{
    //! Cross arch ptr towards buffer meta data
	IPPC_XARCH_PTR m_buffer_meta;
    //! Variable used to track correct API usage
    volatile EIppcReceiverState m_state;
    //! Read index, oldest element not yet processed
	uint32_t m_read_idx;
    //! Update index, newest element processed in current update/cleanup cycle
    uint32_t m_update_idx;
    //! Write index, updated by sender port, newest valid element in circular buffer
    volatile uint32_t m_write_idx;
    //! Maximum chunks used between an update and cleanup cycle
    uint32_t m_maxchunk_count;
    //! Number of times receiver was not fast enough and a buffer overflow happened -> should remain 0
    volatile uint32_t m_overflow_count;
    //! Number of overflows acknowledged by receiver side. Used to detect if an overflow occurred from the receiver side
    volatile uint32_t m_overflow_ack;
    //! Number of cleanup calls
    uint32_t m_cleanup_count;
    //! Number of chunks received in total
    uint32_t m_receive_count;
    //! Number of times a receiver port attached to the receiver meta data. Shall be either 0 or 1 in a normally running system.
    volatile uint32_t m_attach_count;
    //! Number of times a receiver port detached from the receiver meta data
    uint32_t m_detach_count;
    //! Number of elements to keep between update / cleanup cycles
    uint32_t m_keep_count;
} SIppcReceiverMeta;

//! Function used to initialize a receiver meta data struct.
//! @param f_receiver Pointer to the receiver meta data struct.
void ippc_receiver_meta_init(SIppcReceiverMeta* const f_receiver);

#endif //IPPC_RECEIVER_META_H
