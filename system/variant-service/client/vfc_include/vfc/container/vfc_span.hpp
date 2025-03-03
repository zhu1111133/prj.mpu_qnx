/// @copyright Copyright (C) 2017-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief TSpan - non-owning view class to contiguous instances

#ifndef RB_VFC_SPAN_HPP_INCLUDED
#define RB_VFC_SPAN_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"                //for vfc::int32_t
#include "vfc/core/vfc_metaprog.hpp"             //for TAddConst
#include "vfc/core/vfc_static_assert.hpp"        //for VFC_STATIC_ASSERT
#include "vfc/core/vfc_checked_iterator.hpp"     //checkable_iterator
#include "vfc/core/vfc_iterator.hpp"             //reverse_iterator
#include "vfc/container/vfc_carray.hpp"          //for TCArray
#include "vfc/container/vfc_fixedvector.hpp"     //for TFixedVector

namespace vfc
{
    //=============================================================================
    /// @class TSpan
    /// @brief TSpan provides a view to 0 to n instances that live in contiguous memory.
    /// It is useful as an interface class because it does not introduce a non-type
    /// template parameter and can therefore work with different statically sized
    /// containers including TCArray, TFixedVector and plain C pointers.
    ///
    /// @par Description:
    ///   A template class representing a with to typed object instances in memory.
    /// @tparam ValueType       DataType to be accessed (not stored!)
    /// @author                 hrp2lr
    /// @ingroup                vfc_group_containers
    //=============================================================================
    template<typename ValueType>
    class TSpan
    {
    private:
        /// Typedef to avoid macro issues in deprecation macro
        template<typename SizeTypeParam>
        using enableReturnSpanWhenUnsigned = vfc::enable_if_t<vfc::TIsUnsignedArithmetic<SizeTypeParam>::value, TSpan>;

    public:
        /// A type that represent the data type accessed by a TSpan
        using value_type = ValueType;

        /// A type that provides a iterator for TSpan which is used for traversing
        /// the items.
        using iterator = intern::checkable_iterator<ValueType*, TSpan>;

        /// A type that provides a const iterator for TSpan which is used for traversing
        /// the items.
        using const_iterator = intern::checkable_iterator<const ValueType*, TSpan>;

        /// A type that provides a iterator for TSpan which is used for traversing
        /// the items.
        using reverse_iterator = vfc::reverse_iterator<iterator>;

        /// A type that provides a const iterator for TSpan which is used for traversing
        /// the items.
        using const_reverse_iterator = vfc::reverse_iterator<const_iterator>;

        /// A type that provides a reference to a item stored in a TSpan for reading
        /// and performing operations.
        using reference = value_type&;

        /// A type that provides a reference to a const item stored in a TSpan for
        /// reading and performing const operations.
        using const_reference = const value_type&;

        /// A type that counts the number of items in a TSpan.
        using size_type = vfc::int32_t;

        //======================================================
        // constructors
        //======================================================
        /// Default constructor, takes no arguments, construct empty span
        /// @dspec{301}     The SW component "vfc" shall create a new empty Span instance.
        /// @dsphinx{TSpan - default constructor, FUNC_SW_VFC_SPAN_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_SPAN}
        TSpan();

        /// constructor method from a pointer and a size.
        /// Not implemented as constructor and given an ugly name to make reviews
        /// easier.
        /// @dspec{306}     The SW component "vfc" shall be able to initialize and return a new
        ///                 Span instance from a given pointer to an item and a given size number.
        /// @dsphinx{TSpan - from_pointer_and_size(), FUNC_SW_VFC_SPAN_FROM_POINTER_AND_SIZE, closed, REQ_SW_VFC_SPAN, REQ_SW_VFC_SECURITY_TESTS}
        /// @param f_begin_p  pointer to the begin of the view
        /// @param f_size     size of view in number of items, not bytes
        /// @return TSpan instance representing a view to the given range
        /// @pre If f_size must be non-negative
        /// @pre If f_begin_p is a nullptr then f_size must be 0
        static auto from_pointer_and_size(ValueType* f_begin_p, size_type f_size) -> TSpan;

