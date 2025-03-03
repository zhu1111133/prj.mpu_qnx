/// @copyright Copyright (C) 2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.

#ifndef RB_VFC_MUTABLE_SPAN_INL_INCLUDED
#define RB_VFC_MUTABLE_SPAN_INL_INCLUDED

// core includes
#include "vfc/core/vfc_assert.hpp" // for VFC_REQUIRE2
#include "vfc/core/vfc_math.hpp"   // for notNegative, isZero

template <typename ValueType>
inline vfc::TMutableSpan<ValueType>::TMutableSpan()
    : m_begin_p{nullptr}
    , m_end_p{nullptr}
{
    // intentionally left blank
}

template <typename ValueType>
inline auto vfc::TMutableSpan<ValueType>::from_pointer_and_size(ValueType* f_begin_p,
                                                                size_type f_size) -> vfc::TMutableSpan<ValueType>
{
    VFC_REQUIRE2(vfc::notNegative(f_size), "Negative sizes are not allowed");
    if (nullptr == f_begin_p)
    {
        VFC_REQUIRE2(vfc::isZero(f_size), "Non-empty spans with nullptr are not allowed");
        return TMutableSpan{};
    }
    // qacpp-3705-R1: Providing memory management.
    return TMutableSpan{f_begin_p, f_begin_p + f_size}; // PRQA S 3705 # R1
}

// deprecated version
template <typename ValueType>
template <typename SizeTypeParam>
inline auto vfc::TMutableSpan<ValueType>::from_pointer_and_size(ValueType* f_begin_p, SizeTypeParam f_size)
    -> enableReturnSpanWhenUnsigned<SizeTypeParam>
{
    if (nullptr == f_begin_p)
    {
        VFC_REQUIRE2(vfc::isZero(f_size), "Non-empty spans with nullptr are not allowed");
        return TMutableSpan{};
    }
    // qacpp-3705-R1: Providing memory management.
    return TMutableSpan{f_begin_p, f_begin_p + f_size}; // PRQA S 3705 # R1
}

/// private constructor
template <typename ValueType>
inline vfc::TMutableSpan<ValueType>::TMutableSpan(ValueType* f_begin_p, ValueType* f_end_p)
    : m_begin_p{f_begin_p}
    , m_end_p{f_end_p}
{
    // intentionally left blank
}

template <typename ValueType>
inline auto
vfc::TMutableSpan<ValueType>::as_const() const -> vfc::TMutableSpan<typename vfc::TAddConst<ValueType>::type>
{
    return TMutableSpan<typename vfc::TAddConst<ValueType>::type>::from_pointer_and_size(m_begin_p, size());
}

// qacpp-4211: This non const function is needed due to overload resolution
template <typename ValueType>
inline auto vfc::TMutableSpan<ValueType>::subspan(size_type f_offset, size_type f_count) // PRQA S 4211
    -> vfc::TMutableSpan<ValueType>
{
    VFC_REQUIRE2(vfc::notNegative(f_offset) && vfc::notNegative(f_count), "Offset and Count need to be positive.");
    VFC_REQUIRE2(f_offset <= size(), "Offset out of range");
    VFC_REQUIRE2(f_count <= size(), "Count out of range");
    VFC_REQUIRE2((f_offset + f_count) <= size(), "Offset + Count cause overstepping at the end of the span");
    // qacpp-3705-R1: Providing memory management.
    return from_pointer_and_size(m_begin_p + f_offset, f_count); // PRQA S 3705 # R1
}

template <typename ValueType>
inline auto vfc::TMutableSpan<ValueType>::subspan(size_type f_offset, size_type f_count) const
    -> vfc::TMutableSpan<typename vfc::TAddConst<ValueType>::type>
{
    VFC_REQUIRE2(vfc::notNegative(f_offset) && vfc::notNegative(f_count), "Offset and Count need to be positive.");
    VFC_REQUIRE2(f_offset <= size(), "Offset out of range");
    VFC_REQUIRE2(f_count <= size(), "Count out of range");
    VFC_REQUIRE2((f_offset + f_count) <= size(), "Offset + Count cause overstepping at the end of the span");
    // qacpp-3705-R1: Providing memory management.
    return TMutableSpan<typename vfc::TAddConst<ValueType>::type>::from_pointer_and_size(m_begin_p + f_offset,
                                                                                         f_count); // PRQA S 3705 # R1
}

// qacpp-4211: This non const function is needed due to overload resolution
template <class ValueType>
inline auto vfc::TMutableSpan<ValueType>::begin() -> iterator // PRQA S 4211
{
    return intern::make_checkable_iterator(m_begin_p, *this);
}

template <class ValueType>
inline auto vfc::TMutableSpan<ValueType>::begin() const -> const_iterator
{
    return cbegin();
}

template <class ValueType>
inline auto vfc::TMutableSpan<ValueType>::cbegin() const -> const_iterator
{
    return intern::make_checkable_iterator(m_begin_p, *this);
}

// qacpp-4211: This non const function is needed due to overload resolution
template <class ValueType>
inline auto vfc::TMutableSpan<ValueType>::end() -> iterator // PRQA S 4211
{
    return intern::make_checkable_iterator(m_end_p, *this);
}

template <class ValueType>
inline auto vfc::TMutableSpan<ValueType>::end() const -> const_iterator
{
    return cend();
}

template <class ValueType>
inline auto vfc::TMutableSpan<ValueType>::cend() const -> const_iterator
{
    return intern::make_checkable_iterator(m_end_p, *this);
}

