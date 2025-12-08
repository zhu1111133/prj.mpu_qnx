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
/// @file  ippc_buffer.c
//=============================================================================

#include <stddef.h>

#include "ippc/ippc_buffer.h"

//! Internal macro used to define the magic pattern at the beginning of the buffer
#define MAGIC_PATTERN_BUFFER_START         (0xA5A55A5AU)
//! Internal macro used to define the magic pattern at the end of the buffer
#define MAGIC_PATTERN_BUFFER_END           (0x5A5AA5A5U)
//!Internal macro used to define the magic pattern before each chunk
//! @param f_value Offset of the chunk. Valid offsets: [0 - N] where N is m_chunk_count - 1.
#define MAGIC_PATTERN_BUFFER_ELEM(f_value) ((0xA55A0000U) + ((f_value) & 0xFFFFU))

//! Internal function used to return a pointer to the start meta data struct
//! @param f_meta Pointer to buffer meta data.
//! @return Pointer towards the start meta data struct
static SIppcBufferStartMeta* ippc_get_start_meta(const SIppcBuffer* const f_buffer);

//! Internal function used to return a pointer to the end meta data struct
//! @param f_meta Pointer to buffer meta data.
//! @return Pointer towards the end meta data struct
static SIppcBufferEndMeta* ippc_get_end_meta(const SIppcBuffer* const f_buffer);

//! Internal function used to return a pointer to the start of a chunk, chunk meta data included
//! @param f_meta Pointer to buffer meta data.
//! @param f_idx f_idx Index of the chunk.
//! @return Returns a pointer to the start of the chunk if the index was valid, otherwise returns a NULL pointer.
static void* ippc_get_elem_offset(const SIppcBuffer* const f_buffer, uint32_t f_idx);

void ippc_buffer_setup(const SIppcBuffer* const f_buffer)
{
    uint32_t i;
    SIppcBufferStartMeta* metadata_start;
    SIppcBufferEndMeta* metadata_end;

    metadata_start = ippc_get_start_meta(f_buffer);
    metadata_end   = ippc_get_end_meta(f_buffer);

    metadata_start->m_magic_pattern = MAGIC_PATTERN_BUFFER_START;
    metadata_start->m_padding = 0U;
    metadata_end->m_magic_pattern = MAGIC_PATTERN_BUFFER_END;
    metadata_end->m_padding = 0U;

    for (i = 0; i < f_buffer->m_meta->m_chunk_count; ++i)
    {
        SIppcBufferElemMeta* elem_metadata = ippc_get_elem_meta(f_buffer, i);

        if (NULL != elem_metadata)
        {
            elem_metadata->m_magic_pattern = MAGIC_PATTERN_BUFFER_ELEM(i);
            elem_metadata->m_seq_cntr = 0U;
            elem_metadata->m_reserved_00 = (uint64_t)0U;
            elem_metadata->m_reserved_01 = (uint64_t)0U;
        }
        else
        {
            ippc_error_handler(E_IPPC_BUFFER_INIT_FAIL, (const void*)f_buffer, (const void*)elem_metadata);
        }
    }
}

EIppcStatus ipcc_buffer_consistency_check_boundary(const SIppcBuffer* const f_buffer)
{
    EIppcStatus status = E_IPPC_FAIL;
    const SIppcBufferStartMeta* const start_meta = ippc_get_start_meta(f_buffer);
    const SIppcBufferEndMeta* const end_meta     = ippc_get_end_meta(f_buffer);

    if (MAGIC_PATTERN_BUFFER_START == start_meta->m_magic_pattern &&
        MAGIC_PATTERN_BUFFER_END   == end_meta->m_magic_pattern)
    {
        status = E_IPPC_OK;
    }

    return status;
}

EIppcStatus ipcc_buffer_consistency_check_elem(const SIppcBuffer* const f_buffer, uint32_t f_idx)
{
    EIppcStatus status = E_IPPC_FAIL;
    uint32_t index = ippc_buffer_index_wrap(f_buffer->m_meta, f_idx);
    const SIppcBufferElemMeta* const elem_meta = ippc_get_elem_meta(f_buffer, index);

    if (MAGIC_PATTERN_BUFFER_ELEM(index) == elem_meta->m_magic_pattern)
    {
        status = E_IPPC_OK;
    }

    return status;
}

static SIppcBufferStartMeta* ippc_get_start_meta(const SIppcBuffer* const f_buffer)
{
	//buffer start meta data is always at the very beginning
    // PRQA S 0316 1 # Cast from void* to object* is intentional and necessary
	return (SIppcBufferStartMeta*)f_buffer->m_ptr;
}

static SIppcBufferEndMeta* ippc_get_end_meta(const SIppcBuffer* const f_buffer)
{
    // PRQA S 0316 1 # Cast from void* to uint8_t* is intentional and necessary
	uint8_t* ptr_temp = (uint8_t*)f_buffer->m_ptr;
	//buffer end meta data is at the very end of the buffer
    // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
	uint32_t meta_offset = (uint32_t)((size_t)f_buffer->m_meta->m_size - sizeof(SIppcBufferEndMeta));
    // PRQA S 0310 2 # Cast from uint8_t* to SIppcBufferEndMeta* is intentional and necessary
    // PRQA S 3305 1 # Alignment of meta_offset is guaranteed by design
	return (SIppcBufferEndMeta*)&ptr_temp[meta_offset];
}

static void* ippc_get_elem_offset(const SIppcBuffer* const f_buffer, uint32_t f_idx)
{
	void* result_ptr = NULL;
    // PRQA S 0316 1 # Cast from void* to uint8_t* is intentional and necessary
	uint8_t* ptr_temp = (uint8_t*)f_buffer->m_ptr;
	uint32_t elem_offset = sizeof(SIppcBufferStartMeta);
    // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
	uint32_t elem_size = (uint32_t)(sizeof(SIppcBufferElemMeta) + (size_t)f_buffer->m_meta->m_chunk_size_padded);
	elem_offset = elem_offset + ((elem_size) * f_idx);

	//perform boundary check
	if (elem_offset + elem_size + sizeof(SIppcBufferEndMeta) <= f_buffer->m_meta->m_size)
	{
		result_ptr = (void*)&ptr_temp[elem_offset];
	}

	return result_ptr;
}

SIppcBufferElemMeta* ippc_get_elem_meta(const SIppcBuffer* const f_buffer, uint32_t f_idx)
{
	//metadata always at the beginning of a chunk
    // PRQA S 0316 1 # Cast from void* to SIppcBufferElemMeta* is intentional and necessary
	return (SIppcBufferElemMeta*)ippc_get_elem_offset(f_buffer, f_idx);
}

void* ippc_get_elem_data(const SIppcBuffer* const f_buffer, uint32_t f_idx)
{
	void* result_ptr = NULL;
    // PRQA S 0316 1 # Cast from void* to uint8_t* is intentional and necessary
	uint8_t* ptr_temp = (uint8_t*)ippc_get_elem_offset(f_buffer, f_idx);
	uint32_t elem_data_offset = sizeof(SIppcBufferElemMeta);

	if (NULL != ptr_temp)
	{
		result_ptr = (void*)&ptr_temp[elem_data_offset];
	}

	return result_ptr;
}