        /// Deprecated overload for unsigned types to avoid conversion ambiguities.
        /// @dspecref{306}
        /// @dsphinx{TSpan - from_pointer_and_size(), FUNC_SW_VFC_SPAN_FROM_POINTER_AND_UNSIGNED_SIZE, closed, REQ_SW_VFC_SPAN, REQ_SW_VFC_SECURITY_TESTS}
        /// @param f_begin_p  pointer to the begin of the view
        /// @param f_size     size of view in number of items, not bytes
        /// @tparam SizeTypeParam  Unsigned arithmetic type
        /// @return TSpan instance representing a view to the given range
        /// @pre If f_begin_p is a nullptr then f_size must be 0
        template<typename SizeTypeParam>
        VFC_ATR_DEPRECATED2(static auto from_pointer_and_size(ValueType* f_begin_p, SizeTypeParam f_size) -> enableReturnSpanWhenUnsigned<SizeTypeParam> \
        , "This function call is deprecated. Please use the new API now that doesn't use std::size_t anymore. Only vfc::TSpan<ValueType>::size_type is allowed.");

        //---------------------------------------------------------------------
        /// Returns a span to the same data treated as const
        ///
        /// @dspec{1742}     The SW component "vfc" shall return a Span instance to the same
        ///                  data as a given Span instance where the resulting Span will only
        ///                  provide read-only access to the data.
        /// @dsphinx{TSpan - as_const(), FUNC_SW_VFC_SPAN_AS_CONST, closed, REQ_SW_VFC_SPAN}
        /// @return returns new TSpan instance to same const data
        //---------------------------------------------------------------------
        TSpan<typename TAddConst<ValueType>::type> as_const() const;

        //---------------------------------------------------------------------
        /// Returns a subspan to the as subset of the same data
        ///
        /// @dspec{4041}     The SW component "vfc" shall return a Span instance to a subset,
        ///                  defined by a given offset and given length,
        ///                  of the same data as the given Span instance.
        /// @dsphinx{TSpan - subspan(), FUNC_SW_VFC_SPAN_SUBSPAN, closed, REQ_SW_VFC_SPAN}
        /// @return returns new TSpan instance to subset of data
        //---------------------------------------------------------------------
        TSpan subspan(size_type f_offset, size_type f_count);

        //---------------------------------------------------------------------
        /// Returns a const subspan to the as subset of the same data
        ///
        /// @dspecref{4041}
        /// @dsphinx{TSpan - subspan(), FUNC_SW_VFC_SPAN_SUBSPAN_CONST, closed, REQ_SW_VFC_SPAN}
        /// @return returns new TSpan instance to subset of data
        //---------------------------------------------------------------------
        TSpan<typename TAddConst<ValueType>::type> subspan(size_type f_offset, size_type f_count) const;

        //---------------------------------------------------------------------
        /// Returns iterator to the first stored item.
        /// Attention: If the TSpan is empty this will be the same as end() and
        /// may not be dereferenced.
        ///
        /// @dspec{310}     The SW component "vfc" shall return an iterator to the first
        ///                 item of the given Span instance.
        /// @dsphinx{TSpan - begin(), FUNC_SW_VFC_SPAN_BEGIN, closed, REQ_SW_VFC_SPAN}
        /// @return returns iterator to first stored item
        //---------------------------------------------------------------------
        iterator begin();

        //---------------------------------------------------------------------
        /// Returns const_iterator to the first stored item.
        /// Attention: If the TSpan is empty this will be the same as end() and
        /// may not be dereferenced.
        ///
        /// @dspecref{310}
        /// @return returns const iterator to first stored item
        //---------------------------------------------------------------------
        const_iterator begin() const;

        //---------------------------------------------------------------------
        /// Returns const_iterator to the first stored item.
        /// Attention: If the TSpan is empty this will be the same as cend() and
        /// may not be dereferenced.
        ///
        /// @dspecref{310}
        /// @dsphinx{TSpan - cbegin(), FUNC_SW_VFC_SPAN_CBEGIN, closed, REQ_SW_VFC_SPAN}
        /// @return returns const iterator to first stored item
        //---------------------------------------------------------------------
        const_iterator cbegin() const;

