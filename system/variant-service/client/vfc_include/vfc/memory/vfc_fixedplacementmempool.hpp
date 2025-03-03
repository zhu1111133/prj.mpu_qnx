//=============================================================================
/// @copyright Copyright (c) 2007-2020  Robert Bosch GmbH. All rights reserved.
/// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
/// distribution is an offensive act against international law and may be
/// prosecuted under federal law. Its content is company confidential.
/// @file
/// @author zvh2hi (CR/AEM)
//=============================================================================

#ifndef RB_VFC_FIXEDPLACEMENTMEMPOOL_HPP_INCLUDED
#define RB_VFC_FIXEDPLACEMENTMEMPOOL_HPP_INCLUDED

// vfc core includes
#include "vfc/core/vfc_types.hpp"           // used for uint32_t, ptrdiff_t,
#include "vfc/core/vfc_aligned_storage.hpp" // used for TAlignedStorage<>
#include "vfc/core/vfc_functionattributes.hpp"

// vfc/memory includes
#include "vfc/memory/vfc_fixedmempool.hpp"  // used as base class

namespace vfc
{   // namespace vfc opened

    //=============================================================================
    /// @class TFixedPlacementMempool
    /// @brief TFixedPlacementMempool is a user defined memory manager for fast allocation/deallocation of objects of same
    /// size.
    /// @details
    /// TFixedPlacementMempool manages a fixed sized block of memory. It uses an embedded freelist for constant time
    /// allocation/deallocation. Use this class if your application allocates/deallocates a huge number of small objects
    /// at runtime (e.g. particle systems) or if your target platform. It inherits from TFixedMempool and extends the
    /// functionality through a `placement_malloc`, where the user can decide which chunk of memory should be used for the
    /// allocation.
    ///
    /// @image html memory-fixedmempool-01.png
    ///
    /// @tparam ChunkSizeValue   Chunk size in bytes. Must be greater than zero.
    /// @tparam ChunkCountValue  Maximum number of chunks. Must be greater than zero.
    /// @author zvh2hi
    /// @ingroup vfc_group_memory_managers

    template <int32_t ChunkSizeValue, int32_t ChunkCountValue>
    class TFixedPlacementMempool : public TFixedMempool<ChunkSizeValue, ChunkCountValue>
    {
    public:
        using baseClass_t = TFixedMempool<ChunkSizeValue, ChunkCountValue>;

        using typename baseClass_t::size_type;
        using typename baseClass_t::offset_type;

        /// @brief Default constructor.
        ///
        /// @dspec{1421} The SW component "vfc" shall construct a new empty Fixed placement mempool instance.
        /// @dsphinx{TFixedPlacementMempool - default constructor, FUNC_SW_VFC_FIXED_PLACEMENT_MEMPOOL_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_PLACEMENT_MEMPOOL}
        TFixedPlacementMempool():baseClass_t() {} // PRQA S 2628 # Technical debt L2 id=00c13f6496711b974c61-b407229ef6b6dd9a

        TFixedPlacementMempool(const TFixedPlacementMempool&) = delete;

        /// Destructor.
        ///
        ~TFixedPlacementMempool() VFC_NOEXCEPT;

        TFixedPlacementMempool& operator=(const TFixedPlacementMempool&) = delete;

        /// @brief The placement_malloc function allocates a memory block of size getChunkSize() at the given chunk aligned
        /// memory address.
        /// A type cast can be used to obtain a pointer to a type other than void. The storage space pointed to by the
        /// return value is aligned to the given chunk size. Always check the return value of placement_malloc().
        ///
        /// @dspec{1423} The SW component "vfc" shall allocate a given number of bytes of memory at the given memory
        /// pointer position from the given mempool instance and return a pointer to this allocated memory.
        /// @dsphinx{TFixedPlacementMempool - placement_malloc(), FUNC_SW_VFC_FIXED_PLACEMENT_MEMPOOL_PLACEMENT_MALLOC, closed, REQ_SW_VFC_FIXED_PLACEMENT_MEMPOOL}
        /// @note
        /// Valid sizes are from 0 to getChunkSize(). Always a complete chunk is allocated and returned. If
        /// the pointer given is not aligned to getChunkSize() placement_malloc() returns nullptr.
        /// @note As the know address must be searched in an internal singly-linked list the complexity
        /// of placement_malloc both in the success and in the failure case is ChunkCountValue.
        /// @return
        /// A void pointer to the allocated space, or 0 if there is insufficient chunks available, f_size exceeds the
        /// specified chunk size, the given chunk pointer is not in the free list or it is not aligned to chunk size.
        /// @param f_size           Number of bytes to allocate.
        /// @param f_chunkAddr_p    Address of chunk to use for allocation.
        /// @pre f_size is not negative.
        /// @pre f_chunkAddr_p must point to the beginning of a valid and free chunk out of this allocator object.
        ///
        void* placement_malloc( size_type f_size, const void* const f_chunkAddr_p )
        { return baseClass_t::placementMalloc( f_size, f_chunkAddr_p ); }

    private:
        /// Template argument checks.
        static_assert(0 < ChunkSizeValue,  "Chunk size must be greater than zero");
        static_assert(0 < ChunkCountValue, "Chunk count must be greater than zero");
        /// ASIL B
        using sw_qal_t = typename vfc::attributes::SoftwareQualifiedType< TFixedPlacementMempool >::Asil_B::type_t;
    };


}   // namespace vfc closed
#include "vfc/memory/vfc_fixedplacementmempool.inl"

#endif //RB_VFC_FIXEDPLACEMENTMEMPOOL_HPP_INCLUDED
