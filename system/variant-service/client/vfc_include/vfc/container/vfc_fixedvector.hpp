/// @copyright Copyright (C) 2006-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains the definitions for TFixedVector
/// @swcomponent vfc
/// @author Jaeger Thomas (CC-DA/ENV1) (JAT2HI)

#ifndef RB_VFC_FIXEDVECTOR_HPP_INCLUDED
#define RB_VFC_FIXEDVECTOR_HPP_INCLUDED

// vfc/core includes
#include "vfc/core/vfc_types.hpp"  // used for size_t
#include "vfc/core/vfc_type_traits.hpp" // used for hasTrivialD/Ctor_t
#include "vfc/core/vfc_metaprog.hpp"   // used for TInt2Boolean, TIf, TEnableIf
#include "vfc/core/vfc_namedtype.hpp" // used for namedtype, SizeType
#include "vfc/core/vfc_aligned_storage.hpp"
#include "vfc/core/vfc_checked_iterator.hpp"     //checkable_iterator
#include "vfc/core/vfc_iterator.hpp"
#include "vfc/core/vfc_limits.hpp"
#include "vfc/core/vfc_functionattributes.hpp" // SoftwareQualificationLevel
#include "vfc/memory/vfc_fixedblock_allocator.hpp"
#include <initializer_list>             // std::initializer_list<>

namespace vfc_unit_test {
    template<class DataType>
    class vfc_fixedvector_basic;
}

namespace vfc
{
    //=============================================================================
    /// @class TFixedVector
    /// @brief  A container in the style of `std::vector`.
    /// @details The TFixedVector has a similar functionality as `std::vector`, but doesn't use heap memory. Instead,
    /// the memory provided is contained in the class. As a consequence, the capacity is fixed, hence the name. As a
    /// vector, it provides modifiers like `push_back()` and `resize()` and a logical size, which may not exceed the
    /// capacity. If the number of used elements is known beforehand, consider using TCArray instead.
    /// @tparam ValueType           The type of the data the vector holds.
    /// @tparam CapacityValue       The static maximum size of the vector.
    /// @tparam UnusedAllocatorType (unused) Used to be the allocator type, but this flexibility is taken now. Argument
    ///                             left in for compatibility.
    /// @ingroup vfc_group_containers
    template<class ValueType,
             vfc::int32_t CapacityValue,
             class UnusedAllocatorType = TFixedBlockAllocator<ValueType, CapacityValue> >
    class TFixedVector
    {
        static_assert(0 <= CapacityValue, "CapacityValue must not be negative!");

        // allocators are not supported by TFixedVector anymore.
        // * For default allocator the correct behaviour of TFixedVector is ensured.
        //   But if a custom allocator is specified here, then an error is reported.
        // * For a custom allocator the correct behaviour of TFixedVector cannot be guaranteed
        //   anymore. Thatswhy an error is reported here.
        static_assert((TIsSameType<UnusedAllocatorType, vfc::TFixedBlockAllocator<ValueType, CapacityValue> >::value == true), "Allocators are not supported by TFixedVector anymore");

        static_assert((TIsSameType<ValueType, vfc::SizeType>::value == false), "vfc::SizeType as template parameter ValueType is not supported.");

        /// The class TFixedVector in general is certified up to ASIL B.
        using assertLevel = typename vfc::attributes::SoftwareQualifiedType<ValueType>::Asil_B::type_t;
    public:
        enum
        {
            MaxSize = CapacityValue, ///< The maximum size of the vector (defined at compile time).
        };

        // type definitions

        using value_type = ValueType;
        using iterator = intern::checkable_iterator<ValueType*,TFixedVector>;
        using const_iterator = intern::checkable_iterator<const ValueType*,TFixedVector>;
        using reverse_iterator = vfc::reverse_iterator<iterator>;
        using const_reverse_iterator = vfc::reverse_iterator<const_iterator>;
        using reference = ValueType&;
        using const_reference = const ValueType&;
        using size_type = int32_t;
        using difference_type = ptrdiff_t;

        using hasTrivialCTor_t = typename TInt2Boolean<THasTrivialCTor<ValueType>::value>::type;
        using hasTrivialDTor_t = typename TInt2Boolean<THasTrivialDTor<ValueType>::value>::type;

        //======================================================
        // constructors, destructor
        //======================================================

        /// @dspec{1440} The SW component "vfc" shall create a new empty Fixed vector instance.
        /// @dsphinx{TFixedVector - default constructor, FUNC_SW_VFC_FIXED_VECTOR_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_VECTOR}
        TFixedVector();

