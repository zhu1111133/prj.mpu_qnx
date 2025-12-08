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
/// @file  ippc_alloc.h
//=============================================================================

#ifndef IPPC_SHM_ALLOC_H
#define IPPC_SHM_ALLOC_H

#include <stddef.h>
#include <stdint.h>

//! IPPC allocation result struct
typedef struct
{
    //! Pointer to the allocated item.
    void*  m_ptr;
    //! Offset in the buffer to the allocated item.
    size_t m_offset;
    //! Size of the allocated item.
    size_t m_size;
} SIppcAllocResult;

//! Struct storing IPPC allocator meta data.
typedef struct
{
    //! Pointer to buffer that the allocator can use.
    uint8_t*       m_ptr;
    //! Offset to apply to all addresses returned by allocator.
    size_t         m_offset;
    //! Maximum size of the available buffer.
    size_t         m_size;
    //! Alignment rule to follow. A value of zero means no alignment.
    size_t         m_alignment;
    //! Next free byte in the buffer.
    size_t         m_write_idx;
    //! Error counter. Normally should always be zero.
    uint32_t       m_error;
} SIppcAlloc;

//! Function to allocate a certain amount of data via the allocator.
//! @param f_alloc Pointer to the allocator struct.
//! @param f_size The size of the data to allocate.
//! @return Returns an allocation result struct.
//! If an error happened during allocation the IPPC error handler is called and
//! in the return struct all pointers shall be NULL and the size set to zero.
SIppcAllocResult ippc_alloc_reserve(SIppcAlloc* const f_alloc, const size_t f_size);

//! Function to initialize an allocator struct.
//! @param f_alloc Pointer to the allocator struct.
//! @param f_ptr Pointer to the buffer that the allocator shall use.
//! @param f_size The size of the buffer that the allocator shall use.
//! @param f_alignment The alignment rule to follow. A value of zero means no alignment.
void ippc_alloc_init(SIppcAlloc* const f_alloc,
                           void* const f_ptr,
                          const size_t f_size,
                          const size_t f_alignment);

//! Function to initialize an allocator struct with a fixed offset allocation results.
//! @param f_alloc Pointer to the allocator struct.
//! @param f_ptr Pointer to the buffer that the allocator shall use.
//! @param f_size The size of the buffer that the allocator shall use.
//! @param f_alignment The alignment rule to follow. A value of zero means no alignment.
//! @param f_offset The offset to apply to all returned offsets.
void ippc_alloc_init_offset(SIppcAlloc* const f_alloc,
                                  void* const f_ptr,
                                 const size_t f_size,
                                 const size_t f_alignment,
                                 const size_t f_offset);

//! Function to get the write index of the buffer, how much data is currently in use.
//! @param f_alloc Pointer to the allocator struct.
//! @return Returns the amount of data used in the buffer.
size_t ippc_alloc_get_write_idx(const SIppcAlloc* const f_alloc);

//! Function to get the size of the buffer used by the allocator.
//! @param f_alloc Pointer to the allocator struct.
//! @return Returns the size of the buffer.
size_t ippc_alloc_get_size(const SIppcAlloc* const f_alloc);


#endif //IPPC_SHM_ALLOC_H
