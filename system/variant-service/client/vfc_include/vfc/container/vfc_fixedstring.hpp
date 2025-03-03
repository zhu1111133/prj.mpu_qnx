/// @copyright Copyright (C) 2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief fixed size string type for safe usage in a static memory world
/// @author Maharatha Anil Kumar (MS/ESW1-TM-XC)

#ifndef RB_VFC_FIXEDSTRING_HPP_INCLUDED
#define RB_VFC_FIXEDSTRING_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"                    // For VFC data types
#include "vfc/core/vfc_functionattributes.hpp"       // For SoftwareQualificationLevel
#include "vfc/container/vfc_fixedvector.hpp"         // For Fixed Vector

namespace vfc {   // namespace vfc opened

    /// unlike std::npos, vfc::npos is a meta program class to get the value at compile time.
    /// case 1. In substr(), it acts as the end of the string.
    /// case 2. In find(), it acts as the non-existance of the substring.
    using npos = TIntegralConstant<vfc::int32_t, -1>;

    /// @brief TFixedString implementation which is in line with std::string.
    template<vfc::int32_t CapacityValue>
    class TFixedString
    {
    public:
        using assertLevel = typename vfc::attributes::SoftwareQualifiedType<TFixedString>::Asil_B::type_t;
        static_assert(CapacityValue > 0, "The capacityValue of the fixed string must be greater than 0!");

        /// @brief          creates an empty string with size 0.
        /// @dspec{3193}    The SW component "VFC" shall be able to construct a new empty TFixedString instance.
        /// @dsphinx{TFixedString - default constructor, FUNC_SW_VFC_FIXED_STRING_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_STRING}
        TFixedString();

        /// @brief          default destructor.
        ~TFixedString() = default;

        /// @brief          copy constructor with different capacityValue.
        /// @details        copy constructor fails if the given source TFixedString with CapacityValueRhs,
        ///                 is greater than CapacityValue of the given destination TFixedString.
        /// @tparam         CapacityValueRhs is the capacity value of f_other.
        /// @param          f_other is the copy origin having different capacityValue.
        /// @dsphinx{TFixedString - copy constructor different capacity, FUNC_SW_VFC_FIXED_STRING_COPY_CONSTRUCTOR_DIFFERENT_CAPACITY, closed, REQ_SW_VFC_FIXED_STRING}
        template<vfc::int32_t CapacityValueRhs>
        explicit TFixedString(const TFixedString<CapacityValueRhs> & f_source) VFC_NOEXCEPT;

        /// @brief          copy constructor.
        /// @param          f_other is the copy origin.
        /// @dsphinx{TFixedString - copy constructor, FUNC_SW_VFC_FIXED_STRING_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_STRING}
        TFixedString(const TFixedString<CapacityValue> & f_source) VFC_NOEXCEPT;

        /// @brief          move constructor.
        /// @param          f_other is the move origin.
        /// @dspec{3194}    The SW component "VFC" shall be able to construct a new TFixedString
        ///                 instance from given TFixedString instance by moving its contents.
        /// @dsphinx{TFixedString - move constructor, FUNC_SW_VFC_FIXED_STRING_MOVE_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_STRING}
        TFixedString(TFixedString&& f_source) VFC_NOEXCEPT;

        /// @brief          copy assignment operator.
        /// @param          f_source is the copy origin.
        /// @return         reference to self.
        /// @dspec{3195}    The SW component "VFC" shall be able to assign the content of given source
        ///                 TFixedString instance to the given destination TFixedString instance.
        /// @dsphinx{TFixedString - copy assignment operator, FUNC_SW_VFC_FIXED_STRING_COPY_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_FIXED_STRING}
        TFixedString& operator=(const TFixedString& f_source) VFC_NOEXCEPT;

