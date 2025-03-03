/// @copyright Copyright (C) 2007-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains the implementation of class TFixedMemPoolAllocator.
/// @author dkn2kor

#ifndef VFC_FIXEDMEMPOOL_ALLOCATOR_HPP_INCLUDED
#define VFC_FIXEDMEMPOOL_ALLOCATOR_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"          // used for size_t, int32_t
#include "vfc/container/vfc_nodebase.hpp"  // used for CIndexNodeBase
#include "vfc/memory/vfc_fixedmempool.hpp" // used for TFixedMempool<>

namespace vfc_unit_test {
    template<class TType>
    class vfc_fixedmempool_allocator;
}

namespace vfc
{   // namespace vfc opened

    /// @class TFixedMemPoolAllocator
    /// @brief
    /// Allocates memory for a fixed memory mempool.
    /// @details
    /// The TFixedMemPoolAllocator reserves memory for a self managing fixed
    /// memory mempool.
    /// @tparam ValueType Value type of the items used in TFixedMemPoolAllocator.
    /// @tparam SizeValue Number of items that can be allocated in
    ///         TFixedMemPoolAllocator.
    /// @ingroup vfc_group_memory_allocators
    template <class ValueType, int32_t SizeValue>
    class TFixedMemPoolAllocator
    {
        static_assert(0 < SizeValue, "Size value must be strictly positive");

    public:

        /// @brief  Type to be places directly after mempool storage.
        using TailType = CIndexNodeBase;

        /// @brief  A type that is managed by the allocator.
        /// @note   size of the ValueType has to be greater than size of int32_t.
        using value_type = ValueType;

        /// @brief  A type that provides a pointer to the type of object managed by the allocator.
        using pointer = value_type*;

        /// @brief  A type that provides a reference to the type of object managed by the allocator.
        using reference = value_type&;

        /// @brief  A type that provides a constant pointer to the type of object managed by
        ///         the allocator.
        using const_pointer = const value_type*;

        /// @brief  A type that provides a constant reference to type of object managed by
        ///         the allocator.
        using const_reference = const value_type&;

        /// @brief  An integral type that can represent the length of any sequence
        ///         that an object of template class allocator can allocate.
        using size_type = int32_t;

        /// @brief  A signed integral type that can represent the difference between values of
        ///         pointers to the type of object managed by the allocator.
        using difference_type = int32_t;

        /// @brief  The type to be used for addressing node links i.e. previous/next members.
        using link_type = uint32_t;

        /// @brief Allocator does store data inside members.
        using inplace_storage_flag = true_t;

    public:

        /// @details        A structure that enables an allocator for objects of one type to
        ///                 allocate storage for objects of an other type.
        /// @tparam         OtherValueType  Value type of the other TFixedMemPoolAllocator.
        template <class OtherValueType>
        struct rebind
        {
            using other =  TFixedMemPoolAllocator<OtherValueType,SizeValue>;
        };

        /// @details        A structure that enables an allocator for objects of one type to
        ///                 allocate storage for objects of an other type.
        /// @tparam         OtherValueType  Value type of the other TFixedMemPoolAllocator.
        /// @tparam         OtherSizeValue  Size value of the other mempool allocator.
        template <class OtherValueType, int32_t OtherSizeValue>
        struct rebind2
        {
            using other =  TFixedMemPoolAllocator<OtherValueType,OtherSizeValue>;
        };

    public:

        /// @dspec{359}     The SW component "vfc" shall create a new empty Fixed mempool
        ///                 allocator instance.
        /// @dsphinx{TFixedMemPoolAllocator - default constructor, FUNC_SW_VFC_FIXED_MEMPOOL_ALLOCATOR_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_MEMPOOL_ALLOCATOR}
        /// @details        Default c'tor, reserves fixed mempool memory
        /// @note           The reserved memblock is not initialized (for performance reasons)
        TFixedMemPoolAllocator(void);

        TFixedMemPoolAllocator (const TFixedMemPoolAllocator&) = delete;

        template <class OtherValueType, int32_t OtherSizeValue>
        explicit TFixedMemPoolAllocator (const TFixedMemPoolAllocator<OtherValueType,OtherSizeValue>&) = delete;

        /// D'tor
        ~TFixedMemPoolAllocator(void) = default;

        TFixedMemPoolAllocator& operator=(const TFixedMemPoolAllocator&) = delete;

        /// @dspec{362}     The SW component "vfc" shall allocate an area of memory suitable for
        ///                 one item inside a given Fixed mempool allocator instance and return a
        ///                 pointer to the start of this allocated memory.
        /// @dsphinx{TFixedMemPoolAllocator - allocate(), FUNC_SW_VFC_FIXED_MEMPOOL_ALLOCATOR_ALLOCATE, closed, REQ_SW_VFC_FIXED_MEMPOOL_ALLOCATOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        Allocates memory to store one element of size 'ValueType'.
        /// @note           TFixedMemPoolAllocator asserts if the count value is other than 1.
        /// @note           Validate returned pointer for not being NULL value after calling
        ///                 allocate().
        /// @param[in]      f_count  has to be 1 to allocate memory for one element of size
        ///                 'ValueType'.
        /// @return         pointer to allocated memory block or 0, if allocation failed.
        /// @pre            f_count must not be an other value than 1.
        pointer allocate (size_type f_count);

