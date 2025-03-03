/// @copyright Copyright (C) 2008-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief TCArray, a wrapper for c-arrays.

#ifndef RB_VFC_CARRAY_HPP_INCLUDED
#define RB_VFC_CARRAY_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"                //for vfc::int32_t
#include "vfc/core/vfc_static_assert.hpp"        //for VFC_STATIC_ASSERT
#include "vfc/core/vfc_checked_iterator.hpp"     //checkable_iterator
#include "vfc/core/vfc_iterator.hpp"             //reverse_iterator

namespace vfc
{
    //=============================================================================
    /// @class TCArray
    /// @brief TCArray is a simple wrapper for a c-array for cases where the TFixedVector
    /// is too big.
    /// @par Description:
    /// A template class representing a TCArray.
    /// @tparam ValueType       DataType to be stored
    /// @tparam CapacityValue   Capacity of the Array
    /// @author                 dkn2kor
    /// @ingroup                vfc_group_containers
    //=============================================================================
    template<class ValueType, vfc::int32_t CapacityValue>
    class TCArray
    {
    public:

        VFC_STATIC_ASSERT(CapacityValue>0);

        enum
        {
            ArraySize = CapacityValue  /// The static array size defined at compile time.
        };

        /// A type that represent the data type stored in a TCArray
        using value_type = ValueType;

        /// A type that provides a iterator for TCArray which is used for traversing
        /// the elements.
        using iterator = intern::checkable_iterator<ValueType*, TCArray>;

        /// A type that provides a const iterator for TCArray which is used for traversing
        /// the elements.
        using const_iterator = intern::checkable_iterator<const ValueType*, TCArray>;

        /// A type that provides a iterator for TCArray which is used for traversing
        /// the elements.
        using reverse_iterator = vfc::reverse_iterator<iterator>;

        /// A type that provides a const iterator for TCArray which is used for traversing
        /// the elements.
        using const_reverse_iterator = vfc::reverse_iterator<const_iterator>;

        /// A type that provides a reference to a element stored in a TCArray for reading
        /// and performing operations.
        using reference = value_type&;

        /// A type that provides a reference to a const element stored in a TCArray for
        /// reading and performing const operations.
        using const_reference = const value_type&;

        /// A type that counts the number of elements in a TCArray.
        using size_type = vfc::int32_t;

        //---------------------------------------------------------------------
        /// Default constructor
        /// @dspec{189} The SW component "vfc" shall create a CArray instance
        ///             using the default constructor.
        /// @dsphinx{TCArray - default constructor, FUNC_SW_VFC_C_ARRAY_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_C_ARRAY}
        //---------------------------------------------------------------------
        TCArray() = default;

        ~TCArray() = default;

        //---------------------------------------------------------------------
        /// Copy constructor
        /// @dspec{190} The SW component "vfc" shall be able to initialize
        ///             a CArray instance from another given CArray instance
        ///             of its own type.
        /// @dsphinx{TCArray - copy constructor, FUNC_SW_VFC_C_ARRAY_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_C_ARRAY}
        //---------------------------------------------------------------------
        TCArray(const TCArray&) = default;

        //---------------------------------------------------------------------
        /// Assignment operator
        /// Assigns only TCArray types which have equal template arguments.
        /// @dspec{192} The SW component "vfc" shall be able to provide the
        ///             possibility to assign items of a CArray instance to
        ///             another CArray instance.
        /// @dsphinx{TCArray - assignment operator, FUNC_SW_VFC_C_ARRAY_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_C_ARRAY}
        //---------------------------------------------------------------------
        TCArray& operator=(const TCArray&) = default;

        //---------------------------------------------------------------------
        /// Returns pointer to the first stored element.
        /// @dspec{193} The SW component "vfc" shall return an iterator to the
        ///             first item of the given CArray instance.
        /// @dsphinx{TCArray - begin(), FUNC_SW_VFC_C_ARRAY_BEGIN, closed, REQ_SW_VFC_C_ARRAY}
        /// @return  returns pointer
        /// @author  dhn1kor
        //---------------------------------------------------------------------
        iterator begin();

        //---------------------------------------------------------------------
        /// Returns const pointer to the first stored element.
        /// @dspecref{193}
        /// @return  returns const pointer
        /// @author  dhn1kor
        //---------------------------------------------------------------------
        const_iterator begin() const;