        /// @dspec{3129}    The SW component "vfc" shall be able to initialize a Fixed vector instance
        ///                 with a given number of elements.
        /// @dsphinx{TFixedVector - parametrized constructor, FUNC_SW_VFC_FIXED_VECTOR_ONE_ARG_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        Constructor takes one argument: the reserved size of the vector.
        ///                 The maximum allowed reserved size is the vectors static capacity (template
        ///                 parameter CapacityValue).
        ///                 Elements stored from zero to f_n-1 are default constructed. Reserved POD types
        ///                 are uninitialized.
        /// @param[in]      f_n  number of elements to be constructed
        /// @pre            0 <= f_n <= CapacityValue
        explicit TFixedVector(vfc::SizeType f_n);

        /// @dspec{1442}    The SW component "vfc" shall be able to initialize a Fixed vector instance
        ///                 with a given number of copies of a given item value.
        /// @dsphinx{TFixedVector - parametrized constructor, FUNC_SW_VFC_FIXED_VECTOR_TWO_ARGS_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        Constructor takes two arguments: the size of the vector and default value.
        ///                 The maximum allowed reserved size is the vectors static capacity (template
        ///                 parameter CapacityValue).
        ///                 Elements stored from zero to f_n-1 are default constructed. Reserved POD types
        ///                 are uninitialized.
        /// @param[in]      f_n  number of elements to be constructed
        /// @pre            0 <= f_n <= CapacityValue
        TFixedVector(vfc::SizeType f_n, const ValueType& f_default);

        /// @dspec{3128}    The SW component "vfc" shall be able to list-initialize a Fixed vector instance
        ///                 with given list item values.
        /// @dsphinx{TFixedVector - list constructor, FUNC_SW_VFC_FIXED_VECTOR_LIST_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// Constructor taking an `std::initializer_list<>`. This allows for list initialization of the TFixedVector
        /// with given elements, such as `TFixedVector<int32_t> vec { 3, 5, 7 };`.
        /// @note When using curly-braces initialization (`{..}`) with one or two values, this constructor is preferred
        /// by the compiler. When you intend to construct using the size, or size and value (see above), then use round
        /// parentheses (`(..)`) instead.
        /// @pre                The initializer list may not have more elements than the capacity CapacityValue of the vector.
        /// @param list         The proxy object `std::initializer_list<>`, possibly implicitly generated by the
        ///                     compiler.
        explicit TFixedVector( std::initializer_list<ValueType> list );

        /// @dspec{1441}    The SW component "vfc" shall be able to initialize a given Fixed vector
        ///                 instance from another given Fixed vector instance of its own type.
        /// @dsphinx{TFixedVector - copy constructor, FUNC_SW_VFC_FIXED_VECTOR_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @details        Copy constructor.
        /// @param [in]     rhs  TFixedVector that serves as the source of the copy
        TFixedVector(const TFixedVector& f_rhs);

        /// Destructor, destructs stored elements (if any) and frees memory.
        ~TFixedVector() VFC_NOEXCEPT;

        /// @dspec{1454}    The SW component "vfc" shall be able to provide the possibility to assign the
        ///                 items of a given Fixed vector instance to another given Fixed vector instance.
        /// @dsphinx{TFixedVector - assignment operator, FUNC_SW_VFC_FIXED_VECTOR_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @details        Assigns only TFixedVector types which have equal template arguments.
        /// @param[in]      f_n  TFixedVector that serves as the source of the assignment.
        /// @return         reference to modified TFixedVector
        TFixedVector& operator=(const TFixedVector& f_rhs);

        //======================================================
        // methods
        //======================================================

        /// @dspec{1453}    The SW component "vfc" shall return the iterator to the first item of the
        ///                 given Fixed vector instance.
        /// @dsphinx{TFixedVector - begin(), FUNC_SW_VFC_FIXED_VECTOR_BEGIN, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @note           Attention: If the container is empty, you get an iterator to uninitialized memory.
        /// @details        begin() returns pointer to the first stored element.
        /// @return         A random-access iterator addressing the first element in the TFixedVector
        iterator begin();

        /// @dspecref{1453}
        /// @note           Attention: If the container is empty, you get an iterator to uninitialized memory.
        /// @details        begin() returns const pointer to the first stored element.
        /// @return         A const random-access iterator addressing the first element in the TFixedVector
        const_iterator begin() const;