        //---------------------------------------------------------------------
        /// Returns iterator pointing after the last stored item.
        /// Attention: This iterator must never be dereferenced.
        ///
        /// @dspec{311}     The SW component "vfc" shall return an iterator after the last
        ///                 item of the given Span instance.
        /// @dsphinx{TSpan - end(), FUNC_SW_VFC_SPAN_END, closed, REQ_SW_VFC_SPAN}
        /// @return returns iterator marking the end of this container
        //---------------------------------------------------------------------
        iterator end();

        //---------------------------------------------------------------------
        /// Returns const_iterator pointing after the last stored item.
        /// Attention: This iterator must never be dereferenced.
        ///
        /// @dspecref{311}
        /// @return returns const_iterator marking the end of this container
        //---------------------------------------------------------------------
        const_iterator end() const;

        //---------------------------------------------------------------------
        /// Returns const_iterator pointing after the last stored item.
        /// Attention: This iterator must never be dereferenced.
        ///
        /// @dspecref{311}
        /// @dsphinx{TSpan - cend(), FUNC_SW_VFC_SPAN_CEND, closed, REQ_SW_VFC_SPAN}
        /// @return returns const_iterator marking the end of this container
        //---------------------------------------------------------------------
        const_iterator cend() const;

        //---------------------------------------------------------------------
        /// Returns reverse_iterator pointing to the last item in the view.
        /// Attention: If the TSpan is empty this will be the same as rend() and
        /// may not be dereferenced.
        ///
        /// @dspec{312}     The SW component "vfc" shall return an reverse iterator to the
        ///                 last item of the given Span instance.
        /// @dsphinx{TSpan - rbegin(), FUNC_SW_VFC_SPAN_RBEGIN, closed, REQ_SW_VFC_SPAN}
        /// @return returns reverse_iterator to the last item of this container
        //---------------------------------------------------------------------
        reverse_iterator rbegin();

        //---------------------------------------------------------------------
        /// Returns const_reverse_iterator pointing to the last item in the view.
        /// Attention: If the TSpan is empty this will be the same as rend() and
        /// may not be dereferenced.
        ///
        /// @dspecref{312}
        /// @return returns const_reverse_iterator to the last item of this container
        //---------------------------------------------------------------------
        const_reverse_iterator rbegin() const;

        //---------------------------------------------------------------------
        /// Returns const_reverse_iterator pointing to the last item in the view.
        /// Attention: If the TSpan is empty this will be the same as crend() and
        /// may not be dereferenced.
        ///
        /// @dspecref{312}
        /// @dsphinx{TSpan - crbegin(), FUNC_SW_VFC_SPAN_CRBEGIN, closed, REQ_SW_VFC_SPAN}
        /// @return returns const_reverse_iterator to the last item of this container
        //---------------------------------------------------------------------
        const_reverse_iterator crbegin() const;

        //---------------------------------------------------------------------
        /// Returns reverse_iterator pointing after the first item in the view.
        /// Attention: This iterator must never be dereferenced.
        /// @dspec{313}     The SW component "vfc" shall return an reverse iterator to the
        ///                 position before the first item of the given Span instance.
        /// @dsphinx{TSpan - rend(), FUNC_SW_VFC_SPAN_REND, closed, REQ_SW_VFC_SPAN}
        /// @return returns reverse_iterator marking the end of this container in reverse order
        //---------------------------------------------------------------------
        reverse_iterator rend();

        //---------------------------------------------------------------------
        /// Returns const_reverse_iterator pointing after the first item in the
        /// view.
        /// Attention: This iterator must never be dereferenced.
        /// @dspecref{313}
        /// @return returns const_reverse_iterator marking the end of this container in reverse order
        //---------------------------------------------------------------------
        const_reverse_iterator rend() const;

