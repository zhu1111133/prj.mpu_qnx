//=============================================================================
/// @copyright (C) 2007-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @author zvh2hi (CR/AEM)
//=============================================================================

#ifndef RB_VFC_FIXEDMEMPOOL_INL_INCLUDED
#define RB_VFC_FIXEDMEMPOOL_INL_INCLUDED

namespace vfc {
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


template< vfc::int32_t ChunkSizeValue, vfc::int32_t ChunkCountValue, typename StorageType >
TFixedMempool<ChunkSizeValue,ChunkCountValue,StorageType>::TFixedMempool()
    :m_storage{}
    ,m_usedChunks{}
    ,m_freeHeadIdx{}
{
    // These static assertions cannot be in the class itself. There are early instantiations like originating from
    // TList, which wouldn't compile, but they need nested type definitions. The actual instantiation which is used has the
    // correct ChunkSizeValue, hence delay static checks to the constructor.
    static_assert( getStorageSize() <= sizeof(StorageType),
                    "Size of given storage type cannot be smaller than what this class manages.");
    // Free chunks in mempool are used to store administrative data (list of free chunks).
    static_assert( ChunkSizeValue >= sizeof(offset_type), "The chunk size value has to be at least of size offset_type!");
    static_assert( (ChunkSizeValue % alignof(offset_type)) == 0, "Alignment restriction of offset_type not fulfilled." );
    static_assert( alignof(storage_type) >= alignof(offset_type), "Alignment restriction of offset_type not fulfilled." );
    clear();
}


template< int32_t ChunkSizeValue, int32_t ChunkCountValue, typename StorageType >
void* TFixedMempool<ChunkSizeValue,ChunkCountValue,StorageType>::malloc (size_type numberOfBytes)
{
    VFC_REQUIRE2( 0 <= numberOfBytes, "numberOfBytes must not be negative" );

    // Check if there are chunks left and requested size fits into chunk.
    if ( isFull() || ( getChunkSize() < numberOfBytes ) )
    {
        return nullptr;
    }

    // Read the 'next' index out of chunk and store into m_freeHeadIdx.
    offset_type& chunk { asIntRef( getHead() ) };
    m_freeHeadIdx = chunk;

    // Update stats.
    ++m_usedChunks;

    return static_cast<void*>( &chunk );
}


template< int32_t ChunkSizeValue, int32_t ChunkCountValue, typename StorageType >
void TFixedMempool<ChunkSizeValue,ChunkCountValue,StorageType>::free (void* f_memblock_vp)
{
    // Early exit (allowed operation).
    if (nullptr == f_memblock_vp)
    {
        return;
    }

    // Get memory bounds.
    const char_t* const chunkBegin { static_cast<const char_t*>(m_storage.begin()) };
    // qacpp-3705-R1: Providing memory management.
    const char_t* const chunkEnd { chunkBegin + ( endIdx() * static_cast<offset_type>(getChunkSize()) ) }; // PRQA S 3705 # R1

    // Reinterpret given void pointer.
    char_t* const chunkToFree { static_cast<char_t*>(f_memblock_vp) };

    // Sanity check 1: Is pointer inside memory block at all?

    // qacpp 2669: Comparing two pointers is unspecified, unless they originate from the same array. This is the
    // case here: `chunkBegin` and `chunkEnd` are out of our buffer, and `chunkToFree` is the function argument, which
    // has to be exactly of the value which was returned by `malloc()` before. Hence it is pointing into `m_storage`,
    // too. Helix didn't see it in data-flow analysis. The comparison is needed for the safety assertion that this
    // prerequisite is indeed met.
    // Convert back to normal suppression (remove TD hash, insert dash) once ruleset 2.4 is out (PJIF-41157).

    bool const isInsideOurMem = (chunkBegin <= chunkToFree) && (chunkToFree < chunkEnd);
    VFC_REQUIRE2( isInsideOurMem, "f_memblock_vp must be inside memory block" );

    // qacpp-3705-R1: Providing memory management.

    // qacpp-2668: See rationale of qacpp-2669 above. After it is ensured, that the pointer originates from our
    // array, the index is calculated by subtraction and division.

    size_type const idx{ static_cast<size_type>(chunkToFree - chunkBegin) / getChunkSize() }; // PRQA S 3705 # R1 // PRQA S 2668
    offset_type const chunkIdx{ static_cast<offset_type>(idx) };

    offset_type& chunk { asIntRef( chunkIdx ) };

    // Sanity check 2: Is pointing to beginning of array element?
    bool const isAligned = (static_cast<void*>(&chunk) == f_memblock_vp);
    VFC_REQUIRE2( isAligned, "Memory is not properly aligned." );
    if( !isInsideOurMem || !isAligned )
    {
        // qacpp-2880-R1: Code may not be reachable in all cases. Double safety: It's a precondition, but do a runtime
        // check and don't proceed if out-of-bounds. Not 'dead code' in case of bugs.
        return; // PRQA S 2880 # R1
    }

    // Save old head into chunk.
    chunk = getHead();

    // Store new head.
    m_freeHeadIdx = chunkIdx;

    // Update stats.
    --m_usedChunks;
}


template< int32_t ChunkSizeValue, int32_t ChunkCountValue, typename StorageType >
void TFixedMempool<ChunkSizeValue,ChunkCountValue,StorageType>::clear()
{
    // Setup of the embedded freelist.
    // We have at least one chunk. If only one, that's already storing 'end'.
    for( offset_type chunkIdx {0U}; chunkIdx < endIdx(); ++chunkIdx )
    {
        // Store the index of the next free chunk, or 'end'.
        asIntRef( chunkIdx ) = chunkIdx + 1U;
    }

    // Point the freelist head to the first chunk. First one has to exist.
    m_freeHeadIdx = 0U;

    // Reset used chunk count.
    m_usedChunks = 0;
}


template< int32_t ChunkSizeValue, int32_t ChunkCountValue, typename StorageType >
void* TFixedMempool<ChunkSizeValue,ChunkCountValue,StorageType>::placementMalloc( size_type numBytes, const void* const addr ) // PRQA S 2755 # Technical debt L6 id=00c14505750b66124a48-b3f61d30e1e420d8
{
    VFC_REQUIRE2( 0 <= numBytes , "numberOfBytes must not be negative" );
    // Check if there are chunks left and requested size fits into chunk.
    if ( isFull() || ( getChunkSize() < numBytes ) )
    {
        return nullptr;
    }

    // Get memory bounds.
    const char_t* const chunkBegin { static_cast<const char_t*>(m_storage.begin()) };
    const char_t* const chunkEnd { chunkBegin + ( endIdx() * static_cast<offset_type>(getChunkSize()) ) }; // PRQA S 3705 # Technical debt L2 id=00c1909c029217be42b8-e2969acc00f254d6

    // Reinterpret given void pointer.
    const char_t* const chunkToAlloc { static_cast<const char_t*>(addr) };

    // Sanity check 1: Is pointer inside memory block at all?
    bool const isInsideOurMem = (chunkBegin <= chunkToAlloc) && (chunkToAlloc < chunkEnd);
    VFC_REQUIRE2( isInsideOurMem, "addr must be inside memory block" );

    // qacpp-3705-R1: Providing memory management.
    vfc::ptrdiff_t ptrDiff = chunkToAlloc - chunkBegin; // PRQA S 3705 # R1
    offset_type const newIdx{ static_cast<offset_type>(ptrDiff) / static_cast<offset_type>(getChunkSize()) };
    offset_type& chunk { asIntRef( newIdx ) };

    // Sanity check 2: Is pointing to beginning of array element?
    bool const isAligned = (static_cast<void*>(&chunk) == addr);
    VFC_REQUIRE2( isAligned, "Memory is not properly aligned." );
    if( !isInsideOurMem || !isAligned )
    {
        // qacpp-2880-R1: Code may not be reachable in all cases. Double safety: It's a precondition, but do a runtime
        // check and don't proceed if out-of-bounds. Not 'dead code' in case of bugs.
        return nullptr; // PRQA S 2880 # R1
    }

    // Special case handling if searched chunk offset is the head of free list
    if( newIdx == getHead() )
    {
        return malloc( numBytes );
    }

    offset_type currIdx {getHead()};
    offset_type prevIdx {};
    do
    {
        // Iterate one step.
        prevIdx = currIdx;
        currIdx = asIntRef( currIdx );
        if( newIdx == currIdx )
        {
            // Found it.
            // Copy the next pointer and write into predecessor.
            asIntRef( prevIdx ) = asIntRef( currIdx );
            // Update stats.
            ++m_usedChunks;
            // Return address.
            return static_cast<void*>( &asIntRef( currIdx ) );
        }
    } while( currIdx < endIdx() );

    // Not found
    return nullptr;
}


template< int32_t ChunkSizeValue, int32_t ChunkCountValue, typename StorageType >
inline
auto TFixedMempool<ChunkSizeValue,ChunkCountValue,StorageType>::asIntRef( offset_type idx ) -> offset_type&
{
    // Pointer to begin plus idx * size is pointer to chunk. Pointer arithmetic has to be in bytes, hence 'char*'.
    // R1: Providing memory management.
    char_t* const chunkPtr { static_cast<char_t*>( m_storage.begin() ) + (static_cast<size_type>(idx) * getChunkSize()) }; // PRQA S 3705 # R1 // PRQA S 2856 # Technical debt L5 id=00c14011e3a10606414b-f8361c553a952d61 // PRQA S 2801 # Technical debt L5 id=00c13f59cd2fa9864c01-7f66c79e3751d9c5

    // qacpp-3033: This is a cast from char* to int*, which has a higher alignment requirement. This requirement
    // is ensured statically in the constructor and applies to all casts, as they are spaced out by getChunkSize().

    // qacpp-3030: The reinterpretation of the raw memory as an int* is to store indices. Strict aliasing is not a
    // problem here because (1) it is a cast from a char* and (2) we only alias 'logically free' memory chunks, which is
    // mutually exclusive to the usage by the client.

    return *(reinterpret_cast<offset_type*>(chunkPtr)); // PRQA S 3033 // PRQA S 3030
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
} // NS vfc
#endif //RB_VFC_FIXEDMEMPOOL_INL_INCLUDED