        /// @dspec{1452}    The SW component "vfc" shall return the iterator after the last item of
        ///                 the given Fixed vector instance.
        /// @dsphinx{TFixedVector - end(), FUNC_SW_VFC_FIXED_VECTOR_END, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @note           Attention: The end iterator always points to unallocated and potentially
        ///                 uninitialized memory, therefore it shall never be dereferenced.
        /// @details        end() returns pointer after the last stored element.
        /// @return         A random-access iterator to the end of the TFixedVector object.
        iterator end();

        /// @dspecref{1452}
        /// @note           Attention: The end iterator always points to unallocated and potentially
        ///                 uninitialized memory, therefore it shall never be dereferenced.
        /// @details        end() returns const pointer after the last stored element.
        /// @return         A const random-access iterator to the end of the TFixedVector object.
        const_iterator end() const;

        /// @dspec{1451}    The SW component "vfc" shall return the reverse iterator to the last
        ///                 item of the given Fixed vector instance.
        /// @dsphinx{TFixedVector - rbegin(), FUNC_SW_VFC_FIXED_VECTOR_RBEGIN, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @note           Attention: If the container is empty, you get an iterator to uninitialized memory.
        /// @details        rbegin() returns pointer to the first stored element of the reversed vector.
        /// @return         A reverse random-access iterator to the last element of the TFixedVector object.
        reverse_iterator rbegin();

        /// @dspecref{1451}
        /// @note           Attention: If the container is empty, you get an iterator to uninitialized memory.
        /// @details        begin() returns const pointer to the first stored element of the reversed vector.
        /// @return         A const reverse random-access iterator to the last element of the TFixedVector object.
        const_reverse_iterator rbegin() const;

        /// @dspec{1450}    The SW component "vfc" shall return the reverse iterator pointing to the
        ///                 position before the first item of the given Fixed vector instance.
        /// @dsphinx{TFixedVector - rend(), FUNC_SW_VFC_FIXED_VECTOR_REND, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @note           Attention: The end iterator always points to unallocated and potentially
        ///                 uninitialized memory, therefore it shall never be dereferenced.
        /// @return         A reverse random-access iterator marking the end of the TFixedVector object
        ///                 in reverse order.
        reverse_iterator rend();

        /// @dspecref{1450}
        /// @note           Attention: The end iterator always points to unallocated and potentially
        //                  uninitialized memory, therefore it shall never be dereferenced.
        /// @return         A const reverse random-access iterator marking the end of the TFixedVector
        //                  object in reverse order.
        const_reverse_iterator rend() const;

        /// @dspec{1455}    The SW component "vfc" shall return a reference to an item at a given
        ///                 index of a given Fixed vector instance.
        /// @dsphinx{TFixedVector - subscript operator, FUNC_SW_VFC_FIXED_VECTOR_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        operator[] returns reference to the element at position `idx` in vector.
        /// @param[in]      idx  Index of element to access.
        /// @return         Reference to specified element.
        /// @pre            `idx` must not be negative and `idx` must be less than size().
        auto
        operator[](size_type idx) -> reference;

        /// @dspecref{1455}
        /// @dsphinx{TFixedVector - templated subscript operator, FUNC_SW_VFC_FIXED_VECTOR_TEMPLATE_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        Same as `operator[]` taking `size_type`, but taking a template argument.
        /// @tparam         IndexType Type of the function argument.
        /// @param[in]      idx  Index of element to access.
        /// @return         Reference to specified element.
        /// @pre            `idx` must not be negative and `idx` must be less than size().
        /// @pre            `IndexType` must be integral and big enough to cover all possible indices.
        template< typename IndexType >
        auto
        operator[](IndexType idx) -> reference;

        /// @dspecref{1455}
        /// @details        Same as `operator[]` taking `size_type`, but const method.
        /// @param[in]      idx  Index of element to access.
        /// @return         Constant reference to specified element.
        /// @pre            `idx` must not be negative and `idx` must be less than size().
        auto
        operator[](size_type idx) const -> const_reference;

        /// @dspecref{1455}
        /// @details        Same as `operator[]` taking a template argument, but const method.
        /// @tparam         IndexType Type of the function argument.
        /// @param[in]      idx  Index of element to access.
        /// @return         Constant reference to specified element.
        /// @pre            `idx` must not be negative and `idx` must be less than size().
        /// @pre            `IndexType` must be integral and big enough to cover all possible indices.
        template< typename IndexType >
        auto
        operator[](IndexType idx) const -> const_reference;

        /// @dspec{1456}    The SW component "vfc" shall return reference to first
        ///                 item in a given Fixed vector instance.
        /// @dsphinx{TFixedVector - front(), FUNC_SW_VFC_FIXED_VECTOR_FRONT, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        front() returns reference to the first stored element.
        /// @return         reference to first element
        /// @pre            number of elements must not be zero
        reference front();

