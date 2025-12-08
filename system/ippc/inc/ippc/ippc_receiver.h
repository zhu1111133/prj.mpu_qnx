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
/// @file  ippc_receiver.h
//=============================================================================

#ifndef IPPC_RECEIVER_H
#define IPPC_RECEIVER_H

#include <stdint.h>

#include "ippc/ippc_buffer.h"
#include "ippc/ippc_receiver_meta.h"

//! Define used to indicate it to a receiver attach function to not keep past items
#define E_IPPC_RECEIVER_DISCARD_PAST (0U)

//! IPPC receiver port struct. Contains pointer to receiver meta data and buffer info struct.
typedef struct
{
    //!Pointer to receiver meta data
    SIppcReceiverMeta* m_meta;
    //!Buffer struct storing local view on buffer
	SIppcBuffer m_buffer;
} SIppcReceiver;

//! Function used to attach a receiver port to a receiver meta data struct
//! @param f_receiver Pointer to the receiver struct.
//! @param f_receiver_meta Pointer to the receiver meta data struct.
//! @param f_chunk_size The size of the data chunk for this port. Used for automatic interface size checking.
//! If this parameter does not match what the receiver meta data expects an error is raised via ippc_error_handler().
//! @param f_keep_count Number of elements to keep between update / cleanup cycles
//! @return Returns E_IPPC_OK on success or E_IPPC_FAIL if the attach was unsuccessful.
EIppcStatus ippc_receiver_attach(SIppcReceiver* const f_receiver,
                             SIppcReceiverMeta* const f_receiver_meta,
                                         const size_t f_chunk_size,
                            const uint32_t f_keep_count);

//! Function used to detach a receiver port from a receiver meta data struct
//! @param f_receiver Pointer to the receiver struct.
void ippc_receiver_detach(SIppcReceiver* const f_receiver);

//! Function part of the zero copy API.
//! Used to check how many new chunks a receiver port has received.
//! Can only be used between an update() and cleanup() function call.
//! @param f_receiver Pointer to the receiver struct.
//! @return Returns the number of new chunks received via the port.
uint32_t ippc_receiver_has_data(const SIppcReceiver* const f_receiver);

//! Function part of the zero copy API.
//! Used to get data chunk pointers from the port.
//! Can only be called after ippc_receiver_has_data() has returned a non-zero value.
//! @param f_receiver Pointer to the receiver struct.
//! @param f_index Index of the data chunk to receive.
//! Valid values are [0 - N] where N is the result of ippc_receiver_has_data() - 1.
//! @return Returns a pointer to the data chunk corresponding to the index passed to the function.
//! If ippc_receiver_has_data() returned a value that is non-zero the pointer returned shall always be valid.
//! Otherwise a NULL pointer is returned.
const void* ippc_receiver_get(const SIppcReceiver* const f_receiver, const uint32_t f_index);

//! Function part of the zero copy API.
//! Used to get the latest data chunk pointer from the port.
//! Can only be called after ippc_receiver_has_data() has returned a non-zero value.
//! @param f_receiver Pointer to the receiver struct.
//! @return Returns a pointer to the latest data chunk.
//! If ippc_receiver_has_data() returned a value that is non-zero the pointer returned shall always be valid.
//! Otherwise a NULL pointer is returned.
const void* ippc_receiver_get_latest(const SIppcReceiver* const f_receiver);

//! Function part of the zero copy API.
//! Used to get data chunk meta data pointers from the port.
//! Can only be called after ippc_receiver_has_data() has returned a non-zero value.
//! @param f_receiver Pointer to the receiver struct.
//! @param f_index Index of the data chunk meta data to receive.
//! Valid values are [0 - N] where N is the result of ippc_receiver_has_data() - 1.
//! @return Returns a pointer to the data chunk meta data corresponding to the index passed to the function.
//! If ippc_receiver_has_data() returned a value that is non-zero the pointer returned shall always be valid.
//! Otherwise a NULL pointer is returned.
const SIppcBufferElemMeta* ippc_receiver_get_meta(const SIppcReceiver* const f_receiver, const uint32_t f_index);

//! Function part of the zero copy API.
//! Used to get the latest data chunk meta data pointer from the port.
//! Can only be called after ippc_receiver_has_data() has returned a non-zero value.
//! @param f_receiver Pointer to the receiver struct.
//! @return Returns a pointer to the latest data chunk meta data.
//! If ippc_receiver_has_data() returned a value that is non-zero the pointer returned shall always be valid.
//! Otherwise a NULL pointer is returned.
const SIppcBufferElemMeta* ippc_receiver_get_latest_meta(const SIppcReceiver* const f_receiver);

//! Function part of the zero copy API.
//! Used to release data chunks that have been processed by an ippc_receiver_update() function call.
//! Must be called after ippc_receiver_update() has been called.
//! @param f_receiver Pointer to the receiver struct.
void ippc_receiver_cleanup(const SIppcReceiver* const f_receiver);

//! Function part of the zero copy API.
//! Used to process newly received data chunks.
//! Must be called before any other zero copy based APIs are called.
//! Zero copy functions like ippc_receiver_has_data() will only return a valid value
//! after a call to this function first.
//! @param f_receiver Pointer to the receiver struct.
void ippc_receiver_update(const SIppcReceiver* const f_receiver);

//! Function used check if between an update and cleanup cycle the sender overwrote
//! any of the data chunks that were processed. This is generally to be avoided by properly
//! designing th dynamic architecture in a way that this condition can never occur, but if
//! for some reason this is not possible, this can check the validity of the data received.
//! Can only be called after a call to ippc_receiver_cleanup() (zero copy API) or ippc_receiver_read() (copy API)
//! @param f_receiver Pointer to the receiver struct.
//! @return Returns E_IPPC_OK of no overflow occurred between last update and cleanup cycle, E_IPPC_FAIL otherwise.
EIppcStatus ippc_receiver_check_overflow(const SIppcReceiver* const f_receiver);

//! Function part of the copy API.
//! Copies the latest received data chunk and does a cleanup of the port afterwards,
//! provided that the number of data chunks received is not zero.
//! The function can be used as is, no need to call any other function such as ippc_receiver_update() or
//! ippc_receiver_cleanup(). If access to multiple data chunks or meta data is required, the zero copy API
//! shall be used instead.
//! @param f_receiver Pointer to the receiver struct.
//! @param f_dest Pointer to the destination buffer.
//! @param f_size Size of the destination buffer.
//! Shall be of equal size of the data type that is transmitted by the port.
//! @return Returns E_IPPC_OK on successful copy, or E_IPPC_FAIL in case of a failure, for example when no new data is available.
EIppcStatus ippc_receiver_read(const SIppcReceiver* const f_receiver, void* const f_dest, const size_t f_size);

#endif //IPPC_RECEIVER_H
