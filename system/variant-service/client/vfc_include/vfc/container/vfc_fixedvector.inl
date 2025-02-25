/// @copyright Copyright (C) 2006-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains the implementation of TFixedVector
/// @swcomponent vfc
/// @author Jaeger Thomas (CC-DA/ENV1) (JAT2HI)

#ifndef RB_VFC_FIXEDVECTOR_INL_INCLUDED
#define RB_VFC_FIXEDVECTOR_INL_INCLUDED

#include "vfc/core/vfc_type_traits.hpp"   //
#include "vfc/core/vfc_math.hpp"          // used for notNegative, numeric_limits
#include "vfc/core/vfc_algorithm.hpp"     // used for fill_n(), contiguous_fill_n(), copy_n

template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::TFixedVector() :
    m_memory{}, m_usedElements{0}
{
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::TFixedVector(vfc::SizeType f_n) :
    m_memory{}, m_usedElements{0}
{
    VFC_REQUIRE( (f_n.get() <= MaxSize) && (0 <= f_n.get()) );

    m_usedElements = static_cast<counter_t>(f_n.get());
    // qacpp-3705-R1: Providing memory management.
    construct(begin(), begin() + f_n.get(), hasTrivialCTor_t()); // PRQA S 3705 # R1

    VFC_ENSURE2(f_n.get() == static_cast<vfc::SizeType::type>(m_usedElements), "m_usedElements is not correctly set!");
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
vfc::TFixedVector<ValueType,
                  CapacityValue, AllocatorType>::TFixedVector(vfc::SizeType f_n, const ValueType& f_default) :
    m_memory{}, m_usedElements{0}
{
    VFC_REQUIRE( (f_n.get() <= MaxSize) && (0 <= f_n.get()) );

    m_usedElements = static_cast<counter_t>(f_n.get());
    // qacpp-3705-R1: Providing memory management.
    copy_construct(begin(), begin() + f_n.get(), f_default); // PRQA S 3705 # R1

    VFC_ENSURE2(f_n.get() == static_cast<vfc::SizeType::type>(m_usedElements), "m_usedElements is not correctly set!");
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
vfc::TFixedVector<ValueType,
                  CapacityValue, AllocatorType>::TFixedVector(const TFixedVector& f_rhs) :
    m_memory{}, m_usedElements{0}
{
    this->operator=(f_rhs);

    VFC_ENSURE2(size() == f_rhs.size(), "incorrect size in copy!");
}


// qacpp-2008-R3: Size of argument unknown in template context.
template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::TFixedVector( std::initializer_list<ValueType> list ) // PRQA S 2008 # R3
: m_memory{}, m_usedElements{0}
{
    VFC_REQUIRE2( list.size() <= static_cast<size_t>(capacity()), "Initializer-list may not be longer than our capacity." );
    for( const auto& elem: list )
    {
        push_back( elem );
    }
    VFC_ENSURE2( static_cast<size_t>(size()) == list.size(), "Vector size should now match initializer list." );
}

template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::~TFixedVector() VFC_NOEXCEPT
{
    destruct(begin(), end(), hasTrivialDTor_t());
}

template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>&
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::operator=(const TFixedVector& f_rhs)
{
    if (this != &f_rhs)
    {
        clear();
        for (const_iterator l_iter = f_rhs.begin(); l_iter != f_rhs.end(); ++l_iter) // PRQA S 4687 # Technical debt L2 id=00c19f0de3d482f04819-68a3653c77208a62
        {
            push_back(*l_iter);
        }
    }

    VFC_ENSURE2( (size() == f_rhs.size()), "incorrect size after assignment!");

    return *this;
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::iterator
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::begin()
{
    return intern::make_checkable_iterator(m_memory.typed_begin(), *this); // Warning qacpp-3085 - if warning is triggered here check calling sites // Warning qacpp-3090  - if warning is triggered here check calling sites
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::const_iterator
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::begin() const
{
    return intern::make_checkable_iterator(m_memory.typed_begin(), *this); // Warning qacpp-3085 - if warning is triggered here check calling sites // Warning qacpp-3090  - if warning is triggered here check calling sites
}

// qacpp-4211: The method is non-const on purpose as it return a non-const
// iterator to member storage.
template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::iterator
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::end() // PRQA S 4211
{
    return intern::make_checkable_iterator(end_intern(bool_constant_t<(CapacityValue>0)>()), *this); // Warning qacpp-3085 - if warning is triggered here check calling sites // Warning qacpp-3090  - if warning is triggered here check calling sites
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::const_iterator
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::end() const
{
    return intern::make_checkable_iterator(end_intern(bool_constant_t<(CapacityValue>0)>()), *this); // Warning qacpp-3085 - if warning is triggered here check calling sites // Warning qacpp-3090  - if warning is triggered here check calling sites
}


// qacpp-2932: No illegal access can be caused by this code.
// The data-flow analysis wrongly assumes that the member
// may assume INT_MAX values which cannot happen without
// precondition violations or memory corruption.
template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
ValueType*
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::end_intern(true_t)
{
    // qacpp-3705-R1: Providing memory management.
    return m_memory.typed_begin() + m_usedElements; // PRQA S 2932 // PRQA S 3705 # R1
}

template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
const ValueType*
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::end_intern(true_t) const
{
    // qacpp-3705-R1: Providing memory management.
    return m_memory.typed_begin() + m_usedElements; // PRQA S 3705 # R1
}

template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
ValueType*
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::end_intern(false_t)
{
    return nullptr;
}

template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::reverse_iterator
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::rbegin()
{
    return static_cast<reverse_iterator>(end());
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::const_reverse_iterator
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::rbegin() const
{
    return static_cast<const_reverse_iterator>(end());
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::reverse_iterator
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::rend()
{
    return static_cast<reverse_iterator>(begin());
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::const_reverse_iterator
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::rend() const
{
    return static_cast<const_reverse_iterator>(begin());
}


template< class ValueType, vfc::int32_t CapacityValue, class AllocatorType >
inline auto
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::operator[]( size_type idx ) -> reference // PRQA S 3800 # Technical debt L4 id=00c12f597e0f79614ad8-9f4fec3b69d0b59a
{
    VFC_REQUIRE( notNegative(idx) && (idx < size()) );
    return (m_memory.typed_begin()[idx]);
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
template<typename IndexType>
inline auto
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::operator[]( IndexType idx ) -> reference
{
    static_assert(numeric_limits<IndexType>::is_specialized,
        "numeric_limits for integer IndexType must be specialized");
    static_assert(TIsIntegral<IndexType>::value, "IndexType must be an integer type");
    static_assert(vfc::max(CapacityValue-1, 0) <= numeric_limits<IndexType>::max(),
        "IndexType must cover all possible index values");
    VFC_REQUIRE( notNegative(idx) && (idx < static_cast<IndexType>(size())) );

    return (m_memory.typed_begin()[idx]);
}


template< class ValueType, vfc::int32_t CapacityValue, class AllocatorType >
inline auto
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::operator[]( size_type idx ) const -> const_reference // PRQA S 3800 # Technical debt L4 id=00c1c70b4c048aed499a-bd5238f3d7aac50c
{
    VFC_REQUIRE( notNegative(idx) && (idx < size()) );

    return (m_memory.typed_begin()[idx]);
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
template<typename IndexType>
inline auto
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::operator[]( IndexType idx ) const -> const_reference
{
    static_assert(numeric_limits<IndexType>::is_specialized,
        "numeric_limits for integer IndexType must be specialized");
    static_assert(TIsIntegral<IndexType>::value, "IndexType must be an integer type");
    static_assert(vfc::max(CapacityValue-1, 0) <= numeric_limits<IndexType>::max(),
        "IndexType must cover all possible index values");
    VFC_REQUIRE( notNegative(idx) && (idx < static_cast<IndexType>(size())) );

    return (m_memory.typed_begin()[idx]);
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::reference
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::front()
{
    VFC_REQUIRE2(!empty(), "vector must not be empty when calling front()");
    VFC_REQUIRE2(intern::getUncheckedIterator(begin())!=nullptr, "analysis hint for HELIX");
    return *begin();
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::const_reference
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::front() const
{
    VFC_REQUIRE2(!empty(), "vector must not be empty when calling front()");
    VFC_REQUIRE2(intern::getUncheckedIterator(begin())!=nullptr, "analysis hint for HELIX");
    return *begin();
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::reference
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::back()
{
    VFC_REQUIRE2(!empty(), "vector must not be empty when calling back()");
    VFC_REQUIRE2(intern::getUncheckedIterator(end())!=nullptr, "analysis hint for HELIX");
    // qacpp-3705-R1: Providing memory management.
    return *(end() - 1); // PRQA S 3705 # R1
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::const_reference
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::back() const
{
    VFC_REQUIRE2(!empty(), "vector must not be empty when calling back()");
    VFC_REQUIRE2(intern::getUncheckedIterator(end())!=nullptr, "analysis hint for HELIX");
    // qacpp-3705-R1: Providing memory management.
    return *(end() - 1); // PRQA S 3705 # R1
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::size_type
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::size() const
{
    return static_cast<size_type>(m_usedElements);
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
bool vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::empty() const
{
    return (0 == m_usedElements);
}

template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
bool vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::isFull() const
{
    return (MaxSize == static_cast<vfc::int32_t>(m_usedElements));
}

template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
bool vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::notFull() const
{
    return (MaxSize != static_cast<vfc::int32_t>(m_usedElements));
}

// qacpp-4212-R3: This method is part of a conceptual API across several classes
// and not static for consistency.
template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::size_type
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::capacity() const // PRQA S 4212 # R3
{
    return MaxSize;
}


// qacpp-4212-R3: This method is part of a conceptual API across several classes
// and not static for consistency.
template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::size_type
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::max_size() const // PRQA S 4212 # R3
{
    return MaxSize;
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
template<class... Args>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::emplace_back(Args&&... args)
{
    // qacpp-3000-R4: Intentionally converting large unsigned values to negative signed values.
    VFC_REQUIRE2(capacity_check(m_usedElements+1), "Vector is already full."); // PRQA S 3000 # R4

    // qacpp-3705-R1: Providing memory management.
    ValueType* placementPos = m_memory.typed_begin()+m_usedElements; // PRQA S 3705 # R1
    new (placementPos) ValueType{vfc::forward<Args>(args)...};
    ++m_usedElements;
}

template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::push_back(const ValueType& f_elem)
{
    VFC_REQUIRE(true == capacity_check(m_usedElements+1)); // PRQA S 3000 # Technical debt L2 id=00c1c385bbd9a2cf40f8-dfc196127558059a

    // qacpp-3705-R1: Providing memory management.
    ValueType* placementPos = m_memory.typed_begin()+m_usedElements; // PRQA S 3705 # R1

    new (placementPos) ValueType(f_elem);
    ++m_usedElements;
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
template<class ErrorHandlerType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::push_back(const ValueType& f_elem, ErrorHandlerType error_handler)
{
    // If the fixed vector is full, then call the error handler functor
    if (!capacity_check(m_usedElements+1)) // PRQA S 3000 # Technical debt L2 id=00c16e8bb92907bb41c6-38ccee75fd1db79f
    {
        error_handler();
        return;
    }
    push_back(f_elem);
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
bool vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::push_back_checked(const ValueType& f_elem)
{
    // If the fixed vector is full, then return false
    if (!capacity_check(m_usedElements+1)) // PRQA S 3000 # Technical debt L2 id=00c1c80c40f65a5c490d-38ccee75fd1db79f
    {
        return false;
    }
    push_back(f_elem);
    return true;
}

template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::pop_back()
{
    VFC_REQUIRE(!empty());
    back().~ValueType(); // PRQA S 3803 # Technical debt L2 id=00c1330296759ad44256-ddc1fee9de20dd61
    --m_usedElements;
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
template<class... Args>
inline
auto vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::emplace(
    typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::const_iterator f_pos,
    Args&&... args) -> iterator
{
    // Check if fixed vector is full already or if iterator position is outside of new vector
    // qacpp-3000-R4: Intentionally converting large unsigned values to negative signed values.
    VFC_REQUIRE2(capacity_check(m_usedElements+1), "Vector is already full.");  // PRQA S 3000 # R4
    VFC_REQUIRE2((f_pos >= begin()) && (f_pos <= end()), "Iterator position is outside of new vector bounds.");

    // Insert new element
    const difference_type numElemUntilPos = vfc::distance(static_cast<const_iterator>(begin()), f_pos);
    if (f_pos == end()) // No elements are moved if element is inserted at the very end of the vector
    {
        emplace_back(vfc::forward<Args>(args)...);
    }
    else // Move elements back and insert new element
    {
        const difference_type numElemToMove = m_usedElements - numElemUntilPos;
        // Construct inserted element at another location: The arguments args... are forwarded to the constructor
        // Reason: Create copy in case that new element is taken from same vector with a position behind the insert position
        ValueType argsCopy {vfc::forward<Args>(args)...};

        // Move construct last vector element at new end position
        // qacpp-3705-R1: Providing memory management.
        ValueType *placementPtr = m_memory.typed_begin() + m_usedElements; // PRQA S 3705 # R1
        ValueType *movePtr = placementPtr-1; // PRQA S 3705 # R1
        new (placementPtr) ValueType(vfc::move(*(movePtr)));
        ++m_usedElements;

        // Move elements
        copy_backward_n(movePtr, placementPtr, numElemToMove-1);

        // Inserted element is moved assigned into the required location
        placementPtr = m_memory.typed_begin() + numElemUntilPos; // PRQA S 3705 # R1
        *placementPtr = vfc::move(argsCopy);
    }
    return intern::make_checkable_iterator(m_memory.typed_begin() + numElemUntilPos, *this); // PRQA S 3705 # R1
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
auto
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::insert(
    typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::iterator f_pos,
    const ValueType& f_val) -> iterator
{
    // Check if fixed vector is full already or if iterator position is outside of new vector
    // qacpp-3000-R4: Intentionally converting large unsigned values to negative signed values.
    VFC_REQUIRE2(capacity_check(m_usedElements+1), "Vector is already full.");  // PRQA S 3000 # R4
    VFC_REQUIRE2((f_pos >= begin()) && (f_pos <= end()), "Iterator position is outside of new vector bounds.");

    // Insert new element
    if (f_pos == end()) // No elements are moved if element is inserted at the very end of the vector
    {
        push_back(f_val);
    }
    else // Move elements back and insert new element
    {
        // qacpp-3705-R4: This is pointer arithmetic because the iterator happens to be a raw pointer. A valid pointer is ensured (either at runtime or by assertion) before calculation happens.
        VFC_REQUIRE2(vfc::intern::safePointerCompareSmallerEqual(&f_val, &(*f_pos)) || vfc::intern::safePointerCompareGreater(&f_val, &(*(end()-1))), // PRQA S 3705 # R4
                    "Element will be wrong due to reference to moved element.");

        const difference_type numElemToMove = vfc::distance(f_pos, end());
        // qacpp-3705-R1: Providing memory management.
        ValueType *placementPtr = m_memory.typed_begin() + m_usedElements; // PRQA S 3705 # R1
        ValueType *movePtr = placementPtr-1; // PRQA S 3705 # R1
        new (placementPtr) ValueType(*(movePtr)); // Save last element value in new last position
        ++m_usedElements;

        copy_backward_n(movePtr, placementPtr, numElemToMove-1);

        placementPtr = &(*f_pos); // Save new element value at wanted position
        *placementPtr = f_val;
    }

    return f_pos;
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
template<typename IteratorType>
inline
auto
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::insert(
    typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::iterator f_pos,
    IteratorType f_first,
    IteratorType f_last) -> iterator
{
    const difference_type numElemToInsert = vfc::distance(f_first, f_last);
    VFC_REQUIRE2(0 <= numElemToInsert, "Must be non-negative number of elements.");
    // qacpp-3000-R4: Intentionally converting large unsigned values to negative signed values.
    VFC_REQUIRE2(numElemToInsert <= numeric_limits<vfc::int32_t>::max() && capacity_check(m_usedElements + static_cast<vfc::int32_t>(numElemToInsert)), "Vector reached its maximum capacity.");  // PRQA S 3000 # R4
    VFC_REQUIRE2((f_pos >= begin()) && (f_pos <= end()), "Iterator position is outside of vector bounds.");

    // When range is empty, nothing needs to be done
    if (0 == numElemToInsert)
    {
        return f_pos;
    }

    // Insert new elements
    const difference_type numElemToMove = vfc::distance(f_pos, end());
    // pointer pointing after end position of new vector
    ValueType *placementPtr = m_memory.typed_begin() + m_usedElements + numElemToInsert; // PRQA S 3705 # R1
    // pointer pointing after position of element that is about to be inserted into fixed vector
    IteratorType insertIt = f_last;
    // pointer pointing after position of first element to be moved
    ValueType *movePtr = m_memory.typed_begin() + m_usedElements; // PRQA S 3705 # R1

    // A distinction is needed depending on the number of elements to be inserted and moved:
    // | head | insert pos |           tail           |
    // case1: split insert range (#inserted >= #moved)
    // | head |         (3) insert overwrite          | (2) insert new | (1) tail new |
    // case2: split tail (#inserted < #moved)
    // | head | (3) insert overwrite | (2) tail moved | (1) tail new |
    if (numElemToInsert >= numElemToMove) // More or the same amount of elements will be inserted than moved
    {
        // Move elements to newly allocated memory slot
        placementPtr = insert_copy_new_backward(movePtr, placementPtr, numElemToMove);
        // Insert elements at newly allocated memory slot
        const difference_type numAllocations = numElemToInsert-numElemToMove;
        placementPtr = insert_copy_new_backward(insertIt, placementPtr, numAllocations);
        insertIt -= numAllocations; // PRQA S 3705 # R1
        // Insert remaining elements by overwriting
        copy_backward_n(insertIt, placementPtr, numElemToMove);
    }
    else // More elements will be moved than inserted
    {
        // Move elements to newly allocated memory slot
        placementPtr = insert_copy_new_backward(movePtr, placementPtr, numElemToInsert);
        movePtr -= numElemToInsert; // PRQA S 3705 # R1
        // Move remaining elements by overwriting
        const difference_type numRemainingElemToCopy = numElemToMove - numElemToInsert;
        copy_backward_n(movePtr, placementPtr, numRemainingElemToCopy);
        placementPtr -= numRemainingElemToCopy; // PRQA S 3705 # R1
        // Insert elements by overwriting
        copy_backward_n(insertIt, placementPtr, numElemToInsert);
    }
    static_assert(sizeof(vfc::int32_t) >= sizeof(m_usedElements), "Wrong type used for 'm_usedElements'!");
    int32_t usedElements_i32 = static_cast<int32_t>(m_usedElements) + static_cast<int32_t>(numElemToInsert);
    m_usedElements = static_cast<counter_t>(usedElements_i32); // usedElements_i32 cannot exceed counter_t max value due to capacity check at beginning
    return f_pos;
}


// qacpp-2008-R3: Size of argument unknown in template context.
template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::iterator
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::erase(
    typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::iterator f_it) // PRQA S 2008 # R3
{
    VFC_REQUIRE(!empty());
    VFC_REQUIRE( (f_it < end())
        && (begin() <= f_it) );

    // qacpp-3705-R1: Providing memory management.
    const_iterator const next_it = f_it + 1; // PRQA S 3705 # R1

    // if last element is erased, don't move around anything, otherwise
    if (next_it != end())
    {
      // copy remaining elements after erased one "one place to the left"
      vfc::copy_n(next_it, f_it, end() - next_it); // PRQA S 3705 # R1
    }
    pop_back();  // destroy last element and adjust size
    return f_it; // return iterator to the element that took over in place of the erased one.
}


// qacpp-2008-R3: Size of argument unknown in template context.
// qacpp-2009-R2: Size of argument unknown in template context.
template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::iterator
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::erase( // PRQA S 2755 # Technical debt L6 id=00c1ab7ebb0c688243ab-fa39e1e1277d7189
    typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::iterator f_first, // PRQA S 2008 # R3
    typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::iterator f_last) // PRQA S 2009 # R2
{
    VFC_REQUIRE( (f_last <= end()) && (begin() <= f_first) && (f_first <= f_last) );
    // by transitivity we also know begin() <= f_last and f_first <= end() (and begin() <= end())

    if (f_first != f_last)
    {
        // qacpp-3705-R1: Providing memory management.
        const typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::difference_type
            num_elements_erased = f_last - f_first; // PRQA S 3705 # R1

        const typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::difference_type
            num_elements_copied = end() - f_last; // PRQA S 3705 # R1

        // num_elements_erased is a type of difference_type, is signed and can hold maximum 64 bits
        // m_usedElements is a type of counter_t, unsigned and can hold maximum 32 bits
        // Converting to int64 does not result in an overflow
        VFC_REQUIRE2(static_cast<vfc::int64_t>(m_usedElements) >= static_cast<vfc::int64_t>(num_elements_erased),
            "Tries to delete more items than the container has available!");

        if (0 != num_elements_copied)
        {
            vfc::copy_n(f_last, f_first, num_elements_copied);
        }

        const iterator first_to_destruct = end() - num_elements_erased; // PRQA S 3705 # R1
        destruct(first_to_destruct, end(), hasTrivialDTor_t());
        // Make sure, following cast succeeds.
        // If ever somebody used a larger type than vfc::int32_t for CapacityValue,
        // m_usedElements would need to be changed accordingly and the cast here as well.
        static_assert(sizeof(vfc::int32_t) >= sizeof(m_usedElements), "Wrong type used for 'm_usedElements'!");
        // The difference_type may be a 64bit type but since we require that
        // both iterators must be from this vector their difference is bounded by
        // CapacityValue.
        m_usedElements -= static_cast<counter_t>(num_elements_erased); // PRQA S 3010 # Technical debt L2 id=00c1579e994cce2542b4-8ca5f5b4ba3c8391
    }
    return f_first;
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::clear()
{
    // destruct the previous used elements
    destruct(begin(), end(), hasTrivialDTor_t());
    m_usedElements = static_cast<counter_t>(0);

    VFC_ENSURE2(0 == m_usedElements, "number of element is not zero after clear()!");
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::resize(size_type f_newsize)
{
    VFC_REQUIRE( (f_newsize <= MaxSize) && (0 <= f_newsize) );
    const size_type oldSize = static_cast<size_type>(m_usedElements);

    if(oldSize == f_newsize)
    {
        return; // bail out, nothing to do
    }

    if (f_newsize < oldSize)
    {
        shrink(f_newsize);
    }
    else
    {
        // construct the new elements
        m_usedElements = static_cast<counter_t>(f_newsize);
        // qacpp-3705-R1: Providing memory management.
        construct(begin() + oldSize, begin() + f_newsize, hasTrivialCTor_t()); // PRQA S 3705 # R1
    }

    VFC_ENSURE2(f_newsize == static_cast<size_type>(m_usedElements), "the vectors number of elements is not correct!");
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::resize(size_type f_newsize,
                                                                        const ValueType& f_default)
{
    VFC_REQUIRE( (f_newsize <= MaxSize) && (0 <= f_newsize) );
    const size_type oldSize = static_cast<size_type>(m_usedElements);

    if(oldSize == f_newsize)
    {
        return; // bail out, nothing to do
    }

    if (f_newsize < oldSize)
    {
        shrink(f_newsize);
    }
    else
    {
        // construct the new elements
        m_usedElements = static_cast<counter_t>(f_newsize);
        // qacpp-3705-R1: Providing memory management.
        copy_construct(begin() + oldSize, begin() + f_newsize, f_default); // PRQA S 3705 # R1
    }

    VFC_ENSURE2(f_newsize == static_cast<size_type>(m_usedElements), "the vectors number of elements is not correct!");
}


//=============================================================================
//  vfc::set(const ValueType& f_value)
//-----------------------------------------------------------------------------
/// @par Description:
/// erase all the elements in the vector and copies the specified
/// element in the empty vector
/// incase of objects calls it's destructor.
/// @author vmr1kor
/// @ingroup vfc_group_containers
/// @par Requirements:
/// - vfc_fixedvector.hpp
//=============================================================================
template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::set(const ValueType& f_value)
{
    set(f_value, typename TIf<vfc::TIsPOD<ValueType>::value, true_t, false_t>::type());
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::set(const ValueType& f_value, true_t)
{
    vfc::contiguous_fill_n(begin(), static_cast<uint32_t>(m_usedElements) , f_value);
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::set(const ValueType& f_value, false_t)
{
    vfc::fill_n(begin(), m_usedElements , f_value);
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
typename vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::iterator
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::insert_uninitialized_back()
{
    VFC_REQUIRE(true == capacity_check(m_usedElements+1)); // PRQA S 3000 # Technical debt L2 id=00c1a8f837c1668c438f-dfc196127558059a
    // do nothing, allocation is long done, construction must take place outside after this call
    ++m_usedElements;
    // qacpp-3705-R1: Providing memory management.
    return begin() + (m_usedElements - 1); // PRQA S 3705 # R1
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::shrink(size_type f_newsize)
{
    const size_type oldSize = static_cast<size_type>(m_usedElements);
    VFC_REQUIRE( f_newsize < oldSize );

    // destruct the previous used elements
    // qacpp-3705-R1: Providing memory management.
    destruct(begin() + f_newsize, // PRQA S 3705 # R1
                begin() + oldSize, hasTrivialDTor_t()); // PRQA S 3705 # R1

    m_usedElements = static_cast<counter_t>(f_newsize);
}

// qacpp-4212-R3: This method is part of a conceptual API across several classes
// and not static for consistency.
template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::reserve (size_type f_reserved_size) // PRQA S 4212 # R3
{
    // Since we own our memory from construction on, just check that the request does not exceed it.
    // No need to do anything else.
    VFC_REQUIRE((0 <= f_reserved_size) &&  (f_reserved_size <= MaxSize));
    vfc::nop(f_reserved_size);
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
ValueType* vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::c_array()
{
    return m_memory.typed_begin();
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
const ValueType* vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::c_array() const
{
    return m_memory.typed_begin();
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
template<typename SourceIteratorType, typename DestIteratorType>
inline
DestIteratorType vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::insert_copy_new_backward(SourceIteratorType f_source, DestIteratorType f_dest, difference_type f_count)
{
    VFC_ASSERT2(0 <= f_count, "Must be non-negative number of elements");

    for(int32_t numNewElements = 0; numNewElements < f_count; numNewElements++)
    {
        --f_dest;
        --f_source;
        new (&(*f_dest)) ValueType (*f_source);
    }

    return f_dest;
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
bool
vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::capacity_check(size_type f_numElements)
{
    if( (0 <= f_numElements) && (f_numElements <= MaxSize ))
    {
        return true;
    }
    else
    {
        return false;
    }
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::construct(iterator,
                                                                           iterator,
                                                                           true_t)
{
}


// qacpp-2009-R2: Size of argument unknown in template context.
template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::construct(iterator f_start, // PRQA S 2009 # R2
                                                                           iterator f_end, // PRQA S 2009 # R2
                                                                           false_t)
{
    VFC_REQUIRE(f_start <= f_end);
    for (iterator iter = f_start; iter != f_end; ++iter)
    {
        ValueType* elemPtr = &*iter;
        // Placement-new, ignore return value. Note it's not "ValueType()".
        static_cast<void>(new (elemPtr) ValueType);
    }
}


// qacpp-2009-R2: Size of argument unknown in template context.
template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::copy_construct(iterator f_start, // PRQA S 2009 # R2
                                                                              iterator f_end, // PRQA S 2009 # R2
                                                                              const ValueType& elem)
{
    VFC_REQUIRE(f_start <= f_end);
    for (iterator iter = f_start; iter != f_end; ++iter)
    {
        ValueType* elemPtr = &*iter;
        // Placement-new, ignore return value.
        static_cast<void>(new (elemPtr) ValueType(elem));
    }
}


template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::destruct(iterator, iterator, true_t)
{
    // nothing
}


// qacpp-2009-R2: Size of argument unknown in template context.
template<class ValueType, vfc::int32_t CapacityValue, class AllocatorType>
inline
void vfc::TFixedVector<ValueType, CapacityValue, AllocatorType>::destruct(iterator f_start, // PRQA S 2009 # R2
                                                                          iterator f_end, // PRQA S 2009 # R2
                                                                          false_t)
{
    VFC_ASSERT(f_start <= f_end);
    for (iterator iter = f_start; iter != f_end; ++iter)
    {
        iter->~ValueType(); // PRQA S 3803 # Technical debt L2 id=00c1160dfe3b70be4e55-ceb160ae6b1fecaa // PRQA S 3804 # Technical debt L2 id=00c12bdfd8eb81bc4d73-f47f8447aa104496
    }
}

#endif //RB_VFC_FIXEDVECTOR_INL_INCLUDED
