//=============================================================================
/// @copyright (C) 2007-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file
/// @brief Contains one mempool class for a user defined memory manager for fast
/// allocation/deallocation of objects of same size.
/// @author zvh2hi (CR/AEM)
//=============================================================================

#ifndef RB_VFC_FIXEDMEMPOOL_HPP_INCLUDED
#define RB_VFC_FIXEDMEMPOOL_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"              // used for uint32_t, ptrdiff_t,
#include "vfc/core/vfc_assert.hpp"             // used for VFC_ENSURE2
#include "vfc/core/vfc_aligned_storage.hpp"    // used for TAlignedStorage<>
#include "vfc/core/vfc_version.hpp"            // version number
#include "vfc/core/vfc_functionattributes.hpp"

namespace vfc_unit_test {
    template<class TType>
    class FixedplacementmempoolFixture;
}

namespace vfc
{   // namespace vfc opened

    //=============================================================================
    /// @class TFixedMempool
    /// @brief TFixedMempool manages a number of same-sized slots of memory and provides allocation and deallocation of them in
    /// random order.
    /// @details
    /// The memory is of fixed size at compile time and provided by `StorageType` template argument, which defaults to
    /// TAlignedStorage and should be of sufficient size. The implementation uses an embedded freelist for constant
    /// time allocation/deallocation. Use this class if your application allocates/deallocates a huge number of small
    /// objects at runtime (e.g. particle systems) or if your target platform has no heap or free store.
    /// @note The TFixedMempool functionalities are tested by the vfc unit_tests with the StorageTypes
    /// vfc::TAlignedStorage and vfc::TAlignedTypeStorage.
    /// @note A common use is with TAligned2TypeStorage with additional memory behind of what is needed by the
    /// interface (see TFixedMemPoolAllocator and TFixedList). This memory cannot be allocated, but is needed
    /// by upper layers and accessed via the `getBasePointer()` method.
    /// @note The default argument of `StorageType`, TAlignedStorage, can lead to additional additionally wasted
    /// memory, since its default alignment requirement is higher than needed.
    /// @pre The memory provided by `StorageType` shall not be smaller than the size of a chunk times the number of
    /// chunks.
    /// @pre The type `StorageType` has to provide a `begin()` method returning the starting address of the memory.
    /// @pre The allocator `StorageType` has to provide a continuous memory block and to return its start address by a
    /// method `begin()`. It has to fulfill the alignment requirements of the objects of the clients of this class.
    ///
    /// @image html memory-fixedmempool-01.png
    ///
    /// @tparam ChunkSizeValue   Chunk size value in bytes. Must be greater than zero.
    /// @tparam ChunkCountValue  Maximum number of chunks. Must be greater than zero.
    /// @tparam StorageType      Type for raw data storage, defaults to
    ///                          TAlignedStorage<ChunkSizeValue*ChunkCountValue>
    /// @see TFixedMemPoolAllocator, TFixedList
    /// @ingroup vfc_group_memory_managers

    template <int32_t ChunkSizeValue, int32_t ChunkCountValue,
              typename StorageType=TAlignedStorage<ChunkSizeValue*ChunkCountValue> >
    class TFixedMempool
    {
    public:
        /// Definition of the API and ABI version (1.0 since just introduced).
        using ApiVersion = TSemanticVersion<1,0,0>;
        using AbiVersion = TSemanticVersion<1,0,0>;

        using size_type     = int32_t;
        using offset_type   = uint32_t; //< type used for internal offsets of free list

        /// @brief Default constructor.
        ///
        /// @dspec{340} The SW component "vfc" shall create a new empty fixed mempool instance.
        /// @dsphinx{TFixedMempool - default constructor, FUNC_SW_VFC_FIXED_MEMPOOL_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_MEMPOOL}
        TFixedMempool();

        TFixedMempool(const TFixedMempool&) = delete;


        /// Destructor.
        ///
        ~TFixedMempool() VFC_UNITTEST_THROWING_DESTRUCTOR // PRQA S 2045 # Technical debt L2 id=00ddcf4b47b6a01b4720-6fb628c963d2bd0d
        {
           VFC_ENSURE2( 0 == m_usedChunks, "possible memory leakage in TFixedMempool<>~TFixedMempool()" );  // PRQA S 4756 # RB_DEVIATION_RECORD_MOM_03.md
        }