        /// @dspecref{1456}
        /// @details        front() returns const reference to the first stored element.
        /// @return         const reference to first element
        /// @pre            number of elements must not be zero
        const_reference front() const;

        /// @dspec{1462}    The SW component "vfc" shall return reference to the
        ///                 last item in a given Fixed vector instance.
        /// @dsphinx{TFixedVector - back(), FUNC_SW_VFC_FIXED_VECTOR_BACK, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        back() returns reference to the last stored element.
        /// @return         reference to last element
        /// @pre            number of elements must not be zero
        reference back();

        /// @dspecref{1462}
        /// @details        back() returns const reference to the last stored element.
        /// @return         const reference to last element
        /// @pre            number of elements must not be zero
        const_reference back() const;

        /// @dspec{1448}    The SW component "vfc" shall return the current size of
        ///                 the given Fixed vector instance.
        /// @dsphinx{TFixedVector - size(), FUNC_SW_VFC_FIXED_VECTOR_SIZE, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @details        size() returns the number of used elements in the vector.
        /// @return         current number of elements in this TFixedVector
        size_type size() const;

        /// @dspec{1449}    The SW component "vfc" shall return the boolean value "true"
        ///                 if the given Fixed vector instance is empty otherwise it shall
        ///                 return the boolean value "false".
        /// @dsphinx{TFixedVector - empty(), FUNC_SW_VFC_FIXED_VECTOR_EMPTY, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @details        empty() returns true if the vector holds no elements. Otherwise
        ///                 returns false.
        /// @return         true if this TFixedVector has zero elements, else return false
        bool empty() const;

        /// @dspec{3107}    The SW component "vfc" shall return the boolean value "true"
        ///                 if the given Fixed vector instance is full otherwise it shall
        ///                 return the boolean value "false".
        /// @dsphinx{TFixedVector - isFull(), FUNC_SW_VFC_FIXED_VECTOR_IS_FULL, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @details        isFull() returns true if the vector cannot hold additional elements.
        ///                 Otherwise returns false.
        /// @return         true if this TFixedVector is full, else return false
        bool isFull() const;

        /// @dspec{3108}    The SW component "vfc" shall return the boolean value "true"
        ///                 if the given Fixed vector instance is not full otherwise it shall
        ///                 return the boolean value "false".
        /// @dsphinx{TFixedVector - notFull(), FUNC_SW_VFC_FIXED_VECTOR_NOT_FULL, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @details        notFull() returns true if the vector can still hold additional elements.
        ///                 Otherwise returns false.
        /// @return         true if this TFixedVector is not yet full, else return false
        bool notFull() const;

        /// @dspec{1446}    The SW component "vfc" shall return its currently allocated
        ///                 size of the Fixed vector instance.
        /// @dsphinx{TFixedVector - capacity(), FUNC_SW_VFC_FIXED_VECTOR_CAPACITY, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @details        capacity() returns the maximum number of elements (defined
        ///                 at compile time) the vector can store.
        /// @return         maximum number of elements this TFixedVector can hold
        size_type capacity() const;

        /// @dspec{1447}    The SW component "vfc" shall return the maximum size of
        ///                 the given Fixed vector instance.
        /// @dsphinx{TFixedVector - max_size(), FUNC_SW_VFC_FIXED_VECTOR_MAX_SIZE, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @details        max_size() returns the maximum possible sequence length.
        ///                 Same functionality as capacity(), is there for interface
        //                  compatibility with std::vector.
        /// @return         maximum number of elements this TFixedVector can hold
        size_type max_size() const;

        /// @dspec{3100}    The SW component "vfc" shall insert a new element with N given arguments
        ///                 at the end of the given Fixed vector instance.
        /// @dsphinx{TFixedVector - emplace_back(), FUNC_SW_VFC_FIXED_VECTOR_EMPLACE_BACK, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        emplace_back() constructs a new element in place using args as the
        ///                 arguments for its constructor
        /// @param[in]      args  Arguments forwarded to construct the new element
        /// @pre            This function shall not be called on a full vector when inserting one element.
        template<class... Args>
        void emplace_back(Args&&... args);

        /// @dspec{1445}    The SW component "vfc" shall append a given item instance
        ///                 at the end of the given Fixed vector instance.
        /// @dsphinx{TFixedVector - push_back(), FUNC_SW_VFC_FIXED_VECTOR_PUSH_BACK, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        push_back() constructs a copy of f_elem after the last stored
        ///                 element of the vector.
        /// @param[in]      f_elem  element to be inserted at the end of this TFixedVector
        /// @pre            The user has to ensure that this function is not called on
        ///                 a full vector.
        void push_back(const ValueType& f_elem);