        /// @dspecref{362}
        /// @dsphinx{TFixedMemPoolAllocator - allocate(), FUNC_SW_VFC_FIXED_MEMPOOL_ALLOCATOR_ALLOCATE_WITH_NULLPTR, closed, REQ_SW_VFC_FIXED_MEMPOOL_ALLOCATOR}
        /// @details        Allocates memory to store one element of size 'ValueType'.
        /// @note           TFixedMemPoolAllocator asserts if the count value is other than '1'.
        /// @note           Validate returned pointer for not being NULL value after calling allocate().
        /// @param[in]      f_count has to be 1 to allocate memory for one element of size 'ValueType'.
        /// @param[in]      -  unused parameter.
        /// @return         pointer to allocated memory block or 0, if allocation failed.
        /// @pre            `f_count` must not be an other value than 1.
        pointer allocate (size_type f_count, const void*);

        /// @dspec{366}     The SW component "vfc" shall release allocated memory of one item at
        ///                 a given memory address from the given Fixed mempool allocator instance.
        /// @dsphinx{TFixedMemPoolAllocator - deallocate(), FUNC_SW_VFC_FIXED_MEMPOOL_ALLOCATOR_DEALLOCATE, closed, REQ_SW_VFC_FIXED_MEMPOOL_ALLOCATOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        Frees the memory of one element of size 'ValueType' allocated before.
        /// @note           TFixedMemPoolAllocator asserts if the count value is other than '1'.
        /// @param[in]      f_ptr  pointer to the memory received by the call of allocate().
        /// @param[in]      f_count  the number of value type instances to be deallocated from
        ///                 storage. Needs to be '1'.
        /// @pre            `f_ptr` must not be `nullptr`.
        /// @pre            `f_count` must not be an other value than 1.
        void deallocate( pointer f_ptr, size_type f_count );

        /// @dspec{364}     The SW component "vfc" shall return the first memory location
        ///                 of the given Fixed mempool allocator instance.
        /// @dsphinx{TFixedMemPoolAllocator - getBasePointer(), FUNC_SW_VFC_FIXED_MEMPOOL_ALLOCATOR_GET_BASE_POINTER, closed, REQ_SW_VFC_FIXED_MEMPOOL_ALLOCATOR}
        /// @details        Gives a pointer the startaddress of the fixed memory pool.
        /// @return         base address for index-based addressing
        pointer         getBasePointer();

        /// @dspecref{364}
        /// @details        Gives a pointer the startaddress of the fixed memory pool.
        /// @return         const base address for index-based addressing
        const_pointer   getBasePointer() const;

        /// @dspec{367}     The SW component "vfc" shall return the maximal number of storable
        ///                 items in the given Fixed mempool allocator instance.
        /// @dsphinx{TFixedMemPoolAllocator - max_size(), FUNC_SW_VFC_FIXED_MEMPOOL_ALLOCATOR_MAX_SIZE, closed, REQ_SW_VFC_FIXED_MEMPOOL_ALLOCATOR}
        /// @details        Returns the maximal available number of elements.
        /// @return         maximal available number of elements.
        size_type max_size (void) const;

        /// @dsphinx{TFixedMemPoolAllocator - num_free_items(), FUNC_SW_VFC_FIXED_MEMPOOL_ALLOCATOR_NUM_FREE_ITEMS, closed, REQ_SW_VFC_FIXED_MEMPOOL_ALLOCATOR}
        /// @details        Calculates the number of currently not allocated memory items.
        /// @return         number of currently not allocated memory items.
        size_type num_free_items (void) const;

    private:
        using offset_type = typename vfc::TFixedMempool<sizeof(ValueType), SizeValue>::offset_type;

        // enums
        enum {
            /// Elements should be as least as big as their references.
            ElementSize  = TMax<sizeof(ValueType),sizeof(offset_type)>::value,  ///< Indicates the size of ValueType
            ArraySizeValue = SizeValue,                                         ///< Indicates the size of the arrays
        };

        enum {
            CommonAlign = TMax<TAlignmentOf<ValueType>::value, TAlignmentOf<TailType>::value>::value,
        };


