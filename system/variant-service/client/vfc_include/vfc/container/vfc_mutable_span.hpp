/// @copyright Copyright (C) 2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief TMutableSpan - non-owning view class to contiguous instances

#ifndef RB_VFC_MUTABLE_SPAN_HPP_INCLUDED
#define RB_VFC_MUTABLE_SPAN_HPP_INCLUDED

// core includes
#include "vfc/core/vfc_checked_iterator.hpp" // for checkable_iterator, TCheckedIterator
#include "vfc/core/vfc_iterator.hpp"         // for reverse_iterator
#include "vfc/core/vfc_metaprog.hpp"         // for enable_if_t, TAddConst
#include "vfc/core/vfc_type_traits.hpp"      // for TIsUnsignedArithmetic
#include "vfc/core/vfc_types.hpp"            // for vfc::int32_t

// container includes
#include "vfc/container/vfc_carray.hpp"      // for TCArray
#include "vfc/container/vfc_fixedvector.hpp" // for TFixedVector

namespace vfc
{
//=============================================================================
/// @class TMutableSpan
/// @brief TMutableSpan provides a view to 0 to n instances that live in contiguous memory.
/// It is useful as an interface class because it does not introduce a non-type
/// template parameter and can therefore work with different statically sized
/// containers including TCArray, TFixedVector and plain C pointers.
/// @note Attention: Only use TMutableSpan in exceptions and use TSpan instead because TMutableSpan
/// can lead to unsafe behaviour as it will not propagate const correctness. TMutableSpan should only
/// be used for some low-level use cases in which the classic multi-level constness of C pointer semantics
/// is more appropriate. The main feature would be that even const references to this class can yield
/// non-const references to the underlying data.
///
/// @par Description:
///   A template class representing a with to typed object instances in memory.
/// @tparam ValueType       DataType to be accessed (not stored!)
/// @author                 hrp2lr
/// @ingroup                vfc_group_containers
//=============================================================================
// qacpp-2113-R1: Shallow copy on pointer members intended. Resources are not owned.
template <typename ValueType>
class TMutableSpan // PRQA S 2113 # R1
{
  private:
    /// Typedef to avoid macro issues in deprecation macro
    template <typename SizeTypeParam>
    using enableReturnSpanWhenUnsigned =
        vfc::enable_if_t<vfc::TIsUnsignedArithmetic<SizeTypeParam>::value, TMutableSpan>;

  public:
    /// A type that represent the data type accessed by a TMutableSpan
    using value_type = ValueType;

    /// A type that provides a iterator for TMutableSpan which is used for traversing
    /// the items.
    using iterator = intern::checkable_iterator<ValueType*, TMutableSpan>;

    /// A type that provides a const iterator for TMutableSpan which is used for traversing
    /// the items.
    using const_iterator = intern::checkable_iterator<const ValueType*, TMutableSpan>;

    /// A type that provides a iterator for TMutableSpan which is used for traversing
    /// the items.
    using reverse_iterator = vfc::reverse_iterator<iterator>;

    /// A type that provides a const iterator for TMutableSpan which is used for traversing
    /// the items.
    using const_reverse_iterator = vfc::reverse_iterator<const_iterator>;

    /// A type that provides a reference to a item stored in a TMutableSpan for reading
    /// and performing operations.
    using reference = value_type&;

    /// A type that provides a reference to a const item stored in a TMutableSpan for
    /// reading and performing const operations.
    using const_reference = const value_type&;

    /// A type that counts the number of items in a TMutableSpan.
    using size_type = vfc::int32_t;

    //---------------------------------------------------------------------
    /// Default constructor, takes no arguments, construct empty span
    /// @dspecref{301}
    /// @dsphinx{TMutableSpan - default constructor, FUNC_SW_VFC_MUTABLE_SPAN_DEFAULT_CONSTRUCTOR, closed,
    /// REQ_SW_VFC_SPAN}
    //---------------------------------------------------------------------
    TMutableSpan();