        /// @brief          copy assignment operator with different capacityValue.
        /// @details        copy assignment fails if the given source TFixedString with CapacityValueRhs,
        ///                 is greater than CapacityValue of the given destination
        ///                 TFixedString.
        /// @tparam         CapacityValueRhs is the capacity value of f_other.
        /// @param          f_source is the copy origin having different capacityValue.
        /// @return         reference to self.
        /// @dspecref{3195}
        /// @dsphinx{TFixedString - copy assignment operator different capacity, FUNC_SW_VFC_FIXED_STRING_ASSIGNMENT_OPERATOR_DIFFERENT_CAPACITY, closed, REQ_SW_VFC_FIXED_STRING}
        template<vfc::int32_t CapacityValueRhs>
        TFixedString& operator=(const TFixedString< CapacityValueRhs >& f_source) VFC_NOEXCEPT;

        /// @brief          move assignment operator.
        /// @param          f_source is the move origin
        /// @return         reference to self.
        /// @dspec{3196}    The SW component "VFC" shall be able to move the content of the given
        ///                 source TFixedString instance to the given destination TFixedString instance.
        /// @dsphinx{TFixedString - move assignment operator, FUNC_SW_VFC_FIXED_STRING_MOVE_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_FIXED_STRING}
        TFixedString& operator=(TFixedString&& f_source) VFC_NOEXCEPT;

        /// @brief          conversion constructor for char array with compile time check if
        ///                 the array size is less than or equal to the string capacityValue.
        /// @tparam         strSize is the implicit template parameter for the char array size.
        /// @param          f_other is the char array.
        /// @note           if the array is not zero-terminated, the last value will be overwritten with 0.
        /// @code
        ///                 vfc::TFixedString<6> testArr{"STRING"};
        /// @endcode
        /// @dspec{3197}    The SW component "VFC" shall be able to convert a given char array type to TFixedString type.
        /// @dsphinx{TFixedString - conversion constructor, FUNC_SW_VFC_FIXED_STRING_CONVERSION_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_STRING}
        template<vfc::int32_t strSize>
        explicit TFixedString(const vfc::char_t (&f_other)[strSize]) VFC_NOEXCEPT;

        /// @brief          copy assignment .Assigns a char array to string with compile time check 
        ///                 if the array size is less than or equal to the string capacityValue.
        /// @note           if the array is not zero-terminated, the last value will be overwritten with 0.
        /// @tparam         strSize is the implicit template parameter for the char array size.
        /// @param          f_rhs is the char array.
        /// @return         reference to self.
        /// @code
        ///                 vfc::char_t str[6] = {'S', 'T', 'R', 'I', 'N', 'G'};
        ///                 vfc::TFixedString<6> testArr{};
        ///                 testArr = str;
        /// @endcode
        /// @dspec{3198}    The SW component "VFC" shall be able to copy the content of given
        ///                 char array to the given source TFixedString instance.
        /// @dsphinx{TFixedString - copy assignment, FUNC_SW_VFC_FIXED_STRING_COPY_ASSIGNMENT, closed, REQ_SW_VFC_FIXED_STRING}
        template<vfc::int32_t strSize>
        TFixedString& operator=(const vfc::char_t (&f_rhs)[strSize]) VFC_NOEXCEPT;

        /// @brief          concatenation of two self type TFixedString.
        /// @tparam         CapacityValueRhs is the capacity value of f_other.
        /// @param          f_other is the TFixedString to concatenate TFixedString having different capacityValue.
        /// @return         reference to self.
        /// @pre            size of other TFixedString and given destination TFixedString must be less than capacity
        ///                 of the given destination TFixedString.
        /// @dspec{3199}    The SW component "VFC" shall be able to append the content of other TFixedString
        ///                 instance in the given destination TFixedString instance.
        /// @dsphinx{TFixedString - string concatenate, FUNC_SW_VFC_FIXED_STRING_CONCATENATE, closed, REQ_SW_VFC_FIXED_STRING}
        template<vfc::int32_t CapacityValueRhs>
        TFixedString& operator+=(const TFixedString<CapacityValueRhs>& f_other);

        /// @brief          access operator can access all the positions of the TFixedString.
        /// @param          f_pos Key to be looked up.
        /// @return         a constant reference to the index of char array of self type.
        /// @pre            f_pos must be less than size of the given TFixedString and greater than or equal to `0`.
        /// @dspec{4000}    The SW component "vfc" shall return a reference to an item at a given
        ///                 index of a given TFixedString instance.
        /// @dsphinx{TFixedString - constant subscript operator, FUNC_SW_VFC_FIXED_STRING_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_FIXED_STRING}
        auto operator[](vfc::int32_t f_pos) const -> const vfc::char_t&;