        /// @dspec{3001}    The SW component "vfc" shall append a given item instance
        ///                 at the end of the fixed vector instance and call the given error function
        ///                 if and only if the operation could not be completed.
        /// @dsphinx{TFixedVector - push_back(), FUNC_SW_VFC_FIXED_VECTOR_PUSH_BACK_HANDLER, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @details        push_back() constructs a copy of f_elem after the last stored
        ///                 element of the vector.
        ///                 If this function is called on a full vector, then the fixed vector is not
        ///                 modified and the functor error_handler is called.
        /// @tparam         ErrorHandlerType    Type of error handler functor.
        /// @param[in]      f_elem              Element to be inserted at the end of this TFixedVector.
        /// @param[in]      error_handler       Error handler functor.
        template<class ErrorHandlerType>
        void push_back(const ValueType& f_elem, ErrorHandlerType error_handler);

        /// @dspec{3002}    The SW component "vfc" shall append a given item instance
        ///                 at the end of the fixed vector instance.
        ///                 The function shall return the bool true if the append succeeded,
        ///                 or it shall return the bool false otherwise.
        /// @dsphinx{TFixedVector - push_back_checked(), FUNC_SW_VFC_FIXED_VECTOR_PUSH_BACK_CHECKED, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @details        If this function is called on a non-full vector, push_back() constructs a
        ///                 copy of f_elem after the last stored element of the vector, and returns
        ///                 true to signal success.
        ///                 If this function is called on a full vector, then the fixed vector is not
        ///                 modified and the function returns false to signal failure.
        /// @param[in]      f_elem              Element to be inserted at the end of this TFixedVector.
        /// @return         true if the push_back is successful, false otherwise.
        bool push_back_checked(const ValueType& f_elem);

        /// @dspec{1444}    The SW component "vfc" shall remove the item instance at
        ///                 the end of the given Fixed vector instance.
        /// @dsphinx{TFixedVector - pop_back(), FUNC_SW_VFC_FIXED_VECTOR_POP_BACK, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @details        pop_back() destructs the last element of the vector.
        /// @pre            The user has to ensure that this function is not called on
        ///                 an empty vector.
        void pop_back();

        /// @dspec{3101}    The SW component "vfc" shall insert a new element with N given arguments
        ///                 at the position defined by the given iterator from the given Fixed Vector
        ///                 instance and shall return an iterator pointing to the newly inserted item.
        /// @dsphinx{TFixedVector - emplace(), FUNC_SW_VFC_FIXED_VECTOR_EMPLACE, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @note           emplace() creates a copy of the arguments to be inserted in case that the
        ///                 new element is taken from same vector with a position behind the insert position
        /// @note           Notice that during this operation, all elements starting from f_pos
        ///                 are shifted and are therefor located at a different index position than
        ///                 before. For this reason, all iterators pointing to elements at and after
        ///                 f_pos are invalid after insert().
        /// @details        emplace() inserts an element at the position that the iterator points
        ///                 to and enlarges the vector by copying backwards all other vector entries.
        /// @param[in]      f_pos   Iterator pointing to the position in Fixed Vector at which element
        ///                         is inserted.
        /// @param[in]      args    Element arguments to be inserted
        /// @return         Iterator pointing to the first newly inserted item
        /// @pre            f_pos must point to a position within the fixed vector (also including its
        ///                 boundaries)
        /// @pre            This function shall not be called on a full vector when inserting one element.
        /// @post           After emplace() the vector is one element longer than before.
        template<class... Args>
        iterator emplace (const_iterator f_pos, Args&&... args);

        /// @dspec{3060}    The SW component "vfc" shall insert the given item at the position
        ///                 defined by the given iterator from the given Fixed Vector instance
        ///                 and shall return an iterator pointing to the newly inserted item.
        /// @dsphinx{TFixedVector - insert(), FUNC_SW_VFC_FIXED_VECTOR_INSERT_ELEMENT, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @note           After insert() the vector is one element longer than before.
        /// @note           Attention: This is very expensive as it moves elements around,
        ///                 de- and re-constructing each of them!
        ///                 Also notice that during this operation, all elements starting from f_pos
        ///                 are shifted and are therefor located at a different index position than
        ///                 before. For this reason, all iterators pointing to elements at and after
        ///                 f_pos are invalid after insert().
        /// @details        insert() inserts an element at the position that the iterator points
        ///                 to and enlarges the vector by pushing back all other vector entries.
        /// @param[in]      f_pos  Iterator pointing to the position in Fixed Vector at which element
        ///                        is inserted.
        /// @param[in]      f_val  Value of element to be inserted
        /// @return         Iterator pointing to the first newly inserted item
        /// @pre            f_pos must point to a position within the fixed vector (also including its
        ///                 boundaries)
        /// @pre            This function shall not be called on a full vector when inserting one element.
        iterator insert(iterator f_pos, const ValueType& f_val);

