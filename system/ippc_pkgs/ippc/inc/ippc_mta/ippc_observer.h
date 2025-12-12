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
/// @file  ippc_observer.h
//=============================================================================

#ifndef IPPC_OBSERVER_H
#define IPPC_OBSERVER_H

#include <stdint.h>

#include "ippc/ippc_buffer.h"
#include "ippc/ippc_sender_meta.h"

//! IPPC observer port struct. Used for recording purposes.

//! Does not interfere with other ports in the system, it is merely a read only observer.
typedef struct
{
    //! Const pointer towards sender meta data, read only access.
    const SIppcSenderMeta* m_sender_meta;
    //! Buffer struct
    SIppcBuffer m_buffer;
    //! Read index, oldest element not yet processed.
    uint32_t m_read_idx;
    //! Update index, newest element processed in current update/cleanup cycle.
    uint32_t m_update_idx;
    //! Number of times data was delivered by the sender.
    uint32_t m_deliver_count;
    //! Maximum chunks used between an update and cleanup cycle.
    uint32_t m_maxchunk_count;
    //! Number of cleanup calls.
    uint32_t m_cleanup_count;
    //! Number of chunks received in total.
    uint32_t m_receive_count;
    //! Number of errors that occurred, this should never be anything other than zero.
    uint32_t m_error_count;
    //! Number of times update/cleanup cycle was not fast enough and a buffer overflow happened. Should remain zero.
    uint32_t m_overflow_count;
    //! Number of times data processing was not fast enough and corrupt data was processed. Should remain zero.
    uint32_t m_interr_count;
} SIppcObserver;

//! Function used to attach an observer port to a sender meta data struct
//! @param f_observer Pointer to the observer struct.
//! @param f_sender_meta Pointer to the sender meta data struct.
//! @return Returns E_IPPC_OK on success or E_IPPC_FAIL if the attach was unsuccessful.
EIppcStatus ippc_observer_attach(SIppcObserver* const f_observer,
                         const SIppcSenderMeta* const f_sender_meta);

//! Used to check how many new chunks an observer port has received.
//! Can only be used between an update() and cleanup() function call.
//! @param f_observer Pointer to the observer struct.
//! @return Returns the number of new chunks received via the port.
uint32_t ippc_observer_has_data(const SIppcObserver* const f_observer);

//! Used to get data chunk pointers from the port.
//! Can only be called after ippc_observer_has_data() has returned a non-zero value.
//! @param f_observer Pointer to the observer struct.
//! @param f_index Index of the data chunk to receive.
//! Valid values are [0 - N] where N is the result of ippc_observer_has_data() - 1.
//! @return Returns a pointer to the data chunk corresponding to the index passed to the function.
//! If ippc_observer_has_data() returned a value that is non-zero the pointer returned shall always be valid.
//! Otherwise a NULL pointer is returned.
const void* ippc_observer_get(const SIppcObserver* const f_observer, const uint32_t f_index);

//! Used to get data chunk meta data pointers from the port.
//! Can only be called after ippc_observer_has_data() has returned a non-zero value.
//! @param f_observer Pointer to the observer struct.
//! @param f_index Index of the data chunk meta data to receive.
//! Valid values are [0 - N] where N is the result of ippc_observer_has_data() - 1.
//! @return Returns a pointer to the data chunk meta data corresponding to the index passed to the function.
//! If ippc_observer_has_data() returned a value that is non-zero the pointer returned shall always be valid.
//! Otherwise a NULL pointer is returned.
const SIppcBufferElemMeta* ippc_observer_get_meta(const SIppcObserver* const f_observer, const uint32_t f_index);

//! Used to release data chunks that have been processed by an ippc_observer_update() function call.
//! Must be called after ippc_observer_update() has been called.
//! @param f_observer Pointer to the observer struct.
void ippc_observer_cleanup(SIppcObserver* const f_observer);

//! Used to process newly received data chunks.
//! Must be called before any other zero copy based APIs are called.
//! Zero copy functions like ippc_observer_has_data() will only return a valid value
//! after a call to this function first.
//! @param f_observer Pointer to the observer struct.
void ippc_observer_update(SIppcObserver* const f_observer);

#endif //IPPC_OBSERVER_H