        /// @brief          access operator can access all the positions of the TFixedString.
        /// @param          f_pos Key to be looked up.
        /// @return         a reference to the index of char array of self type.
        /// @pre            f_pos must be less than size of the given TFixedString and greater than or equal to `0`.
        /// @dspecref{4000}
        auto operator[](vfc::int32_t f_pos) -> vfc::char_t&;

        /// @brief          compares two TFixedString with different capacityValue.
        /// @tparam         CapacityValueRhs is the capacity value of f_other.
        /// @param          f_other is the TFixedString having different capacityValue to compare with self type.
        /// @return         an integer < 0 if the self type TFixedString is less than f_other TFixedString,
        ///                 0 if both TFixedStrings are equal and an integer > 0, if the self type TFixedString
        ///                 is greater than f_other TFixedString.
        /// @dspec{4001}    The SW component "VFC" shall be able to compare the content of the left-hand-side
        ///                 TFixedString instance with the right-hand-side TFixedString instance.
        ///                 case 1. It shall return 0 if both TFixedStrings are equal.
        ///                 case 2. It shall return positive value, if right-hand-side TFixedString instance is greater
        ///                         than left-hand-side TFixedString instance.
        ///                 case 3. It shall return negative value, if right-hand-side TFixedString instance is less than
        ///                         left-hand-side TFixedString instance.
        /// @dsphinx{TFixedString - compare(), FUNC_SW_VFC_FIXED_STRING_COMPARE, closed, REQ_SW_VFC_FIXED_STRING}
        template<vfc::int32_t CapacityValueRhs>
        auto compare(const TFixedString<CapacityValueRhs> &f_other) const VFC_NOEXCEPT -> vfc::int32_t;

        /// @brief          create a substring from source TFixedString.
        /// @details        Returns a substring [pos, pos+count). If the requested substring lasts past 
        ///                 the end of the string, or if count == npos, the returned substring is [pos, size()).
        /// @param          f_pos position of the first character to include.
        /// @param          f_count length of the substring. If f_count is npos::value,it means until end of
        ///                 the string.
        /// @return         TFixedString containing the substring [pos, pos+count) or [pos, size()).
        /// @dspec{4002}    The SW component "VFC" shall be able to return a substring instance from given
        ///                 starting position to the given end position in the given source TFixedString.
        /// @dsphinx{TFixedString - substr(), FUNC_SW_VFC_FIXED_STRING_SUBSTR, closed, REQ_SW_VFC_FIXED_STRING}
        auto substr(vfc::int32_t f_pos = 0, vfc::int32_t f_count = npos::value) const -> TFixedString;

        /// @brief          create a substring from source TFixedString.
        /// @details        Returns a substring [pos, pos+SubstringCapacity). If the requested substring lasts past
        ///                 the end of the string, the returned substring is [pos, size()).
        /// @tparam         SubstringCapacity is the capacity value of substring.
        /// @param          f_pos position of the first character to include.
        /// @return         TFixedString<SubstringCapacity> containing the substring [pos, pos+SubstringCapacity)
        ///                 or [pos, size()).
        /// @dspecref{4002}
        /// @dsphinx{TFixedString - substr(), FUNC_SW_VFC_FIXED_STRING_SUBSTR_WITH_TEMPLATE, closed, REQ_SW_VFC_FIXED_STRING}
        template<vfc::int32_t SubstringCapacity>
        auto substr(vfc::int32_t f_pos = 0) const -> TFixedString<SubstringCapacity>;