        /// @dspec{3061}    The SW component "vfc" shall insert the range of items between the first
        ///                 given iterator f_first (included) and the last given iterator f_last
        ///                 (excluded) at the position defined by the given iterator f_pos from the
        ///                 given Fixed Vector instance. After this operation, an iterator pointing
        ///                 to the first newly inserted item shall be returned.
        /// @dsphinx{TFixedVector - insert(), FUNC_SW_VFC_FIXED_VECTOR_INSERT_RANGE, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @note           After insert() the vector is f_last-f_first elements longer than before.
        /// @note           Attention: This is very expensive as it moves elements around,
        ///                 de- and re-constructing each of them!
        ///                 Also notice that during this operation, all elements starting from f_pos
        ///                 are shifted and are therefor located at a different index position than
        ///                 before. For this reason, all iterators pointing to elements at and after
        ///                 f_pos are invalid after insert().
        ///                 The behaviour is undefined if f_first and f_last are iterators into the
        ///                 container for which insert() is called.
        /// @details        insert() inserts x elements at the position that the iterator points
        ///                 to and enlarges the vector by pushing back all other vector entries
        /// @param[in]      f_pos   Iterator pointing to the position in Fixed Vector at which element
        ///                         is inserted.
        /// @param[in]      f_first Iterator pointing to the first element to be inserted
        /// @param[in]      f_last  Iterator pointing to the last element to be inserted
        /// @return         Iterator pointing to the first newly inserted item.
        /// @pre            f_pos must point to a position within the fixed vector (also including its
        ///                 boundaries)
        /// @pre            The amount of inserted elements plus the number of existing elements
        ///                 must not be higher than the capacity
        /// @pre            The distance between the first and last iterator must be non-negative
        /// @pre            The first iterator f_first and last iterator f_last shall not be iterators
        ///                 of the container for which insert() is called
        template<typename IteratorType>
        iterator insert(iterator f_pos, IteratorType f_first, IteratorType f_last);

        /// @dspec{1443}    The SW component "vfc" shall erase the item at specified
        ///                 iterator from the given Fixed vector instance and return an
        ///                 iterator pointing to the item after the erased item.
        /// @dsphinx{TFixedVector - erase(), FUNC_SW_VFC_FIXED_VECTOR_ERASE_ELEMENT, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @note           After erase() the vector is one element shorter than before.
        /// @note           Attention: This is very expensive as it moves elements around,
        ///                 de- and re-constructing each of them!
        ///                 Also notice that if the elements are pointers, the pointed-to
        ///                 entities are not freed.
        ///                 All iterators pointing to elements after f_it are invalid
        ///                 after erase().
        /// @details        erase() erases the element the iterator points to and compacts
        ///                 the vector by moving down all others
        /// @param[in]      f_it  Iterator pointing to element to be erased.
        /// @return         Iterator pointing to the next element (or end()).
        /// @pre            number of elements must not be zero
        /// @pre            f_it must be greater or equal than the pointer to the first element
        /// @pre            f_it must be smaller or equal than the pointer to the last element
        iterator erase(iterator f_it);

        /// @dspec{1461}    The SW component "vfc" shall erase the items starting at
        ///                 the given start iterator upto and not including the given end
        ///                 iterator from the given Fixed vector instance and return an
        ///                 iterator pointing to the item after the last erased item.
        /// @dsphinx{TFixedVector - erase(), FUNC_SW_VFC_FIXED_VECTOR_ERASE_RANGE, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @note           Attention: This is very expensive as it moves elements around,
        ///                 de- and re-constructing each of them!
        ///                 Also notice that if the elements are pointers, the pointed-to
        ///                 entities are not freed.
        ///                 All iterators pointing to elements after f_first are invalid
        ///                 after erase().
        /// @details        erase() erases the elements in [f_first, f_last) and compacts
        ///                 the vector by moving down all others
        /// @param[in]      f_first  Iterator pointing to first element being erased.
        /// @param[in]      f_last   Iterator pointing after(!) last element being erased.
        /// @return         Iterator pointing to the first element after f_last (or end()).
        /// @pre            number of elements must not be zero
        /// @pre            f_first must be greater or equal than the pointer to the first element
        /// @pre            f_last must be smaller or equal than the pointer to the last element
        /// @pre            f_first must be smaller or equal than f_last
        iterator erase(iterator f_first, iterator f_last);