template <class ValueType>
inline auto vfc::TMutableSpan<ValueType>::rbegin() -> reverse_iterator
{
    return static_cast<reverse_iterator>(end());
}

template <class ValueType>
inline auto vfc::TMutableSpan<ValueType>::rbegin() const -> const_reverse_iterator
{
    return crbegin();
}

template <class ValueType>
inline auto vfc::TMutableSpan<ValueType>::crbegin() const -> const_reverse_iterator
{
    return static_cast<const_reverse_iterator>(end());
}

template <class ValueType>
inline auto vfc::TMutableSpan<ValueType>::rend() -> reverse_iterator
{
    return static_cast<reverse_iterator>(begin());
}

template <class ValueType>
inline auto vfc::TMutableSpan<ValueType>::rend() const -> const_reverse_iterator
{
    return crend();
}

template <class ValueType>
inline auto vfc::TMutableSpan<ValueType>::crend() const -> const_reverse_iterator
{
    return static_cast<const_reverse_iterator>(begin());
}

template <class ValueType>
template <typename IndexType>
inline auto vfc::TMutableSpan<ValueType>::operator[](IndexType f_pos) const -> reference
{
    static_assert(TIsEnumType<IndexType>::value || TIsIntegral<IndexType>::value,
                  "IndexType must be an integer or enum type");

    // qacpp-3705-R1: Providing memory management.
    VFC_REQUIRE(notNegative(f_pos) && ((m_begin_p + f_pos) < m_end_p)); // PRQA S 3705 # R1

    return *(m_begin_p + f_pos); // PRQA S 3705 # R1
}


template <class ValueType>
inline auto vfc::TMutableSpan<ValueType>::size() const -> size_type
{
    VFC_ASSERT2(((m_begin_p != nullptr && m_end_p != nullptr) || (m_begin_p == nullptr && m_end_p == nullptr)),
                "One of the pointers is a nullpointer.");
    // qacpp-3705-R4: This is pointer arithmetic because the iterator happens to be a raw pointer.
    //                A valid pointer is ensured (either at runtime or by assertion) before calculation happens.
    return static_cast<size_type>(m_end_p - m_begin_p); // PRQA S 3705 # R4
}

template <class ValueType>
inline bool vfc::TMutableSpan<ValueType>::empty() const
{
    return (m_begin_p == m_end_p);
}

template <typename ValueType, vfc::int32_t CapacityValue>
vfc::TMutableSpan<ValueType> vfc::as_mutable_span(ValueType (&f_carray)[CapacityValue])
{
    return vfc::TMutableSpan<ValueType>::from_pointer_and_size(&f_carray[0], CapacityValue);
}

template <typename ValueType, vfc::int32_t CapacityValue>
vfc::TMutableSpan<const ValueType> vfc::as_mutable_span(const ValueType (&f_carray)[CapacityValue])
{
    return vfc::TMutableSpan<const ValueType>::from_pointer_and_size(&f_carray[0], CapacityValue);
}

template <typename ValueType, vfc::int32_t CapacityValue>
vfc::TMutableSpan<ValueType> vfc::as_mutable_span(vfc::TCArray<ValueType, CapacityValue>& f_carray)
{
    return vfc::TMutableSpan<ValueType>::from_pointer_and_size(&*f_carray.begin(), f_carray.size());
}

template <typename ValueType, vfc::int32_t CapacityValue>
vfc::TMutableSpan<const ValueType> vfc::as_mutable_span(const vfc::TCArray<ValueType, CapacityValue>& f_carray)
{
    return vfc::TMutableSpan<const ValueType>::from_pointer_and_size(&*f_carray.begin(), f_carray.size());
}

template <typename ValueType, vfc::int32_t CapacityValue, typename AllocatorType>
vfc::TMutableSpan<ValueType>
vfc::as_mutable_span(vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>& f_fixedVector)
{
    return vfc::TMutableSpan<ValueType>::from_pointer_and_size(&*f_fixedVector.begin(), f_fixedVector.size());
}

template <typename ValueType, vfc::int32_t CapacityValue, typename AllocatorType>
vfc::TMutableSpan<const ValueType>
vfc::as_mutable_span(const vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>& f_fixedVector)
{
    return vfc::TMutableSpan<const ValueType>::from_pointer_and_size(&*f_fixedVector.begin(), f_fixedVector.size());
}

template <typename IterType1, typename IterType2, typename ValueType1, typename ValueType2>
struct vfc::intern::TContainerCheck<vfc::intern::TCheckedIterator<IterType1, vfc::TMutableSpan<ValueType1>>,
                                    vfc::intern::TCheckedIterator<IterType2, vfc::TMutableSpan<ValueType2>>>
{
    static inline bool isSame(const TCheckedIterator<IterType1, TMutableSpan<ValueType1>>& it1,
                              const TCheckedIterator<IterType2, TMutableSpan<ValueType2>>& it2)
    {
        const auto rawIt1 = getUncheckedIterator(it1);
        const auto rawIt2 = getUncheckedIterator(it2);
        if (rawIt1 == rawIt2)
        {
            return true;
        }
        const auto rawBegin1 = getUncheckedIterator(getContainer(it1)->begin());
        const auto rawEnd1 = getUncheckedIterator(getContainer(it1)->end());
        const auto rawBegin2 = getUncheckedIterator(getContainer(it2)->begin());
        const auto rawEnd2 = getUncheckedIterator(getContainer(it2)->end());
        if (rawBegin2 < rawEnd1 && rawBegin1 < rawEnd2)
        {
            return true;
        }
        return false; // no overlap
    }
};

#endif // RB_VFC_MUTABLE_SPAN_INL_INCLUDED