        /// @brief          find position of substring in source TFixedString.
        /// @param          f_subStr sub-string to be searched.
        /// @param          f_pos initial position from where the string search is to begin.
        /// @return         The function returns the index of the first occurrence of sub-string, 
        ///                 if the sub-string is not found it returns npos.
        /// @dspec{4003}    The SW component "VFC" shall search the first occurrence of the substring
        ///                 from given starting position in the source TFixedString. It returns the index of
        ///                 first occurrence of sub-string.
        /// @dsphinx{TFixedString - find(), FUNC_SW_VFC_FIXED_STRING_FIND, closed, REQ_SW_VFC_FIXED_STRING}
        template<vfc::int32_t CapacityValueSubStr>
        auto find( const TFixedString<CapacityValueSubStr>&
            f_subStr, vfc::int32_t f_pos = 0 ) const VFC_NOEXCEPT -> vfc::int32_t;

        /// @brief          converts a string to a constant character pointer.The returned character pointer
        ///                 will be 0 terminated and suitable for C interfaces that require 0 termination.
        /// @return         a constant pointer to the char array of self.
        /// @dspec{4004}    The SW component "VFC" shall return a character pointer pointing to the
        ///                 `0th` index of the given TFixedString.
        /// @dsphinx{TFixedString - c_str(), FUNC_SW_VFC_FIXED_STRING_CSTR, closed, REQ_SW_VFC_FIXED_STRING}
        auto c_str() const VFC_NOEXCEPT -> const vfc::char_t*;

        /// @brief          calculate length of the TFixedString.
        /// @return         the number of characters stored in the string.
        /// @dspec{4005}    The SW component "VFC" shall return length of the given TFixedString instance.
        /// @dsphinx{TFixedString - size(), FUNC_SW_VFC_FIXED_STRING_SIZE, closed, REQ_SW_VFC_FIXED_STRING}
        auto size() const VFC_NOEXCEPT -> vfc::int32_t;

        /// @brief          checks maximum capacityValue of the TFixedString.
        /// @return         the maximum number of characters that can be stored in the TFixedString.
        /// @dspec{4006}    The SW component "vfc" shall return its currently allocated
        ///                 size of the TFixedString instance.
        /// @dsphinx{TFixedString - capacity(), FUNC_SW_VFC_FIXED_STRING_CAPACITY, closed, REQ_SW_VFC_FIXED_STRING}
        constexpr auto capacity() const VFC_NOEXCEPT -> vfc::int32_t;

        /// @brief          checks whether the TFixedString is empty.
        /// @return         true if this TFixedString has zero elements, otherwise return false.
        /// @dspec{4007}    The SW component "VFC" shall be able to check if the TFixedString instance has no
        ///                 elements. It shall return boolean value "true" if TFixedString is empty otherwise
        ///                 return boolean value "false".
        /// @dsphinx{TFixedString - empty(), FUNC_SW_VFC_FIXED_STRING_EMPTY, closed, REQ_SW_VFC_FIXED_STRING}
        constexpr bool empty() const VFC_NOEXCEPT;

        /// @brief          checks whether the TFixedString is full.
        /// @return         true if size of the TFixedString is 0, otherwise false.
        /// @dspec{4008}    The SW component "vfc" shall return the boolean value "true" if the given TFixedString
        ///                 instance is full otherwise it shall return the boolean value "false".
        /// @dsphinx{TFixedString - isFull(), FUNC_SW_VFC_FIXED_STRING_ISFULL, closed, REQ_SW_VFC_FIXED_STRING}
        constexpr bool isFull() const VFC_NOEXCEPT;

        /// @brief          checks whether the TFixedString is not full.
        /// @return         true if the TFixedstring can still hold additional elements, otherwise false.
        /// @dspec{4009}    The SW component "vfc" shall return the boolean value "true" if the given TFixedString
        ///                 instance is not full otherwise it shall return the boolean value "false".
        /// @dsphinx{TFixedString - notFull(), FUNC_SW_VFC_FIXED_STRING_NOTFULL, closed, REQ_SW_VFC_FIXED_STRING}
        constexpr bool notFull() const VFC_NOEXCEPT;

        /// @brief          removes all characters from the string.
        /// @dspec{4010}    The SW component "VFC" shall be able to clear the given TFixedString instance.
        /// @dsphinx{TFixedString - clear(), FUNC_SW_VFC_FIXED_STRING_CLEAR, closed, REQ_SW_VFC_FIXED_STRING}
        void clear() VFC_NOEXCEPT;