        //---------------------------------------------------------------------
        /// Returns pointer after the last stored element.
        /// @dspec{194} The SW component "vfc" shall return an iterator after the
        ///             last item of the given CArray instance.
        /// @dsphinx{TCArray - end(), FUNC_SW_VFC_C_ARRAY_END, closed, REQ_SW_VFC_C_ARRAY}
        /// @return  returns  pointer
        /// @author  dhn1kor
        //---------------------------------------------------------------------
        iterator end();

        //---------------------------------------------------------------------
        /// Returns const pointer after the last stored element.
        /// @dspecref{194}
        /// @return  returns const pointer
        /// @author  dhn1kor
        //---------------------------------------------------------------------
        const_iterator end() const;


        //---------------------------------------------------------------------
        /// Returns pointer after the last stored element.
        /// @dspec{195} The SW component "vfc" shall return the reverse iterator
        ///             to the last item of the given CArray instance.
        /// @dsphinx{TCArray - rbegin(), FUNC_SW_VFC_C_ARRAY_RBEGIN, closed, REQ_SW_VFC_C_ARRAY}
        /// @return returns pointer
        /// @author dhn1kor
        //---------------------------------------------------------------------
        reverse_iterator rbegin();

        //---------------------------------------------------------------------
        /// Returns const pointer after the last stored element.
        /// @dspecref{195}
        /// @return returns const pointer
        /// @author dhn1kor
        //---------------------------------------------------------------------
        const_reverse_iterator rbegin() const;

        //---------------------------------------------------------------------
        /// Returns pointer to the first stored element.
        /// @dspec{196} The SW component "vfc" shall return the reverse iterator
        ///             to the position before the first item of the given CArray
        ///             instance.
        /// @dsphinx{TCArray - rend(), FUNC_SW_VFC_C_ARRAY_REND, closed, REQ_SW_VFC_C_ARRAY}
        /// @return returns pointer
        /// @author dhn1kor
        //---------------------------------------------------------------------
        reverse_iterator rend();

        //---------------------------------------------------------------------
        /// Returns const pointer to the first stored element.
        /// @dspecref{196}
        /// @return returns const pointer
        /// @author dhn1kor
        //---------------------------------------------------------------------
        const_reverse_iterator rend() const;

        //---------------------------------------------------------------------
        /// Returns a reference to the element at position f_pos in TCArray.
        /// Overloaded for all integral index types : gives static error
        /// when max value is smaller than CapacityValue.
        /// @dspec{191} The SW component "vfc" shall return a reference to an
        ///             item at a given index of a given CArray instance.
        /// @dsphinx{TCArray - subscript operator, FUNC_SW_VFC_C_ARRAY_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_C_ARRAY, REQ_SW_VFC_SECURITY_TESTS}
        /// @tparam IndexType type to use for indexing values
        /// @param f_pos position of element to access
        /// @return returns reference to element at specified position
        /// @author dkn2kor
        /// @note This operator[] is could be declared constexpr for c++14 and higher versions
        //---------------------------------------------------------------------
        template<typename IndexType>
        reference operator[](IndexType f_pos);

        //---------------------------------------------------------------------
        /// Returns a const reference to the element at position f_pos in TCArray.
        /// Overloaded for all integral index types : gives static error
        /// when max value is smaller than CapacityValue.
        /// @dspecref{191}
        /// @tparam IndexType type to use for indexing values
        /// @param f_pos position of element to access
        /// @return returns const reference to element at specified position
        /// @author dkn2kor
        /// @note This operator[] is could be declared constexpr for c++14 and higher versions
        //---------------------------------------------------------------------
        template<typename IndexType>
        const_reference operator[](IndexType f_pos) const;

        //---------------------------------------------------------------------
        /// Returns the number of elements the array can hold
        /// @dspecref{199}
        /// @return returns size of array in elements, not bytes
        /// @author dkn2kor
        //---------------------------------------------------------------------
        constexpr
        size_type capacity() const;

        //---------------------------------------------------------------------
        /// Returns the number of elements the array can hold
        /// Same functionality as capacity(), is there for interface compatibility with std::array
        /// @dspec{198} The SW component "vfc" shall return the current size of the
        ///             given CArray instance.
        /// @dsphinx{TCArray - size(), FUNC_SW_VFC_C_ARRAY_SIZE, closed, REQ_SW_VFC_C_ARRAY}
        /// @return returns size of array in elements, not bytes
        /// @author grs1cob
        //---------------------------------------------------------------------
        constexpr
        size_type size() const;