        //---------------------------------------------------------------------
        /// Returns const_reverse_iterator pointing after the first item in the
        /// view.
        /// Attention: This iterator must never be dereferenced.
        /// @dspecref{313}
        /// @dsphinx{TSpan - crend(), FUNC_SW_VFC_SPAN_CREND, closed, REQ_SW_VFC_SPAN}
        /// @return returns const_reverse_iterator marking the end of this container in reverse order
        //---------------------------------------------------------------------
        const_reverse_iterator crend() const;

        //---------------------------------------------------------------------
        /// Returns a reference to the item at position f_pos in TSpan.
        /// It is not legal to call this operator when the TSpan is empty.
        /// @dspec{309}     The SW component "vfc" shall return a reference to an item at a given
        ///                 index of a given Span instance.
        /// @dsphinx{TSpan - subscript operator, FUNC_SW_VFC_SPAN_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_SPAN, REQ_SW_VFC_SECURITY_TESTS}
        /// \pre
        ///   0 <= f_pos and f_pos < size()
        /// @param f_pos    position number of item
        /// @return returns reference to item at specified position
        //---------------------------------------------------------------------
        template<typename IndexType>
        reference operator[](IndexType f_pos);

        //---------------------------------------------------------------------
        /// Returns a const reference to the item at position f_pos in TSpan.
        /// It is not legal to call this operator when the TSpan is empty.
        /// @dspecref{309}
        /// \pre
        ///   0 <= f_pos and f_pos < size()
        /// @param f_pos    position number of item
        /// @return returns const reference to item at specified position
        //---------------------------------------------------------------------
        template<typename IndexType>
        const_reference operator[](IndexType f_pos) const;

        //---------------------------------------------------------------------
        /// Returns the number of items the array can hold
        /// @dspec{303}     The SW component "vfc" shall return the current size of the
        ///                 given Span instance.
        /// @dsphinx{TSpan - size(), FUNC_SW_VFC_SPAN_SIZE, closed, REQ_SW_VFC_SPAN}
        /// @return returns size of array in items, not bytes
        //---------------------------------------------------------------------
        size_type size() const;

        //---------------------------------------------------------------------
        /// Checks whether the span is empty.
        /// @dspec{302}     The SW component "vfc" shall return the boolean value "true" if
        ///                 the given Span instance is empty otherwise it shall return the boolean
        ///                 value "false".
        /// @dsphinx{TSpan - empty(), FUNC_SW_VFC_SPAN_EMPTY, closed, REQ_SW_VFC_SPAN}
        /// @return returns true iff no items are in this view
        //---------------------------------------------------------------------
        bool empty() const;

    private:
        /// private constructor from pointers
        TSpan(ValueType* f_begin_p, ValueType* f_end_p);

        /// Points to the first valid element in the span.
        ValueType* m_begin_p; ///< start of view

        /// Attention: Points after the last valid element in the span.
        ValueType* m_end_p;   ///<  end of view
    };

    /// conversion methods

    /// Construct TSpan from c-array instance.
    /// The ownership of the data remains with the c-array instance.
    /// @dspec{4023}    The SW component "vfc" shall be able to initialize a new Span instance
    ///                 from a given c-array instance.
    /// @dsphinx{TSpan - as_span(), FUNC_SW_VFC_SPAN_CARRAY_AS_SPAN, closed, REQ_SW_VFC_SPAN}
    /// @tparam ValueType       DataType to be accessed
    /// @tparam CapacityValue   Capacity of c-array
    /// @param f_carray         array owning the data items
    /// @return                 span representing the whole c-array range
    template<typename ValueType, vfc::int32_t CapacityValue>
    TSpan<ValueType> as_span(ValueType (&f_carray)[CapacityValue]);

    /// Construct TSpan from a const c-array instance.
    /// The ownership of the data remains with the c-array instance.
    /// @dspecref{4023}
    /// @dsphinx{TSpan - as_span(), FUNC_SW_VFC_SPAN_CARRAY_AS_SPAN_CONST, closed, REQ_SW_VFC_SPAN}
    /// @tparam ValueType       DataType to be accessed
    /// @tparam CapacityValue   Capacity of c-array
    /// @param f_carray         array owning the data items
    /// @return                 span representing the whole c-array range
    template<typename ValueType, vfc::int32_t CapacityValue>
    TSpan<const ValueType> as_span(const ValueType (&f_carray)[CapacityValue]);