    //---------------------------------------------------------------------
    /// constructor method from a pointer and a size.
    /// Not implemented as constructor and given an ugly name to make reviews
    /// easier.
    /// @dspecref{306}
    /// @dsphinx{TMutableSpan - from_pointer_and_size(), FUNC_SW_VFC_MUTABLE_SPAN_FROM_POINTER_AND_SIZE, closed,
    /// REQ_SW_VFC_SPAN, REQ_SW_VFC_SECURITY_TESTS}
    /// @param f_begin_p  pointer to the begin of the view
    /// @param f_size     size of view in number of items, not bytes
    /// @return TMutableSpan instance representing a view to the given range
    /// @pre If f_size must be non-negative
    /// @pre If f_begin_p is a nullptr then f_size must be 0
    //---------------------------------------------------------------------
    static auto from_pointer_and_size(ValueType* f_begin_p, size_type f_size) -> TMutableSpan;

    //---------------------------------------------------------------------
    /// Deprecated overload for unsigned types to avoid conversion ambiguities.
    /// @dspecref{306}
    /// @dsphinx{TMutableSpan - from_pointer_and_size(), FUNC_SW_VFC_MUTABLE_SPAN_FROM_POINTER_AND_UNSIGNED_SIZE,
    /// closed, REQ_SW_VFC_SPAN, REQ_SW_VFC_SECURITY_TESTS}
    /// @param f_begin_p  pointer to the begin of the view
    /// @param f_size     size of view in number of items, not bytes
    /// @tparam SizeTypeParam  Unsigned arithmetic type
    /// @return TMutableSpan instance representing a view to the given range
    /// @pre If f_begin_p is a nullptr then f_size must be 0
    //---------------------------------------------------------------------
    template <typename SizeTypeParam>
    VFC_ATR_DEPRECATED2(static auto from_pointer_and_size(ValueType* f_begin_p, SizeTypeParam f_size)
                            ->enableReturnSpanWhenUnsigned<SizeTypeParam>,
                        "This function call is deprecated. Please use the new API now that doesn't use std::size_t "
                        "anymore. Only vfc::TMutableSpan<ValueType>::size_type is allowed.");

    //---------------------------------------------------------------------
    /// Returns a span to the same data treated as const
    /// @dspecref{1742}
    /// @dsphinx{TMutableSpan - as_const(), FUNC_SW_VFC_MUTABLE_SPAN_AS_CONST, closed, REQ_SW_VFC_SPAN}
    /// @return returns new TMutableSpan instance to same const data
    //---------------------------------------------------------------------
    TMutableSpan<typename TAddConst<ValueType>::type> as_const() const;

    //---------------------------------------------------------------------
    /// Returns a subspan to the as subset of the same data
    /// @dspec{4041}
    /// @dsphinx{TMutableSpan - subspan(), FUNC_SW_VFC_MUTABLE_SPAN_SUBSPAN, closed, REQ_SW_VFC_SPAN}
    /// @return returns new TMutableSpan instance to subset of data
    //---------------------------------------------------------------------
    TMutableSpan subspan(size_type f_offset, size_type f_count);

    //---------------------------------------------------------------------
    /// Returns a const subspan to the as subset of the same data
    /// @dspecref{4041}
    /// @dsphinx{TMutableSpan - subspan(), FUNC_SW_VFC_MUTABLE_SPAN_SUBSPAN_CONST, closed, REQ_SW_VFC_SPAN}
    /// @return returns new TMutableSpan instance to subset of data
    //---------------------------------------------------------------------
    TMutableSpan<typename TAddConst<ValueType>::type> subspan(size_type f_offset, size_type f_count) const;

    //---------------------------------------------------------------------
    /// Returns iterator to the first stored item.
    /// Attention: If the TMutableSpan is empty this will be the same as end() and
    /// may not be dereferenced.
    /// @dspecref{310}
    /// @dsphinx{TMutableSpan - begin(), FUNC_SW_VFC_MUTABLE_SPAN_BEGIN, closed, REQ_SW_VFC_SPAN}
    /// @return returns iterator to first stored item
    //---------------------------------------------------------------------
    iterator begin();