        TFixedMempool& operator=(const TFixedMempool&) = delete;

        /// @brief The malloc method allocates a memory block of at least `numberOfBytes` bytes.
        ///
        /// @dspec{349} The SW component "vfc" shall allocate memory for a given number of bytes not larger than one
        /// entry of a given fixed mempool instance and return a pointer pointing to the allocated memory location.
        /// @dsphinx{TFixedMempool - malloc(), FUNC_SW_VFC_FIXED_MEMPOOL_MALLOC, closed, REQ_SW_VFC_FIXED_MEMPOOL, REQ_SW_VFC_SECURITY_TESTS}
        /// @note Always check the return from malloc.
        /// @note To receive a pointer to a type other than void, use a `static_cast` on the return value.
        /// @pre `numberOfBytes` may not be negative.
        /// @post Returns a valid pointer to the allocated space, or nullptr in case of insufficient memory or `numberOfBytes`
        /// exceeded the specified chunk size. The distance to the base pointer is a multitude of the given chunk size.
        /// @param[in] numberOfBytes Number of bytes for which memory shall be allocated.
        /// @return The pointer to allocated memory or nullptr (see postcondition).
        void* malloc(size_type numberOfBytes);

        /// @brief The free method deallocates a memory block that was previously allocated by a malloc call. It does nothing
        /// when a nullptr was given.
        ///
        /// @dspec{1714} The SW component "vfc" shall deallocate an entry at the given memory position that was
        /// previously allocated by malloc in the given fixed mempool instance.
        /// @dsphinx{TFixedMempool - free(), FUNC_SW_VFC_FIXED_MEMPOOL_FREE, closed, REQ_SW_VFC_FIXED_MEMPOOL, REQ_SW_VFC_SECURITY_TESTS}
        /// @pre `f_memblock_vp` has to be a valid address in the memory block.
        /// @param[in] f_memblock_vp Previously allocated memory block to be freed.
        void free(void* f_memblock_vp);

        /// @brief The getDataBasePointer method provides a pointer with the address to the lowest value type instance in the mempool.
        ///
        /// @dspec{344} The SW component "vfc" shall return a pointer to the entry with the lowest address of the given
        /// fixed mempool instance.
        /// @dsphinx{TFixedMempool - getBasePointer(), FUNC_SW_VFC_FIXED_MEMPOOL_GET_BASE_POINTER, closed, REQ_SW_VFC_FIXED_MEMPOOL}
        /// @return A void pointer to begin of raw memory.
        void* getBasePointer() { return m_storage.begin(); }

        /// @brief The getDataBasePointer method provides a const pointer with the address to the lowest value type instance in the mempool.
        ///
        /// @dspecref{344}
        /// @return Const void pointer to begin of raw memory.
        const void* getBasePointer() const { return m_storage.begin(); }

        /// @brief The getUsedChunks method provides the number of value type instances which are currently stored in the
        /// mempool. If you want to test if the mempool is full, consider using `isFull()` instead.
        ///
        /// @dspec{346} The SW component "vfc" shall return the number of currently allocated entries in the given fixed
        /// mempool instance.
        /// @dsphinx{TFixedMempool - getUsedChunks(), FUNC_SW_VFC_FIXED_MEMPOOL_GET_USED_CHUNKS, closed, REQ_SW_VFC_FIXED_MEMPOOL}
        /// @return The number of used (allocated) chunks.
        size_type getUsedChunks() const { return m_usedChunks; }

        /// @brief Is the mempool full? If true, another allocation will not succeed.
        ///
        /// @dspec{3134} The SW component "vfc" shall return the boolean value "true" if the given fixed mempool instance is full,
        /// otherwise it shall return the boolean value "false".
        /// @dsphinx{TFixedMempool - isFull(), FUNC_SW_VFC_FIXED_MEMPOOL_IS_FULL, closed, REQ_SW_VFC_FIXED_MEMPOOL}
        bool isFull() const { return m_freeHeadIdx == endIdx(); }

        /// @brief The getTotalChunks method provides the maximal number of value type instances which can be stored in the mempool.
        ///
        /// @dspec{345} The SW component "vfc" shall return the maximal number of storable entries in the given fixed
        /// mempool instance.
        /// @dsphinx{TFixedMempool - getTotalChunks(), FUNC_SW_VFC_FIXED_MEMPOOL_GET_TOTAL_CHUNKS, closed, REQ_SW_VFC_FIXED_MEMPOOL}
        /// @return Number of total chunks.
        static constexpr size_type getTotalChunks() { return ChunkCountValue; }