    /// Construct TSpan from TCArray instance.
    /// The ownership of the data remains with the TCArray instance.
    /// @dspec{307}     The SW component "vfc" shall be able to initialize a new Span instance
    ///                 from a given TCArray instance.
    /// @dsphinx{TSpan - as_span(), FUNC_SW_VFC_SPAN_ARRAY_AS_SPAN, closed, REQ_SW_VFC_SPAN}
    /// @tparam ValueType       DataType to be accessed
    /// @tparam CapacityValue   Capacity of TCArray
    /// @param f_carray         array owning the data items
    /// @return                 span representing the whole TCArray range
    template<typename ValueType, vfc::int32_t CapacityValue>
    TSpan<ValueType> as_span(vfc::TCArray<ValueType,CapacityValue>& f_carray);

    /// Construct a const TSpan from a const TCArray instance.
    /// The ownership of the data remains with the TCArray instance.
    /// @dspecref{307}
    /// @tparam ValueType       DataType to be accessed
    /// @tparam CapacityValue   Capacity of TCArray
    /// @param f_carray         array owning the data items
    /// @return                 const span representing the whole TCArray range
    template<typename ValueType, vfc::int32_t CapacityValue>
    TSpan<const ValueType> as_span(const vfc::TCArray<ValueType,CapacityValue>& f_carray);

    /// Construct TSpan from TFixedVector instance, taking dynamic size.
    /// This will construct a span that views the current size of the
    /// vector.
    /// Attention: Size changes of the vector after the creation of the
    ///  span will not be reflected in the size of the span.
    ///  If the size of the vector is reduced, the span will point to
    ///  invalid (e.g. erased or cleared memory)
    /// @dspec{308}     The SW component "vfc" shall be able to initialize a new Span instance
    ///                 from a given FixedVector instance.
    /// @dsphinx{TSpan - as_span(), FUNC_SW_VFC_SPAN_FIXED_VECTOR_AS_SPAN, closed, REQ_SW_VFC_SPAN}
    /// @tparam ValueType       DataType to be accessed
    /// @tparam CapacityValue   Capacity of TFixedVector
    /// @tparam AllocatorType   Allocator type used by TFixedVector
    /// @param f_fixedVector    TFixedVector owning the data items
    /// @return                 span representing the currently allocated item of the vector
    template<typename ValueType, vfc::int32_t CapacityValue, class AllocatorType>
    TSpan<ValueType> as_span(vfc::TFixedVector<ValueType,CapacityValue,AllocatorType>& f_fixedVector);

    /// Construct const TSpan from const TFixedVector instance, taking dynamic size.
    /// This will construct a const TSpan that views the current size of the
    /// vector.
    /// Attention: Size changes of the vector after the creation of the
    ///  span will not be reflected in the size of the span.
    ///  If the size of the vector is reduced, the span will point to
    ///  invalid (e.g. erased or cleared memory)
    /// @dspecref{308}
    /// @tparam ValueType       DataType to be accessed
    /// @tparam CapacityValue   Capacity of TFixedVector
    /// @tparam AllocatorType   Allocator type used by TFixedVector
    /// @param f_fixedVector    TFixedVector owning the data items
    /// @return                 const span representing the currently allocated item of the vector
    template<typename ValueType, vfc::int32_t CapacityValue, class AllocatorType>
    TSpan<const ValueType> as_span(const vfc::TFixedVector<ValueType,CapacityValue,AllocatorType>& f_fixedVector);

    namespace intern
    {
        /// As TSpan is a "view" container we can not require the container to be
        /// the same. But we can require that the ranges overlap.
        /// This special handling for views is implemented in this specialization.
        template<typename IterType1, typename IterType2, typename ValueType1, typename ValueType2>
        struct TContainerCheck<intern::TCheckedIterator<IterType1,TSpan<ValueType1>>,
                               intern::TCheckedIterator<IterType2,TSpan<ValueType2>>>;
    }

}

#include "vfc/container/vfc_span.inl"

#endif // RB_VFC_SPAN_HPP_INCLUDED