    //---------------------------------------------------------------------
    /// Returns const_iterator to the first stored item.
    /// Attention: If the TMutableSpan is empty this will be the same as end() and
    /// may not be dereferenced.
    /// @dspecref{310}
    /// @return returns const iterator to first stored item
    //---------------------------------------------------------------------
    const_iterator begin() const;

    //---------------------------------------------------------------------
    /// Returns const_iterator to the first stored item.
    /// Attention: If the TMutableSpan is empty this will be the same as cend() and
    /// may not be dereferenced.
    /// @dspecref{310}
    /// @dsphinx{TMutableSpan - cbegin(), FUNC_SW_VFC_MUTABLE_SPAN_CBEGIN, closed, REQ_SW_VFC_SPAN}
    /// @return returns const iterator to first stored item
    //---------------------------------------------------------------------
    const_iterator cbegin() const;

    //---------------------------------------------------------------------
    /// Returns iterator pointing after the last stored item.
    /// Attention: This iterator must never be dereferenced.
    /// @dspecref{311}
    /// @dsphinx{TMutableSpan - end(), FUNC_SW_VFC_MUTABLE_SPAN_END, closed, REQ_SW_VFC_SPAN}
    /// @return returns iterator marking the end of this container
    //---------------------------------------------------------------------
    iterator end();

    //---------------------------------------------------------------------
    /// Returns const_iterator pointing after the last stored item.
    /// Attention: This iterator must never be dereferenced.
    /// @dspecref{311}
    /// @return returns const_iterator marking the end of this container
    //---------------------------------------------------------------------
    const_iterator end() const;

    //---------------------------------------------------------------------
    /// Returns const_iterator pointing after the last stored item.
    /// Attention: This iterator must never be dereferenced.
    /// @dspecref{311}
    /// @dsphinx{TMutableSpan - cend(), FUNC_SW_VFC_MUTABLE_SPAN_CEND, closed, REQ_SW_VFC_SPAN}
    /// @return returns const_iterator marking the end of this container
    //---------------------------------------------------------------------
    const_iterator cend() const;

    //---------------------------------------------------------------------
    /// Returns reverse_iterator pointing to the last item in the view.
    /// Attention: If the TMutableSpan is empty this will be the same as rend() and
    /// may not be dereferenced.
    /// @dspecref{312}
    /// @dsphinx{TMutableSpan - rbegin(), FUNC_SW_VFC_MUTABLE_SPAN_RBEGIN, closed, REQ_SW_VFC_SPAN}
    /// @return returns reverse_iterator to the last item of this container
    //---------------------------------------------------------------------
    reverse_iterator rbegin();

    //---------------------------------------------------------------------
    /// Returns const_reverse_iterator pointing to the last item in the view.
    /// Attention: If the TMutableSpan is empty this will be the same as rend() and
    /// may not be dereferenced.
    /// @dspecref{312}
    /// @return returns const_reverse_iterator to the last item of this container
    //---------------------------------------------------------------------
    const_reverse_iterator rbegin() const;

    //---------------------------------------------------------------------
    /// Returns const_reverse_iterator pointing to the last item in the view.
    /// Attention: If the TMutableSpan is empty this will be the same as crend() and
    /// may not be dereferenced.
    /// @dspecref{312}
    /// @dsphinx{TMutableSpan - crbegin(), FUNC_SW_VFC_MUTABLE_SPAN_CRBEGIN, closed, REQ_SW_VFC_SPAN}
    /// @return returns const_reverse_iterator to the last item of this container
    //---------------------------------------------------------------------
    const_reverse_iterator crbegin() const;

    //---------------------------------------------------------------------
    /// Returns reverse_iterator pointing after the first item in the view.
    /// Attention: This iterator must never be dereferenced.
    /// @dspecref{313}
    /// @dsphinx{TMutableSpan - rend(), FUNC_SW_VFC_MUTABLE_SPAN_REND, closed, REQ_SW_VFC_SPAN}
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
    /// @dsphinx{TMutableSpan - crend(), FUNC_SW_VFC_MUTABLE_SPAN_CREND, closed, REQ_SW_VFC_SPAN}
    /// @return returns const_reverse_iterator marking the end of this container in reverse order
    //---------------------------------------------------------------------
    const_reverse_iterator crend() const;

