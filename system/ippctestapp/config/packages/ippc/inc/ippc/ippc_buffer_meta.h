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
/// @file  ippc_buffer_meta.h
//=============================================================================

#ifndef IPPC_BUFFER_META_H
#define IPPC_BUFFER_META_H

#include <stdint.h>

#include "ippc/ippc_status.h"
#include "ippc_hw/ippc_hw.h"

//! Metadata placed at the beginning of a buffer
typedef struct
{
    //! Magic pattern used to detect accidental buffer overwrites
    uint32_t m_magic_pattern;
    //! Value used to pad the buffer to 8 bytes
    uint32_t m_padding;
} SIppcBufferStartMeta;

//! Metadata placed at the end of a buffer
typedef struct
{
    //! Magic pattern used to detect accidental buffer overwrites
    uint32_t m_magic_pattern;
    //! Value used to pad the buffer to 8 bytes
    uint32_t m_padding;
} SIppcBufferEndMeta;

//! Metadata placed before each buffer chunk
typedef struct
{
    //! Magic pattern used to detect accidental buffer overwrites
    uint32_t m_magic_pattern;
    //! Sequence counter for buffer chunk
    uint32_t m_seq_cntr;
    //! Reserved meta data value 00
    uint64_t m_reserved_00;
    //! Reserved meta data value 01
    uint64_t m_reserved_01;
} SIppcBufferElemMeta;

//! Struct containing meta data for a buffer

//! For communication between cache incoherent domains, each instance of
//! this data struct shall be either placed in an uncached normal memory region or
//! when caching is enabled then the struct shall be cache line size aligned!
typedef struct
{
    //! Cross architectural pointer towards buffer.
    IPPC_XARCH_PTR m_ptr;
    //! Total size of the buffer.
    uint32_t m_size;
    //! Size of a single chunk in the buffer, without padding.
    uint32_t m_chunk_size;
    //! Size of a single chunk in the buffer, with padding.
    uint32_t m_chunk_size_padded;
    //! Size of the meta data of a chunk.
    uint32_t m_chunk_meta_size;
    //! Total number of chunks in the buffer.
    uint32_t m_chunk_count;
    //! Total size of all meta data in the buffer.
    uint32_t m_total_meta_size;
    //! Cache handling flag for the buffer.
    EIppcCachingState m_caching;
} SIppcBufferMeta;

//! Macro that defines the alignment of each data chunk
#define IPPC_CHUNK_ALIGNMENT ((size_t)8UL)

//! Macro used to align the size of a data chunk
//! @param f_chunk_size The size of the chunk. Recommended to get this with sizeof().
#define IPPC_ALIGN_CHUNK_SIZE(f_chunk_size) \
    ((((size_t)(f_chunk_size) % IPPC_CHUNK_ALIGNMENT) == (size_t)0UL) ? \
    ((size_t)(f_chunk_size)) : ((size_t)(f_chunk_size) - ((size_t)(f_chunk_size) % \
     IPPC_CHUNK_ALIGNMENT) + IPPC_CHUNK_ALIGNMENT))

//! Macro to calculate the size of a buffer based off of the interface size and chunk count.
//! Can be used both at compile time and runtime.
//! @param f_chunk_size The size of the chunk. Recommended to get this with sizeof().
//! @param f_chunk_count The number of chunks.
#define IPPC_CALC_BUFFER_SIZE(f_chunk_size, f_chunk_count) \
(sizeof(SIppcBufferStartMeta) + sizeof(SIppcBufferEndMeta) + \
((sizeof(SIppcBufferElemMeta) + IPPC_ALIGN_CHUNK_SIZE((f_chunk_size))) * (size_t)(f_chunk_count)))

//! Macro used to define a buffer based off of the interface size and chunk count.
//! @param f_name The variable name of the buffer.
//! @param f_chunk_size The size of the chunk. Recommended to get this with sizeof().
//! @param f_chunk_count The number of chunks.
#define IPPC_DEFINE_BUFFER(f_name, f_chunk_size, f_chunk_count) uint8_t f_name[IPPC_CALC_BUFFER_SIZE((f_chunk_size), (f_chunk_count))]

//! Function used to initialize buffer meta data based off of a cross architectural buffer pointer
//! @param f_meta Pointer to buffer meta data.
//! @param f_addr The cross architectural pointer towards the actual location of the buffer.
//! @param f_size The total size of the buffer, including metadata. Recomment to use IPPC_CALC_BUFFER_SIZE() for this parameter.
//! @param f_chunk_size The size of a chunk in the buffer. Recommended to use sizeof() for this parameter.
//! @param f_chunk_count The number of chunks in the buffer
//! @param f_caching Used to define whether to use caching operations on the buffer or not
//! @return Returns E_IPPC_OK if the buffer was properly initialized, E_IPPC_FAIL otherwise.
EIppcStatus ippc_buffer_meta_init_xarch(SIppcBufferMeta* const f_meta,
                                          const IPPC_XARCH_PTR f_addr,
                                                const uint32_t f_size,
                                                const uint32_t f_chunk_size,
                                                const uint32_t f_chunk_count,
                                       const EIppcCachingState f_caching);

//! Function used to initialize buffer meta data
//! @param f_meta Pointer to buffer meta data.
//! @param f_addr The pointer towards the actual location of the buffer.
//! @param f_size The total size of the buffer, including metadata. Recomment to use IPPC_CALC_BUFFER_SIZE() for this parameter.
//! @param f_chunk_size The size of a chunk in the buffer. Recommended to use sizeof() for this parameter.
//! @param f_chunk_count The number of chunks in the buffer
//! @param f_caching Used to define whether to use caching operations on the buffer or not
//! @return Returns E_IPPC_OK if the buffer was properly initialized, E_IPPC_FAIL otherwise.
EIppcStatus ippc_buffer_meta_init(SIppcBufferMeta* const f_meta,
                                       const void* const f_addr,
                                          const uint32_t f_size,
                                          const uint32_t f_chunk_size,
                                          const uint32_t f_chunk_count,
                                 const EIppcCachingState f_caching);

//! Function used to check if buffer meta data is correctly initialized
//! @param f_meta Pointer to buffer meta data.
//! @return Returns E_IPPC_OK if the buffer is properly initialized, E_IPPC_FAIL otherwise.
EIppcStatus ippc_buffer_is_inited(const SIppcBufferMeta* const f_meta);

//! Wraps in index into a valid circular buffer index.
//! @param f_meta Pointer to buffer meta data.
//! @param f_idx The index to be wrapped.
//! @return Returns the wrapped index.
uint32_t ippc_buffer_index_wrap(const SIppcBufferMeta* const f_meta, const uint32_t f_idx);

//! Calculates the difference between two indexes, taking into account the number of chunks
//! in the ring buffer and index overflow.
//! @param f_meta Pointer to buffer meta data.
//! @param f_idx0 The larger index.
//! @param f_idx1 The smaller index.
//! @return Returns the wrapped difference between idx0 and idx1.
uint32_t ipcc_buffer_index_diff(const SIppcBufferMeta* const f_meta, const uint32_t f_idx0, const uint32_t f_idx1);

#endif //IPPC_BUFFER_META_H