        /// @brief The getChunkSize method provides the physical memory size of a single value type instance.
        ///
        /// @dspec{347} The SW component "vfc" shall return the physical memory size in bytes of a single entry in the given
        /// fixed mempool instance.
        /// @dsphinx{TFixedMempool - getChunkSize(), FUNC_SW_VFC_FIXED_MEMPOOL_GET_CHUNK_SIZE, closed, REQ_SW_VFC_FIXED_MEMPOOL}
        /// @return The size of a single chunk in bytes.
        static constexpr size_type getChunkSize() { return ChunkSizeValue; }

        /// @brief The total size of memory used for objects.
        ///
        /// @dspec{3135} The SW component "vfc" shall return the physical memory size in bytes of all entries in the given fixed
        /// mempool instance.
        /// @dsphinx{TFixedMempool - getStorageSize(), FUNC_SW_VFC_FIXED_MEMPOOL_GET_STORAGE_SIZE, closed, REQ_SW_VFC_FIXED_MEMPOOL}
        /// @return The size of the managed memory in bytes.
        static constexpr size_type getStorageSize() { return getTotalChunks() * getChunkSize(); }

        /// @brief Initializes the embedded freelist. This is like after construction, every slot is marked as free. Do not
        /// call with existing objects in the pool.
        ///
        /// @dspec{342} The SW component "vfc" shall free all allocated memory entries of a given fixed mempool instance.
        /// @dsphinx{TFixedMempool - clear(), FUNC_SW_VFC_FIXED_MEMPOOL_CLEAR, closed, REQ_SW_VFC_FIXED_MEMPOOL}
        void clear();

    protected:
        using storage_type = StorageType;

        /// ASIL B qualification for this class.
        using sw_qal_t = typename vfc::attributes::SoftwareQualifiedType< TFixedMempool >::Asil_B::type_t;

        static_assert( 0 < ChunkCountValue, "Only chunk count values greater zero allowed!" );
        static_assert( 0 < ChunkSizeValue, "Only chunk size values greater zero allowed!" );

        /// The placement_malloc function allocates a memory block of size getChunkSize() at the given chunk aligned
        /// memory address. This is exclusively used by `TFixedPlacementMempool`, but is implemented here due to access
        /// to private members. @note This function iterates over the chunks and is not fast.
        void* placementMalloc( size_type numBytes, const void* const addr );

    private:
        /// The index "one behind" or "one too big" is defined as the "end".
        static constexpr offset_type endIdx() { return static_cast<offset_type>(getTotalChunks()); }
        /// Access to the head pointer (for `TFixedPlacementMempool`).
        offset_type getHead() const {return m_freeHeadIdx; }
        /// Returns the reference to a chunk with index 'idx', but casted as 'offset_type&' as a reinterpretation.
        offset_type& asIntRef( offset_type idx );

        /// Raw storage object providing continuous memory.
        /// Needs to be exposed to `TFixedPlacementMempool`.
        storage_type    m_storage;
        /// Number of chunks currently in use. This member is not needed for allocation and deallocation, but since we
        /// expose it via `getUsedChunks()`, it is not possible to emulate in fast manner.
        size_type       m_usedChunks;
        /// Index of free chunk in freelist. Contains 'end' (@see endIdx()) when full.
        offset_type     m_freeHeadIdx;

        /// Friendship to the unit test.
        template<class TType>
        friend class ::vfc_unit_test::FixedplacementmempoolFixture; // PRQA S 2107 # Technical debt L2 id=00c16b100c5a08cf496e-6035262ef608f428
    };

    /// @tparam ValueType chunk type.
    /// @tparam ChunkCountValue maximum number of chunks.
    template <typename ValueType, int32_t ChunkCountValue>
    using TFixedTypeMempool = TFixedMempool<sizeof(ValueType), ChunkCountValue,
                                            TAlignedTypeStorage<ValueType, ChunkCountValue> >;

}   // namespace vfc closed

#include "vfc/memory/vfc_fixedmempool.inl"

#endif //RB_VFC_FIXEDMEMPOOL_HPP_INCLUDED