    //---------------------------------------------------------------------
    /// Returns a reference to the item at position f_pos in TMutableSpan.
    /// It is not legal to call this operator when TMutableSpan is empty.
    /// A const mutable span with non-const elements yields non-const
    /// references to the underlying data.
    /// @dspecref{309}
    /// @dsphinx{TMutableSpan - subscript operator, FUNC_SW_VFC_MUTABLE_SPAN_SUBSCRIPT_OPERATOR, closed,
    /// REQ_SW_VFC_SPAN, REQ_SW_VFC_SECURITY_TESTS} \pre
    ///   0 <= f_pos and f_pos < size()
    /// @param f_pos    position number of item
    /// @return returns reference to item at specified position
    //---------------------------------------------------------------------
    // qacpp-2141-R2: Non-const-overload of operator doesn't
    // make sense by the design of the class.
    template <typename IndexType>
    reference operator[](IndexType f_pos) const; // PRQA S 2141 # R2

    //---------------------------------------------------------------------
    /// Returns the number of items the array can hold
    /// @dspecref{303}
    /// @dsphinx{TMutableSpan - size(), FUNC_SW_VFC_MUTABLE_SPAN_SIZE, closed, REQ_SW_VFC_SPAN}
    /// @return returns size of array in items, not bytes
    //---------------------------------------------------------------------
    size_type size() const;

    //---------------------------------------------------------------------
    /// Checks whether the span is empty.
    /// @dspecref{302}
    /// @dsphinx{TMutableSpan - empty(), FUNC_SW_VFC_MUTABLE_SPAN_EMPTY, closed, REQ_SW_VFC_SPAN}
    /// @return returns true iff no items are in this view
    //---------------------------------------------------------------------
    bool empty() const;

  private:
    /// private constructor from pointers
    TMutableSpan(ValueType* f_begin_p, ValueType* f_end_p);

    /// Points to the first valid element in the span.
    ValueType* m_begin_p; ///< start of view