        union alignas(offset_type) AlignedToEmbeddedOffsetValueType // PRQA S 2176 # Technical debt L2 id=00c1c3d4180a04754eb5-f21824cd1dff3a25
        {
            AlignedToEmbeddedOffsetValueType() = delete;
            AlignedToEmbeddedOffsetValueType(const AlignedToEmbeddedOffsetValueType&) = delete;
            AlignedToEmbeddedOffsetValueType& operator=(const AlignedToEmbeddedOffsetValueType&) = delete;
            ~AlignedToEmbeddedOffsetValueType() VFC_NOEXCEPT {}
            ValueType m_dummy;
        };
        /// For `ValueTypes` smaller than an offset, use a `ValueType` with an alignment of an offset, increasing
        /// effectively the 'sizeof'.
        using AlignedValueType = typename TIf<(sizeof(ValueType) >= sizeof(offset_type)),
                    ValueType,
                    AlignedToEmbeddedOffsetValueType>::type;
        /// The actual type of an element of the mempool below. Using the enhanced value type from above. Also
        /// allocating space for a 'tail' (`CNodeBase`), which is only used by `TFixedList` to store the 'head' behind
        /// the mempool.
        using storage_type = TAligned2TypeStorage<AlignedValueType,ArraySizeValue,TailType,1, CommonAlign>;
        static_assert((sizeof(storage_type) >= ElementSize*ArraySizeValue+sizeof(TailType)),
                      "size assertion failed");

        /// The type of the mempool, providing the objects. Albeit it takes element-count and element-size, it is
        /// reserving more memory by specifying the storage type defined above.
        using mempool_type = vfc::TFixedMempool<ElementSize, ArraySizeValue, storage_type>;

        mempool_type m_memPool;

    private:
        /// @tparam TType value type
        template<class TType>
        friend class ::vfc_unit_test::vfc_fixedmempool_allocator; // PRQA S 2107 # Technical debt L2 id=00c1b9f67e5d76c042bb-a804b62fc153d40a
    };


    /// @dspec{1843}    The SW component "vfc" shall return the boolean value "true" if the
    ///                 two given Fixed mempool allocator instances of possibly different
    ///                 types and different sizes are pointing to the same memory otherwise
    ///                 it shall return the boolean value "false".
    /// @dsphinx{TFixedMemPoolAllocator - equality operator: equal to, FUNC_SW_VFC_FIXED_MEMPOOL_ALLOCATOR_EQUAL_OPERATOR, closed, REQ_SW_VFC_FIXED_MEMPOOL_ALLOCATOR}
    /// @details        Test for allocator equality. @sa     TFixedMemPoolAllocator
    /// @tparam         Value1Type  Value type of the fixed block allocator on the left.
    /// @tparam         Size1Value  Size value of the fixed block allocator on the left.
    /// @tparam         Value2Type  Value type of the fixed block allocator on the right.
    /// @tparam         Size2Value  Size value of the fixed block allocator on the right.
    /// @param          f_alloc1  The object of the type `TFixedMemPoolAllocator<>` to be compared.
    /// @param          f_alloc2  The object of the type `TFixedMemPoolAllocator<>` to be compared.
    /// @return         `true` if lhs and rhs are equal, `false` if they are not equal
    template<   class Value1Type, int32_t Size1Value,
                class Value2Type, int32_t Size2Value>
    inline
    bool operator== (   const TFixedMemPoolAllocator<Value1Type, Size1Value>& f_alloc1,
                        const TFixedMemPoolAllocator<Value2Type, Size2Value>& f_alloc2)
    {
        // allocators are equal if and only if they are the identical object
        // we have to cast to void* because it is possible that
        // we are comparing allocators of different types
        return (static_cast<const void*>(&f_alloc1) == static_cast<const void*>(&f_alloc2));
    }


    /// @dspec{1844}    The SW component "vfc" shall return the boolean value "true" if the
    ///                 two given Fixed mempool allocator instances of possibly different
    ///                 types and different sizes are NOT pointing to the same memory
    ///                 otherwise it shall return the boolean value "false".
    /// @dsphinx{TFixedMemPoolAllocator - equality operator: not equal to, FUNC_SW_VFC_FIXED_MEMPOOL_ALLOCATOR_NOT_EQUAL_OPERATOR, closed, REQ_SW_VFC_FIXED_MEMPOOL_ALLOCATOR}
    /// @details        Test for allocator inequality. @sa     TFixedMemPoolAllocator
    /// @tparam         Value1Type  Value type of the fixed block allocator on the left.
    /// @tparam         Size1Value  Size value of the fixed block allocator on the left.
    /// @tparam         Value2Type  Value type of the fixed block allocator on the right.
    /// @tparam         Size2Value  Size value of the fixed block allocator on the right.
    /// @param          f_alloc1  The object of the type `TFixedMemPoolAllocator<>` to be compared.
    /// @param          f_alloc2  The object of the type `TFixedMemPoolAllocator<>` to be compared.
    /// @return         `true` if lhs and rhs are not equal, `false` if they are equal
    template<   class Value1Type, int32_t Size1Value,
                class Value2Type, int32_t Size2Value>
    inline
    bool operator!= (   const TFixedMemPoolAllocator<Value1Type, Size1Value>& f_alloc1,
                        const TFixedMemPoolAllocator<Value2Type, Size2Value>& f_alloc2)
    {
        // just negate equality
        return !(f_alloc1 == f_alloc2);
    }
}   // namespace vfc closed

#include "vfc/memory/vfc_fixedmempool_allocator.inl"

#endif // VFC_FIXEDMEMPOOL_ALLOCATOR_HPP_INCLUDED
