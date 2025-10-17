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
/// @file  ippc_status.h
//=============================================================================

#ifndef IPPC_STATUS_H
#define IPPC_STATUS_H

//! Generic status enum
typedef enum
{
    //! OK result
	E_IPPC_OK = 0,
    //! Not OK result
	E_IPPC_FAIL
} EIppcStatus; // PRQA S 4641 # EIppc is a unique identifier to IPPC

//! Access permissions where applicable. Currently only used on POSIX systems
typedef enum
{
    //! Allow read only access
    E_IPPC_RD,
    //! Allow read/write access
    E_IPPC_RW
} EIppcProtMode; // PRQA S 4641 # EIppc is a unique identifier to IPPC

//! Caching for buffers
typedef enum
{
    //! Perform no caching operations. Used for uncached data or for cache coherent systems.
    E_IPPC_NON_CACHED,
    //! Perform explicit cache operations (sender.deliver -> clean; receiver.update -> clean invalidate)
    E_IPPC_CACHED
} EIppcCachingState; // PRQA S 4641 # EIppc is a unique identifier to IPPC

//! Error codes reported by the ippc API via ippc_error_handler
typedef enum
{
    //! 0 - Reserved error code
    E_IPPC_RESERVED = 0,
    //! 1 - Buffer initialization failed
    E_IPPC_BUFFER_INIT_FAIL,
    //! 2 - Invalid chunk index passed to buffer
    E_IPPC_BUFFER_INDEX_CORRUPT,
    //! 3 - Chunk size does not match what is in the meta data
    E_IPPC_BUFFER_CHUNKSIZE_MISMATCH,
    //! 4 - Buffer parameters do not match buffer size
    E_IPPC_BUFFER_MISMATCH,
    //! 5 - Invalid sender port pointer
    E_IPPC_SENDER_INIT_INVALID_PTR,
    //! 6 - Invalid sender meta data pointer
    E_IPPC_SENDER_INIT_META_INVALID_PTR,
    //! 7 - Sender meta data not initialized
    E_IPPC_SENDER_INIT_META_UNINITED,
    //! 8 - Sender port not initialized
    E_IPPC_SENDER_NOT_INITED,
    //! 9 - Invalid receiver meta data pointer
    E_IPPC_SENDER_RECEIVER_INVALID,
    //! 10 - Sender port receiver list full
    E_IPPC_SENDER_RECEIVER_LIST_FULL,
    //! 11 - Sender port reserve failed
    E_IPPC_SENDER_RESERVE_FAILED,
    //! 12 - Sender port detected buffer overflow
    E_IPPC_SENDER_RESERVE_OVERFLOW,
    //! 13 - Sender port API usage monitoring reported incorrect API usage
    E_IPPC_SENDER_INCORRECT_API_USAGE,
    //! 14 - Sender port detected buffer meta data corruption, buffer was overwritten / overindexed.
    E_IPPC_SENDER_DELIVER_CONSISTANCY_FAILED,
    //! 15 - Multiple attach detected towards sender port meta data
    E_IPPC_SENDER_MULTIPLE_ATTACH,
    //! 16 - Invalid chunk index passed to receiver port
    E_IPPC_RECEIVER_INVALID_INDEX,
    //! 17 - Receiver port API usage monitoring reported incorrect API usage
    E_IPPC_RECEIVER_INCORRECT_API_USAGE,
    //! 18 - Multiple attach detected towards receiver port meta data
    E_IPPC_RECEIVER_MULTIPLE_ATTACH,
    //! 19 - Attach performed on receiver port not connected to a sender
    E_IPPC_RECEIVER_NOT_CONNECTED,
    //! 20 - Adding a port system to a registry that is full
    E_IPPC_REGISTRY_FULL,
    //! 21 - Attempting to attach to a non-existing receiver port via a registry
    E_IPPC_REGISTRY_INVALID_RECEIVER,
    //! 22 - Registry address translation failed. Mostly applicable on POSIX systems
    E_IPPC_REGISTRY_ADDRTRANS_FAILED,
    //! 23 - Attempting to use an invalid / uninitialized registry
    E_IPPC_REGISTRY_INVALID,
    //! 24 - Attempting to use a not yet finalized registry
    E_IPPC_REGISTRY_NOT_FINALIZED,
    //! 25 - Attempting to make changes to a finalized registry
    E_IPPC_REGISTRY_FINALIZED,
    //! 26 - Attempting to add a duplicate ID to the registry
    E_IPPC_REGISTRY_DUPLICATE_ID,
    //! 27 - Attempting to add a duplicate sender port with a different ID to the registry
    E_IPPC_REGISTRY_DUPLICATE_SENDER,
    //! 28 - Shared memory handler failed to create port system
    E_IPPC_SHM_HANDLER_CREATE_ERROR,
    //! 29 - Allocator out of memory
    E_IPPC_ALLOC_OUT_OF_MEMORY,
    //! 30 - Debug struct parameters do not match buffer meta data
    E_IPPC_DEBUGSTRUCT_MISMATCH,
    //! 31 - Invalid chunk index passed to observer port
    E_IPPC_OBSERVER_INVALID_INDEX,
    //! 32 - Observer port missed some data chunks between cleanup() and update()
    E_IPPC_OBSERVER_OVERFLOW,
    //! 33 - Observer did not process data fast enough, received data might be invalid
    E_IPPC_OBSERVER_DATA_INTEGRITY
} EIppcError; // PRQA S 4641 # EIppc is a unique identifier to IPPC

//! Ippc error handler callback.
//! Only prototype available in ippc delivery.
//! Must be implemented by integrators.
//! @param f_errorid Error ID enum
//! @param f_error_ptr_00 Pointer towards object that caused the error
//! @param f_error_ptr_01 Secondary pointer towards object that caused the error if applicable
extern void ippc_error_handler(const EIppcError f_errorid,
                              const void* const f_error_ptr_00,
                              const void* const f_error_ptr_01);

#endif //IPPC_STATUS_H