        /// @dspec{1460}    The SW component "vfc" shall remove all data from a given
        ///                 Fixed vector instance.
        /// @dsphinx{TFixedVector - clear(), FUNC_SW_VFC_FIXED_VECTOR_CLEAR, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @details        clear() destructs all elements of the vector. The vector is
        ///                 empty after calling clear().
        void clear();

        /// @dspec{1459}    The SW component "vfc" shall change the size of the given
        ///                 Fixed vector instance to the given number and initialize new
        ///                 entries with the given default item value.
        /// @dsphinx{TFixedVector - resize(), FUNC_SW_VFC_FIXED_VECTOR_RESIZE, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        resize() changes the number of stored elements. If f_newsize<oldsize,
        ///                 the elements from f_newsize to oldsize-1 are destructed.
        ///                 if f_newsize>oldsize, the elements from oldsize to f_newsize-1 are
        ///                 default constructed, POD types are not initialized.
        /// @param[in]      f_newsize  number of elements this TFixedVector shall hold after
        //                  resize
        /// @pre            The user has to ensure that the newsize does not exceed the static
        ///                 capacity of the vector.
        void resize(size_type f_newsize);

        /// @dspec{1459}    The SW component "vfc" shall change the size of the given
        ///                 Fixed vector instance to the given number and initialize new
        ///                 entries with the given default item value.
        /// @dsphinx{TFixedVector - resize(), FUNC_SW_VFC_FIXED_VECTOR_RESIZE_WITH_VALUE, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        resize() changes the number of stored elements. If f_newsize<oldsize,
        ///                 the elements from f_newsize to oldsize-1 are destructed.
        ///                 if f_newsize>oldsize, the elements from oldsize to f_newsize-1 are
        ///                 constructed with f_default.
        /// @param[in]      f_newsize  number of elements this TFixedVector shall hold after resize
        /// @param[in]      f_default  value to initialize new elements with
        /// @pre            The user has to ensure that the newsize does not exceed the static
        ///                 capacity of the vector.
        void resize(size_type f_newsize, const ValueType& f_default);

        /// @dspec{1521}    The SW component "vfc" shall ensure that the given Fixed vector
        ///                 instance can hold at least the given number of items.
        /// @dsphinx{TFixedVector - reserve(), FUNC_SW_VFC_FIXED_VECTOR_RESERVE, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @details        reserve() is there for interface compatibility with std::vector,
        ///                 it is basically a NOP and only asserts that f_reserved_size <= CapacityValue
        /// @param[in]      f_reserved_size  number of elements this TFixedVector shall potentially hold
        /// @pre            f_reserved_size needs to be a value between 0 and the max. capacity of the vector.
        void reserve (size_type f_reserved_size);

        /// @dspec{1458}    The SW component "vfc" shall return a C-pointer to the first
        ///                 item value of the given Fixed vector instance.
        /// @dsphinx{TFixedVector - c_array(), FUNC_SW_VFC_FIXED_VECTOR_C_ARRAY, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @note           c_array() is there for compatibility with the c standard.
        /// @details        Use TFixedVector as C array. Direct read/write access to data, returns
        ///                 pointer to the first element.
        /// @return         pointer to first member (allocated or not)
        /// @note           Attention: If the container is empty, you get a pointer to uninitialized
        ///                 memory.
        ValueType* c_array();

        /// @dspecref{1458}
        /// @details        Use TFixedVector as const C array. Direct readonly access to data, returns
        ///                 const pointer to the first element.
        /// @note           c_array() is there for compatibility with the c standard.
        /// @return         const pointer to first member (allocated or not)
        /// @note           Attention: If the container is empty, you get a pointer to uninitialized memory.
        const ValueType* c_array() const;

        /// @dspec{1518}    The SW component "vfc" shall set all current items of a given Fixed
        ///                 vector instance to a given value.
        /// @dsphinx{TFixedVector - set(), FUNC_SW_VFC_FIXED_VECTOR_SET, closed, REQ_SW_VFC_FIXED_VECTOR}
        /// @details        erase all the elements in the vector and copies the specified
        //                  element in the empty vector
        /// @param[in]      f_value  f_value is the element to be set to the FixedVector
        void set(const ValueType& f_value);