    private:
        /// @brief          append two TFixedstring with different capacityValue.
        /// @tparam         CapacityValueRhs is the capacity value of f_other.
        /// @param          f_other is the TFixedString having different capacityValue.
        /// @return         reference to self
        template<vfc::int32_t CapacityValueRhs>
        auto append(const TFixedString<CapacityValueRhs> &f_other) -> TFixedString&;

        vfc::TFixedVector<vfc::char_t, CapacityValue+1> m_rawstring{};

        template<vfc::int32_t CapacityValueSubStr>
        // qacpp-2107-R2: Friend Declaration needed for limited, specific access to members.
        friend class TFixedString; // PRQA S 2107 # R2
    };

    /// @brief         Checks if f_lhs is equals to f_rhs TFixedString.
    /// @tparam        CapacityValueLhs is the capacity value of f_lhs.
    /// @tparam        CapacityValueRhs is the capacity value of f_rhs.
    /// @param         f_lhs is the left TFixedString.
    /// @param         f_rhs is the right TFixedString.
    /// @return        true if both TFixedStrings are equal, otherwise false.
    /// @dspec{4011}   The SW component "VFC" shall be able to check equality of two same type
    ///                TFixedString instances. It shall return boolean value "true" if two TFixedString are equal
    ///                otherwise return boolean value "false".
    /// @dsphinx{TFixedString - operator==(), FUNC_SW_VFC_FIXED_STRING_OPERATOR_EQUAL, closed, REQ_SW_VFC_FIXED_STRING}
    template<vfc::int32_t CapacityValueLhs, vfc::int32_t CapacityValueRhs>
    inline bool operator==(const TFixedString<CapacityValueLhs>& f_lhs, const TFixedString<CapacityValueRhs>& f_rhs);

    /// @brief         Checks if f_lhs is not equals to f_rhs TFixedString.
    /// @tparam        CapacityValueLhs is the capacity value of f_lhs.
    /// @tparam        CapacityValueRhs is the capacity value of f_rhs.
    /// @param         f_lhs is the left TFixedString.
    /// @param         f_rhs is the right TFixedString.
    /// @return        true if both TFixedStrings are not equal, otherwise false.
    /// @dspec{4012}   The SW component "VFC" shall be able to check equality of two same type
    ///                TFixedString instances. It shall return boolean value "true" if FixedStrings are not
    ///                equal otherwise return boolean value "false".
    /// @dsphinx{TFixedString - operator!=(), FUNC_SW_VFC_FIXED_STRING_OPERATOR_NOT_EQUAL, closed, REQ_SW_VFC_FIXED_STRING}
    template<vfc::int32_t CapacityValueLhs, vfc::int32_t CapacityValueRhs>
    inline bool operator!=(const TFixedString<CapacityValueLhs>& f_lhs, const TFixedString<CapacityValueRhs>& f_rhs);

    /// @brief         Checks if f_lhs is less than f_rhs TFixedString, in lexicographical order.
    /// @tparam        CapacityValueLhs is the capacity value of f_lhs.
    /// @tparam        CapacityValueRhs is the capacity value of f_rhs.
    /// @param         f_lhs is the left TFixedString.
    /// @param         f_rhs is the right TFixedString.
    /// @return        true if f_lhs TFixedString is less than f_rhs TFixedString, otherwise false.
    /// @dspec{4013}   The SW component "VFC" shall be able to compare of two same type
    ///                TFixedString instances. It shall return boolean value "true" if f_lhs is
    ///                less than f_rhs otherwise return false.
    /// @dsphinx{TFixedString - operator<(), FUNC_SW_VFC_FIXED_STRING_OPERATOR_LESS_THAN, closed, REQ_SW_VFC_FIXED_STRING}
    template<vfc::int32_t CapacityValueLhs, vfc::int32_t CapacityValueRhs>
    inline bool operator<(const TFixedString<CapacityValueLhs>& f_lhs, const TFixedString<CapacityValueRhs>& f_rhs);
}   // namespace vfc closed

#include "vfc/container/vfc_fixedstring.inl"
#endif // RB_VFC_FIXEDSTRING_HPP_INCLUDED