    /// Attention: Points after the last valid element in the span.
    ValueType* m_end_p; ///<  end of view
};

/// conversion methods

/// Construct TMutableSpan from c-array instance.
/// The ownership of the data remains with the c-array instance.
/// @dspec{4023}    The SW component "vfc" shall be able to initialize a new Span instance
///                 from a given c-array instance.
/// @dsphinx{TMutableSpan - as_mutable_span(), FUNC_SW_VFC_MUTABLE_SPAN_CARRAY_AS_MUTABLE_SPAN, closed, REQ_SW_VFC_SPAN}
/// @tparam ValueType       DataType to be accessed
/// @tparam CapacityValue   Capacity of c-array
/// @param f_carray         array owning the data items
/// @return                 span representing the whole c-array range
template <typename ValueType, vfc::int32_t CapacityValue>
TMutableSpan<ValueType> as_mutable_span(ValueType (&f_carray)[CapacityValue]);

/// Construct TMutableSpan from a const c-array instance.
/// The ownership of the data remains with the c-array instance.
/// @dspecref{4023}
/// @dsphinx{TMutableSpan - as_mutable_span(), FUNC_SW_VFC_MUTABLE_SPAN_CARRAY_AS_MUTABLE_SPAN_CONST, closed,
/// REQ_SW_VFC_SPAN}
/// @tparam ValueType       DataType to be accessed
/// @tparam CapacityValue   Capacity of c-array
/// @param f_carray         array owning the data items
/// @return                 span representing the whole c-array range
template <typename ValueType, vfc::int32_t CapacityValue>
TMutableSpan<const ValueType> as_mutable_span(const ValueType (&f_carray)[CapacityValue]);

/// Construct TMutableSpan from TCArray instance.
/// The ownership of the data remains with the TCArray instance.
/// @dspec{307}     The SW component "vfc" shall be able to initialize a new Span instance
///                 from a given TCArray instance.
/// @dsphinx{TMutableSpan - as_mutable_span(), FUNC_SW_VFC_MUTABLE_SPAN_ARRAY_AS_MUTABLE_SPAN, closed, REQ_SW_VFC_SPAN}
/// @tparam ValueType       DataType to be accessed
/// @tparam CapacityValue   Capacity of TCArray
/// @param f_carray         array owning the data items
/// @return                 span representing the whole TCArray range
template <typename ValueType, vfc::int32_t CapacityValue>
TMutableSpan<ValueType> as_mutable_span(vfc::TCArray<ValueType, CapacityValue>& f_carray);

/// Construct a const TMutableSpan from a const TCArray instance.
/// The ownership of the data remains with the TCArray instance.
/// @dspecref{307}
/// @dsphinx{TMutableSpan - as_mutable_span(), FUNC_SW_VFC_MUTABLE_SPAN_ARRAY_AS_MUTABLE_SPAN_CONST, closed,
/// REQ_SW_VFC_SPAN}
/// @tparam ValueType       DataType to be accessed
/// @tparam CapacityValue   Capacity of TCArray
/// @param f_carray         array owning the data items
/// @return                 const span representing the whole TCArray range
template <typename ValueType, vfc::int32_t CapacityValue>
TMutableSpan<const ValueType> as_mutable_span(const vfc::TCArray<ValueType, CapacityValue>& f_carray);

/// Construct TMutableSpan from TFixedVector instance, taking dynamic size.
/// This will construct a span that views the current size of the
/// vector.
/// Attention: Size changes of the vector after the creation of the
///  span will not be reflected in the size of the span.
///  If the size of the vector is reduced, the span will point to
///  invalid (e.g. erased or cleared memory)
/// @dspec{308}     The SW component "vfc" shall be able to initialize a new Span instance
///                 from a given FixedVector instance.
/// @dsphinx{TMutableSpan - as_mutable_span(), FUNC_SW_VFC_MUTABLE_SPAN_FIXED_VECTOR_AS_MUTABLE_SPAN, closed,
/// REQ_SW_VFC_SPAN}
/// @tparam ValueType       DataType to be accessed
/// @tparam CapacityValue   Capacity of TFixedVector
/// @tparam AllocatorType   Allocator type used by TFixedVector
/// @param f_fixedVector    TFixedVector owning the data items
/// @return                 span representing the currently allocated item of the vector
template <typename ValueType, vfc::int32_t CapacityValue, class AllocatorType>
TMutableSpan<ValueType> as_mutable_span(vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>& f_fixedVector);

/// Construct const TMutableSpan from const TFixedVector instance, taking dynamic size.
/// This will construct a const TMutableSpan that views the current size of the
/// vector.
/// Attention: Size changes of the vector after the creation of the
///  span will not be reflected in the size of the span.
///  If the size of the vector is reduced, the span will point to
///  invalid (e.g. erased or cleared memory)
/// @dspecref{308}
/// @dsphinx{TMutableSpan - as_mutable_span(), FUNC_SW_VFC_MUTABLE_SPAN_FIXED_VECTOR_AS_MUTABLE_SPAN_CONST, closed,
/// REQ_SW_VFC_SPAN}
/// @tparam ValueType       DataType to be accessed
/// @tparam CapacityValue   Capacity of TFixedVector
/// @tparam AllocatorType   Allocator type used by TFixedVector
/// @param f_fixedVector    TFixedVector owning the data items
/// @return                 const span representing the currently allocated item of the vector
template <typename ValueType, vfc::int32_t CapacityValue, class AllocatorType>
TMutableSpan<const ValueType>
as_mutable_span(const vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>& f_fixedVector);

namespace intern
{
/// As TMutableSpan is a "view" container we can not require the container to be
/// the same. But we can require that the ranges overlap.
/// This special handling for views is implemented in this specialization.
template <typename IterType1, typename IterType2, typename ValueType1, typename ValueType2>
struct TContainerCheck<intern::TCheckedIterator<IterType1, TMutableSpan<ValueType1>>,
                       intern::TCheckedIterator<IterType2, TMutableSpan<ValueType2>>>;
} // namespace intern

} // namespace vfc

#include "vfc/container/vfc_mutable_span.inl"

#endif // RB_VFC_MUTABLE_SPAN_HPP_INCLUDED