        /// @dspec{1457}    The SW component "vfc" shall allocate memory at the end for an item
        ///                 without initializing this memory of the given Fixed vector instance.
        /// @dsphinx{TFixedVector - insert_uninitialized_back(), FUNC_SW_VFC_FIXED_VECTOR_INSERT_UNINITIALIZED_BACK, closed, REQ_SW_VFC_FIXED_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @note           Potentially dangerous(!) adding of an allocated, but not initialized
        ///                 element at the end.
        ///                 Immediately construct it like this:
        ///                 @code new (myFixedVector.insert_uninitialized_back()) myPayload(ctorArgs); @endcode
        /// @return         iterator to newly allocated but uninitialized element
        /// @pre            Must not be used if vector is already full.
        iterator insert_uninitialized_back();

    private:
        enum {
            ValueTypeAlignment = TAlignmentOf<ValueType>::value,
            MaxUInt16Val = (1<<16)-1, // @FIXME2011: std::numeric_limits<uint16_t>::max())
            MaxUInt8Val = (1<<8)-1, // @FIXME2011: std::numeric_limits<uint8_t>::max())
            MaxSizeVal = MaxSize, //< duplicated to cleanly compare to other enums
        };

        using storage_type = TAlignedTypeStorage<ValueType, CapacityValue>;

        static_assert(MaxUInt16Val == vfc::numeric_limits<uint16_t>::max(), "The numeric limit is not correct!");
        static_assert(MaxUInt8Val  == vfc::numeric_limits<uint8_t>::max(), "The numeric limit is not correct!");

        /// counter_t should be as small as possible as long as the alignment would imply padding anyway
        using counter_t = typename TIf<(MaxSizeVal <= MaxUInt16Val) && 2 >= ValueTypeAlignment,
                    typename TIf<(MaxSizeVal <= MaxUInt8Val) && 1 >= ValueTypeAlignment,
                    uint8_t, uint16_t>::type, uint32_t>::type;

        // sanity check for chosen counter_t
        static_assert(CapacityValue <= vfc::numeric_limits<counter_t>::max(),
                      "counter_t not suitable for given CapacityValue");

        // memory shall be the first member, s.t. the TFixedVector's data can be memory
        // aligned by aligning the whole TFixedVector itself
        storage_type m_memory;
        counter_t m_usedElements;   ///< Counter: how much elements are actually used

        /// Destroys objects, f_newsize < m_usedElements.
        void shrink(size_type f_newsize);

        /// Copies f_count elements from the source to the newly allocated destination memory, iterating backwards
        /// @param[in]      f_source    Iterator pointing to the source position.
        /// @param[in]      f_dest      Iterator pointing to the destination position.
        /// @param[in]      f_count     Number of elements to create and copy
        template<typename SourceIteratorType, typename DestIteratorType>
        static DestIteratorType insert_copy_new_backward(SourceIteratorType f_source, DestIteratorType f_dest, difference_type f_count);

        /// Check if a number of elements fits in the vectors capacity.
        static bool capacity_check(size_type f_numElements);

        /// Construct build-in type objects, hence does nothing.
        static void construct(iterator, iterator, true_t);

        /// Construct objects with default ctor.
        /// Does nothing for built-in types. C++11 5.3.4-15 with 8.5-6
        /// But Greenhills compiler didn't optimize out the empty loop, so the above overload is necessary.
        static void construct(iterator f_start, iterator f_end, false_t);

        /// Constructs objects with copy-constructor.
        static void copy_construct(iterator f_start, iterator f_end, const ValueType& elem);

        /// Destroy objects. Version for built-in types which does nothing.
        static void destruct(iterator f_start, iterator f_end, true_t);

        /// Destroy objects.
        /// Does nothing for built-in types. C++11 12.4-15.
        /// But Greenhills compiler didn't optimize out the empty loop, so the above overload is necessary.
        static void destruct(iterator f_start, iterator f_end, false_t);

        /// overloads to eliminate arithmetic on nullptr (qacpp-2821)
        /// When called with true_t they will perform the pointer calculation.
        const ValueType*   end_intern(true_t) const;
        ValueType*         end_intern(true_t);
        /// Overload for capacity 0, always return nullptr.
        static ValueType*  end_intern(false_t);

        void set(const ValueType& f_value, vfc::true_t);
        void set(const ValueType& f_value, vfc::false_t);

        template<class DataType>
        friend class ::vfc_unit_test::vfc_fixedvector_basic; // PRQA S 2107 # Technical debt L2 id=00c12fda6088535c43bd-a5aa96dab42ba225
    };

} // namespace vfc

#include "vfc/container/vfc_fixedvector.inl"

#endif //RB_VFC_FIXEDVECTOR_HPP_INCLUDED
