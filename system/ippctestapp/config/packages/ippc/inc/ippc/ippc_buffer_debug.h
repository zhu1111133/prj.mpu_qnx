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
/// @file  ippc_buffer_debug.h
//=============================================================================

#ifndef IPPC_BUFFER_DEBUG_H
#define IPPC_BUFFER_DEBUG_H

#include "ippc/ippc_status.h"
#include "ippc/ippc_buffer_meta.h"

//! Internal macro used to generate debug struct and debug pointer for a buffer.
//! Use the macro without the _INTERN postfix!
#define IPPC_BUFFER_GEN_DEBUG_INTERN(prefix, type_t, chunk_count) \
\
typedef struct \
{ \
    SIppcBufferElemMeta m_meta; \
    type_t m_value; \
} prefix##_##type_t##_IppcElemDebug; \
\
typedef struct \
{ \
    SIppcBufferStartMeta m_meta_start; \
    prefix##_##type_t##_IppcElemDebug m_chunk_array[chunk_count]; \
    SIppcBufferEndMeta m_meta_end; \
} prefix##_##type_t##_##chunk_count##_IppcDebugStruct; \
\
static const volatile prefix##_##type_t##_##chunk_count##_IppcDebugStruct* g_##prefix##_##type_t##_##chunk_count##_IppcDebugStruct __attribute__((used))

//! Macro used to generate debug struct and debug pointer for a buffer.
//! @param prefix The prefix to be used for the debug pointer.
//! @param type_t The type of the interface in the buffer.
//! @param chunk_count The number of chunks in the buffer.
#define IPPC_BUFFER_GEN_DEBUG(prefix, type_t, chunk_count) IPPC_BUFFER_GEN_DEBUG_INTERN(prefix, type_t, chunk_count)

//! Internal macro used to attach a debug pointer to a buffer struct.
//! Use the macro without the _INTERN postfix!
#define IPPC_BUFFER_DEBUG_ATTACH_BUFFER_TWOWAY_INTERN(prefix, type_t, chunk_count, buffer_ptr) \
{ \
    if (sizeof(type_t) == (buffer_ptr)->m_meta->m_chunk_size && chunk_count == (buffer_ptr)->m_meta->m_chunk_count) \
    { \
        g_##prefix##_##type_t##_##chunk_count##_IppcDebugStruct = (volatile prefix##_##type_t##_##chunk_count##_IppcDebugStruct*)(buffer_ptr)->m_ptr; \
        (buffer_ptr)->m_debug = &g_##prefix##_##type_t##_##chunk_count##_IppcDebugStruct; \
    } \
    else \
    { \
        ippc_error_handler(E_IPPC_DEBUGSTRUCT_MISMATCH, (void*)(buffer_ptr), NULL); \
    } \
} \

//! Macro used to attach a debug pointer to a buffer struct.
//! This macro will also set the m_debug member of the buffer struct to point towards the debug pointer.
//! @param prefix The prefix to be used for the debug pointer.
//! @param type_t The type of the interface in the buffer.
//! @param chunk_count The number of chunks in the buffer.
//! @param buffer The variable name of the buffer.
#define IPPC_BUFFER_DEBUG_ATTACH_BUFFER_TWOWAY(prefix, type_t, chunk_count, buffer) IPPC_BUFFER_DEBUG_ATTACH_BUFFER_TWOWAY_INTERN(prefix, type_t, chunk_count, buffer)

//! Internal macro used to attach a debug pointer to a buffer meta data struct.
//! Use the macro without the _INTERN postfix!
#define IPPC_BUFFER_DEBUG_ATTACH_BUFFER_INTERN(prefix, type_t, chunk_count, buffer_meta_ptr) \
{ \
    if (sizeof(type_t) == (buffer_meta_ptr)->m_chunk_size && (chunk_count) == (buffer_meta_ptr)->m_chunk_count) \
    { \
        g_##prefix##_##type_t##_##chunk_count##_IppcDebugStruct = (volatile prefix##_##type_t##_##chunk_count##_IppcDebugStruct*)((size_t)(buffer_meta_ptr)->m_ptr); \
    } \
    else \
    { \
        ippc_error_handler(E_IPPC_DEBUGSTRUCT_MISMATCH, (void*)(buffer_meta_ptr), NULL); \
    } \
} \

//! Macro used to attach a debug pointer to a buffer meta data struct.
//! @param prefix The prefix to be used for the debug pointer.
//! @param type_t The type of the interface in the buffer.
//! @param chunk_count The number of chunks in the buffer.
//! @param buffer The variable name of the buffer meta data.
#define IPPC_BUFFER_DEBUG_ATTACH_BUFFER(prefix, type_t, chunk_count, buffer) IPPC_BUFFER_DEBUG_ATTACH_BUFFER_INTERN(prefix, type_t, chunk_count, buffer)

//! Internal macro used to attach a debug pointer to a sender or receiver port.
//! Use the macro without the _INTERN postfix!
#define IPPC_BUFFER_DEBUG_ATTACH_PORT_INTERN(prefix, type_t, chunk_count, port_ptr) \
{ \
    if (sizeof(type_t) == (port_ptr)->m_buffer.m_meta->m_chunk_size && chunk_count == (port_ptr)->m_buffer.m_meta->m_chunk_count) \
    { \
        g_##prefix##_##type_t##_##chunk_count##_IppcDebugStruct = (volatile prefix##_##type_t##_##chunk_count##_IppcDebugStruct*)(port_ptr)->m_buffer.m_ptr; \
    } \
    else \
    { \
        ippc_error_handler(E_IPPC_DEBUGSTRUCT_MISMATCH, (void*)(port_ptr), (void*)&((port_ptr)->m_buffer)); \
    } \
} \

//! Macro used to attach a debug pointer to a sender or receiver port.
//! @param prefix The prefix to be used for the debug pointer.
//! @param type_t The type of the interface in the buffer.
//! @param chunk_count The number of chunks in the buffer.
//! @param port_ptr The pointer towards the sender or receiver port.
#define IPPC_BUFFER_DEBUG_ATTACH_PORT(prefix, type_t, chunk_count, port_ptr) IPPC_BUFFER_DEBUG_ATTACH_PORT_INTERN(prefix, type_t, chunk_count, port_ptr)

#endif //IPPC_BUFFER_DEBUG_H
