/// @copyright Copyright (C) 2006-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains one allocator class for a fixed-size contiguous memory
///        block and related operators.
/// @author ZVH2HI (CR/AEM)
/// @swcomponent vfc

#ifndef VFC_FIXEDBLOCK_ALLOCATOR_HPP_INCLUDED
#define VFC_FIXEDBLOCK_ALLOCATOR_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"               // used for size_t, int32_t
#include "vfc/core/vfc_aligned_storage.hpp"     // used for TAlignedStorage<>

namespace vfc_unit_test {
    template<class TType>
    class vfc_fixedblock_allocator;
}

namespace vfc
{   // namespace vfc opened

    /// @class TFixedBlockAllocator
    /// @brief
    /// Allocates memory from a fixed-size contiguous memory block.
    /// @details
    /// The TFixedBlockAllocator manages a fixed-size, contiguous memory area
    /// divided into allocated and unallocated portions.
    /// A break pointer (brk) contains the address of the unallocated portion.
    /// It initially points to the beginning of the internal memblock.
    /// You allocate memory by moving the pointer upwards and you free memory
    /// by moving the pointer downwards (stack-like).
    /// @note
    /// In order to successfully reclaim previously allocated memory, the blocks
    /// have to be freed in the reverse order they have been allocated -
    /// otherwise they are lost until the whole allocator is destructed.
    /// @tparam ValueType value type of the items used in fixed block allocator.
    /// @tparam SizeValue number of items that can be allocated in fixed block
    ///         allocator.
    /// @ingroup vfc_group_memory_allocators
    template <class ValueType, int32_t SizeValue>
    class TFixedBlockAllocator
    {
    public:
        static_assert(SizeValue >= 0, "Items number must not be negative!");

        using value_type = ValueType;
        using pointer = value_type*;
        using reference = value_type&;
        using const_pointer = const value_type*;
        using const_reference = const value_type&;

        using size_type = int32_t;
        using difference_type = ptrdiff_t;

        /// @brief Allocator does store data inside members.
        using inplace_storage_flag = true_t;

    public:
        /// @details        A structure that enables an allocator for objects of
        ///                 one type to allocate storage for objects of an other type.
        /// @tparam         OtherValueType  value type of the other fixed block allocator.
        template <class OtherValueType>
        struct rebind
        {
            using other = TFixedBlockAllocator<OtherValueType,SizeValue>;
        };

        /// @details        A structure that enables an allocator for objects of one type
        ///                 to allocate storage for objects of an other type.
        /// @tparam         OtherValueType  value type of the other fixed block allocator.
        /// @tparam         OtherSizeValue  size value of the other fixed block allocator.
        template <class OtherValueType, int32_t OtherSizeValue>
        struct rebind2
        {
            using other = TFixedBlockAllocator<OtherValueType,OtherSizeValue>;
        };

    public:
        // c'tors

        /// @dspec{323}     The SW component "vfc" shall create a new empty Fixed block
        ///                 allocator instance
        /// @dsphinx{TFixedBlockAllocator - default constructor, FUNC_SW_VFC_FIXED_BLOCK_ALLOCATOR_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_BLOCK_ALLOCATOR}
        /// @details        Default c'tor, reserves memblock with the given size and brk
        ///                 pointer at the begin
        /// @note           The reserved memblock is not initialized (for performance reasons)
        TFixedBlockAllocator(void);

        TFixedBlockAllocator (const TFixedBlockAllocator&) = delete;

        template <class OtherValueType, int32_t OtherSizeValue>
        explicit TFixedBlockAllocator (const TFixedBlockAllocator<OtherValueType, OtherSizeValue>&) = delete;

        TFixedBlockAllocator& operator=(const TFixedBlockAllocator&) = delete;

        ~TFixedBlockAllocator(void) = default;

        //----------------------------
        // allocation/deallocation
        //----------------------------

        /// @dspec{324}     The SW component "vfc" shall allocate memory for a given number of items
        ///                 of a given type from a given Fixed block allocator instance and return a
        ///                 pointer to this memory.
        /// @dsphinx{TFixedBlockAllocator - allocate(), FUNC_SW_VFC_FIXED_BLOCK_ALLOCATOR_ALLOCATE, closed, REQ_SW_VFC_FIXED_BLOCK_ALLOCATOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        Allocates a block of memory large enough to store at least some specified
        ///                 number of elements.
        /// @param[in]      f_count  number of value type instances for which memory is to be allocated.
        /// @return         pointer to allocated memory block or 0, if allocation failed
        /// @pre            `f_count` must not be negative
        pointer allocate (size_type f_count);

        /// @dspec{324}     The SW component "vfc" shall allocate memory for a given number of items of
        ///                 a given type from a given Fixed block allocator instance and return a
        ///                 pointer to this memory.
        /// @dsphinx{TFixedBlockAllocator - allocate(), FUNC_SW_VFC_FIXED_BLOCK_ALLOCATOR_ALLOCATE_WITH_NULLPTR, closed, REQ_SW_VFC_FIXED_BLOCK_ALLOCATOR}
        /// @details        Allocates a block of memory large enough to store at least some specified
        ///                 number of elements.
        ///                 The second argument is used as an hint for the underlying implementation.
        /// @param[in]      f_count  number of value type instances for which memory is to be allocated.
        /// @param[in]      -  unused parameter.
        /// @return         pointer to allocated memory block or 0, if allocation failed
        /// @pre            `f_count` must not be negative
        pointer allocate (size_type f_count, const void*);