        //---------------------------------------------------------------------
        /// Returns the number of elements the array can hold
        /// Same functionality as capacity(), is there for interface compatibility with std::array
        /// @dspec{199} The SW component "vfc" shall return the maximum size of the
        ///             given CArray instance.
        /// @dsphinx{TCArray - max_size(), FUNC_SW_VFC_C_ARRAY_MAX_SIZE, closed, REQ_SW_VFC_C_ARRAY}
        /// @return returns size of array in elements, not bytes
        /// @author grs1cob
        //---------------------------------------------------------------------
        constexpr
        size_type max_size() const;

        //---------------------------------------------------------------------
        /// Checks whether the container is empty(Capacity value == 0)
        /// @dspec{197} The SW component "vfc" shall return the boolean value "true" if
        ///             the given CArray instance has a size of 0, otherwise it shall return
        ///             the boolean value "false".
        ///             Note: Currently the case of size 0 is not implemented. Function is
        ///             there for compatibility with other containers.
        /// @dsphinx{TCArray - empty(), FUNC_SW_VFC_C_ARRAY_EMPTY, closed, REQ_SW_VFC_C_ARRAY}
        /// @return returns true if container is empty, else it returns false
        /// @note For the non-specialized base template class the value is always false(because Capacity value cannot be 0)
        /// @author grs1cob
        //---------------------------------------------------------------------
        constexpr
        bool empty() const;

    public:

        //This Datastructure is made Public as no constuctors are used
        //for member initialization.The reason being the possibility to
        //initialize at compile time shall be kept like with plain C
        //arrays because only then the code is ROMable.
        ValueType m_value[ArraySize]; ///<    internal Datastructure.
    };



    //aliases for multi-dimensional TCArrays

    //=============================================================================
    //  TCArray2d<>
    //-----------------------------------------------------------------------------
    /// TCArray2d is a simple wrapper for a multi-dimensional c-array for cases
    /// where the TFixedVector is too big.
    /// @par Description:
    /// A template class representing a TCArray.
    /// @tparam ValueType       DataType to be stored
    /// @tparam Dim1            Capacity of the first Array (1st dimension)
    /// @tparam Dim2            Capacity of the second Array (2nd dimension)
    //=============================================================================
    template <typename ValueType, vfc::int32_t Dim1, vfc::int32_t Dim2>
    using TCArray2d = TCArray<TCArray<ValueType, Dim2>, Dim1>;

    //=============================================================================
    //  TCArray3d<>
    //-----------------------------------------------------------------------------
    /// TCArray3d is a simple wrapper for a multi-dimensional c-array for cases
    /// where the TFixedVector is too big.
    /// @par Description:
    /// A template class representing a TCArray.
    /// @tparam ValueType       DataType to be stored
    /// @tparam Dim1            Capacity of the first Array (1st dimension)
    /// @tparam Dim2            Capacity of the second Array (2nd dimension)
    /// @tparam Dim3            Capacity of the third Array (3rd dimension)
    //=============================================================================
    template <typename ValueType, vfc::int32_t Dim1, vfc::int32_t Dim2, vfc::int32_t Dim3>
    using TCArray3d = TCArray<TCArray<TCArray<ValueType, Dim3>, Dim2>, Dim1>;

    //=============================================================================
    //  TCArray4d<>
    //-----------------------------------------------------------------------------
    /// TCArray4d is a simple wrapper for a multi-dimensional c-array for cases
    /// where the TFixedVector is too big.
    /// @par Description:
    /// A template class representing a TCArray.
    /// @tparam ValueType       DataType to be stored
    /// @tparam Dim1            Capacity of the first Array (1st dimension)
    /// @tparam Dim2            Capacity of the second Array (2nd dimension)
    /// @tparam Dim3            Capacity of the third Array (3rd dimension)
    /// @tparam Dim4            Capacity of the fourth Array (4th dimension)
    //=============================================================================
    template <typename ValueType, vfc::int32_t Dim1, vfc::int32_t Dim2, vfc::int32_t Dim3, vfc::int32_t Dim4>
    using TCArray4d = TCArray<TCArray<TCArray<TCArray<ValueType, Dim4>, Dim3>, Dim2>, Dim1>;

}

#include "vfc/container/vfc_carray.inl"

#endif // RB_VFC_CARRAY_HPP_INCLUDED