        /// @dspec{328}     The SW component "vfc" shall release a given number of items from the given
        ///                 Fixed block allocator instance starting from a given address where the
        ///                 deallocated items must be the items that have been allocated most recently.
        /// @dsphinx{TFixedBlockAllocator - deallocate(), FUNC_SW_VFC_FIXED_BLOCK_ALLOCATOR_DEALLOCATE, closed, REQ_SW_VFC_FIXED_BLOCK_ALLOCATOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        Frees a specified number of value type instances from storage beginning at a
        ///                 specified position up to the end of the allocated storage.
        /// @param[in]      f_ptr  a pointer to the first value type instance to be deallocated from storage.
        /// @param[in]      f_count  the number of value type instances to be deallocated from storage. Needs
        ///                 to be the number of elements up to the end of the allocated storage.
        /// @pre            `f_ptr` must not be outside the reserved memory area
        /// @pre            `f_count` must not be negative
        /// @pre            `f_ptr` and `f_count` must fit to the latest allocated memory block
        void deallocate (pointer const f_ptr, size_type f_count);

        //----------------------------
        // utilities
        //----------------------------

        /// @dsphinx{TFixedBlockAllocator - num_free_items(), FUNC_SW_VFC_FIXED_BLOCK_ALLOCATOR_NUM_FREE_ITEMS, closed, REQ_SW_VFC_FIXED_BLOCK_ALLOCATOR}
        /// @details        Additional function also needed for testing issues. Calculates maximal number
        ///                 of currently not allocated memory items.
        ///                 Can be passed to the function allocate().
        /// @return         maximal number of currently not allocated memory items.
        size_type num_free_items (void) const;

    private:
        using storage_type = TAlignedTypeStorage<ValueType, SizeValue>;

    private:
        //----------------------------
        // convenience methods
        //----------------------------

        pointer         begin   (void);
        const_pointer   begin   (void)  const;
        pointer         end     (void);
        const_pointer   end     (void)  const;

    private:
        storage_type    m_memblock;
        pointer         m_brk;

        /// @tparam TType value type
        template<class TType>
        friend class ::vfc_unit_test::vfc_fixedblock_allocator; // PRQA S 2107 # Technical debt L2 id=00c155634447a4574f95-c19706a2c4a54b53
    };

    /// @dspec{325}     The SW component "vfc" shall compare two given Fixed block allocator
    ///                 instances and return the boolean value "true" if they point to the
    ///                 same memory otherwise it shall return the boolean value "false".
    /// @dsphinx{TFixedBlockAllocator - equality operator: equal to, FUNC_SW_VFC_FIXED_BLOCK_ALLOCATOR_EQUAL_OPERATOR, closed, REQ_SW_VFC_FIXED_BLOCK_ALLOCATOR}
    /// @details        Test for allocator equality. @sa     TFixedBlockAllocator
    /// @tparam         Value1Type  value type of the lhs fixed block allocator.
    /// @tparam         Size1Value  size value of the lhs fixed block allocator.
    /// @tparam         Value2Type  value type of the rhs fixed block allocator.
    /// @tparam         Size2Value  size value of the rhs fixed block allocator.
    /// @param          f_alloc1  The object of the type TFixedMemPoolAllocator<> to be compared.
    /// @param          f_alloc2  The object of the type TFixedMemPoolAllocator<> to be compared.
    /// @return         `true`   if lhs and rhs are equal,
    ///                 `false`  if they are not equal
    template<class Value1Type, int32_t Size1Value,
             class Value2Type, int32_t Size2Value>
    inline
    bool operator== (const TFixedBlockAllocator<Value1Type, Size1Value>& f_alloc1,
                     const TFixedBlockAllocator<Value2Type, Size2Value>& f_alloc2)
    {
        // allocators are equal if and only if they are the identical object
        // we have to cast to void* because it is possible that
        // we are comparing allocators of different types
        return (static_cast<const void*>(&f_alloc1) == static_cast<const void*>(&f_alloc2));
    }

    /// @dspec{1661}    The SW component "vfc" shall compare two given Fixed block allocator
    ///                 instances and return the boolean value "true" if they DO NOT point to
    ///                 the same memory otherwise it shall return the boolean value "false".
    /// @dsphinx{TFixedBlockAllocator - equality operator: not equal to, FUNC_SW_VFC_FIXED_BLOCK_ALLOCATOR_NOT_EQUAL_OPERATOR, closed, REQ_SW_VFC_FIXED_BLOCK_ALLOCATOR}
    /// @details        Test for allocator inequality (always false). @sa     TFixedBlockAllocator
    /// @tparam         Value1Type  value type of the lhs fixed block allocator.
    /// @tparam         Size1Value  size value of the lhs fixed block allocator.
    /// @tparam         Value2Type  value type of the rhs fixed block allocator.
    /// @tparam         Size2Value  size value of the rhs fixed block allocator.
    /// @param          f_alloc1  The object of the type TFixedMemPoolAllocator<> to be compared.
    /// @param          f_alloc2  The object of the type TFixedMemPoolAllocator<> to be compared.
    /// @return         `true`  if lhs and rhs are not equal,
    ///                 `false`  if they are equal
    template<class Value1Type, int32_t Size1Value,
             class Value2Type, int32_t Size2Value>
    inline
    bool operator!= (const TFixedBlockAllocator<Value1Type, Size1Value>& f_alloc1,
                     const TFixedBlockAllocator<Value2Type, Size2Value>& f_alloc2)
    {
        // just negate equality
        return !(f_alloc1 == f_alloc2);
    }
}   // namespace vfc closed

#include "vfc/memory/vfc_fixedblock_allocator.inl"


#endif //VFC_FIXEDBLOCK_ALLOCATOR_HPP_INCLUDED
