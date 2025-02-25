/// @copyright Copyright (C) 2006-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief TVector4<> class

#ifndef VFC_VEC4_HPP_INCLUDED
#define VFC_VEC4_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"

namespace vfc
{    // namespace vfc opened

    //=========================================================================
    /// @class TVector4
    /// @brief 4-dim vector class.
    /// @tparam ValueType           The type of the data the TVector4 holds
    /// @author zvh2hi
    /// @ingroup vfc_group_geo_linalg
    //=========================================================================

    template <class ValueType>
    class TVector4
    {
    public:
        using value_type = ValueType;

        using iterator = ValueType*;
        using const_iterator = ValueType const*;

    public:
        /// @dspec{1694}    The SW component "vfc" shall construct a 4-dim vector.
        /// @dsphinx{TVector4 - default constructor, FUNC_SW_VFC_GEO_VECTOR4_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_4D_VECTOR}
        TVector4    (void)        {} // PRQA S 2628 # Technical debt L2 id=00c1d2d4dbf1d8244117-9a0f37b7f26e9ddb // PRQA S 4206 # Technical debt L2 id=00c16a2374b2c0504b4f-f3306cf5b7194374

        /// @dspec{1032}    The SW component "vfc" shall construct a 4-dim vector with the given values.
        /// @dsphinx{TVector4 - parametrized constructor all values, FUNC_SW_VFC_GEO_VECTOR4_PARAMETRIZED_CONSTRUCTOR_ALL_VALUES, closed, REQ_SW_VFC_4D_VECTOR}
        /// @param val      Value to initialize elements with
        explicit
        TVector4    (const ValueType& val)    {    set(val);}

        /// @dspecref{1032}
        /// @dsphinx{TVector4 - parametrized constructor each value, FUNC_SW_VFC_GEO_VECTOR4_PARAMETRIZED_CONSTRUCTOR_EACH_VALUE, closed, REQ_SW_VFC_4D_VECTOR}
        /// @param val1     Value to initialize first element
        /// @param val2     Value to initialize second element
        /// @param val3     Value to initialize third element
        /// @param val4     Value to initialize fourth element
        TVector4    (const ValueType& val1, const ValueType& val2, const ValueType& val3, const ValueType& val4 = static_cast<ValueType>(1))    {    set(val1,val2,val3,val4);}

        /// @dspecref{1033}
        /// @dsphinx{TVector4 - default copy constructor, FUNC_SW_VFC_GEO_VECTOR4_DEFAULT_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_4D_VECTOR}
        /// @brief Request default copy constructor for non type-changing copies.
        TVector4    (const TVector4<ValueType>&) = default;

        /// @dspec{1033}        The SW component "vfc" shall construct a 4-dim vector as a copy of a
        ///                     given 4-dim vector with a possibly different data type.
        /// @dsphinx{TVector4 - template copy constructor, FUNC_SW_VFC_GEO_VECTOR4_TEMPLATE_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_4D_VECTOR}
        /// @tparam SourceType  The type of the data the source vector holds
        /// @param  rhs         TVector4 that serves as the source for the new TVector4
        template <class SourceType> explicit
        TVector4    (const TVector4<SourceType>& rhs);

        /// @brief Request default destructor.
        ~TVector4() = default;

        /// @dspec{1035}    The SW component "vfc" shall multiply each entry of the given 4-dim
        ///                 vector by a given scalar value and store the resulting entries in the
        ///                 given vector.
        /// @dsphinx{TVector4 - multiplication assignment operator, FUNC_SW_VFC_GEO_VECTOR4_MULTIPLICATION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_4D_VECTOR}
        /// @param  rhs     Value used for multiplication
        /// @return         Reference to modified TVector4
        TVector4<ValueType>&  operator*= (const ValueType& rhs);

        /// @dspec{1036}    The SW component "vfc" shall divide each entry of the given 4-dim vector
        ///                 by a given scalar value and store the result in the given vector.
        /// @dsphinx{TVector4 - division assignment operator, FUNC_SW_VFC_GEO_VECTOR4_DIVISION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_4D_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @param  rhs     Value used for division
        /// @return         Reference to modified TVector4
        TVector4<ValueType>&  operator/= (const ValueType& rhs);

        /// @dspec{1037}    The SW component "vfc" shall add the first given 4-dim vector and the
        ///                 second given 4-dim vector componentwise and store the result in the first
        ///                 given 4-dim vector.
        /// @dsphinx{TVector4 - addition assignment operator, FUNC_SW_VFC_GEO_VECTOR4_ADDITION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_4D_VECTOR}
        /// @param  rhs     TVector4 that serves as the source of the elementwise addition
        /// @return         Reference to modified TVector4
        TVector4<ValueType>&  operator+= (const TVector4<ValueType>& rhs);

        /// @dspec{1038}    The SW component "vfc" shall subtract the second given 4-dim vector
        ///                 componentwise from the first given 4-dim vector and store the result
        ///                 in the first given 4-dim vector.
        /// @dsphinx{TVector4 - subtraction assignment operator, FUNC_SW_VFC_GEO_VECTOR4_SUBTRACTION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_4D_VECTOR}
        /// @param  rhs     TVector4 that serves as the source of the elementwise substraction
        /// @return         Reference to modified TVector4
        TVector4<ValueType>&  operator-= (const TVector4<ValueType>& rhs);

        /// @dspec{1039}    The SW component "vfc" shall set the entries of the given 4-dim vector
        ///                 to the given values.
        /// @dsphinx{TVector4 - set() each value, FUNC_SW_VFC_GEO_VECTOR4_SET_EACH_VALUE, closed, REQ_SW_VFC_4D_VECTOR}
        /// @param val1     Value to initialize first element
        /// @param val2     Value to initialize second element
        /// @param val3     Value to initialize third element
        /// @param val4     Value to initialize fourth element
        void    set    (    const ValueType& val1, const ValueType& val2, const ValueType& val3, const ValueType& val4);

        /// @dspecref{1039}
        /// @dsphinx{TVector4 - set() set all values, FUNC_SW_VFC_GEO_VECTOR4_SET_ALL_VALUES, closed, REQ_SW_VFC_4D_VECTOR}
        /// @param val      Value to initialize elements with
        void    set    (    const ValueType& val);

        /// @dspec{1040}    The SW component "vfc" shall return a reference to the entry at
        ///                 the given index of the given 4-dim vector.
        /// @dsphinx{TVector4 - const array subscript operator, FUNC_SW_VFC_GEO_VECTOR4_CONST_ARRAY_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_4D_VECTOR}
        /// @param idx      Index of element to access
        /// @return         Const reference to specified element
        const    ValueType&   operator[](int32_t idx)    const;

        /// @dspecref{1040}
        /// @dsphinx{TVector4 - array subscript operator, FUNC_SW_VFC_GEO_VECTOR4_ARRAY_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_4D_VECTOR}
        /// @param idx      Index of element to access
        /// @return         Reference to specified element
        ValueType&            operator[](int32_t idx);

        /// @dspec{1041}    The SW component "vfc" shall return a reference to the first value
        ///                 of the given 4-dim vector.
        /// @dsphinx{TVector4 - const x(), FUNC_SW_VFC_GEO_VECTOR4_CONST_X, closed, REQ_SW_VFC_4D_VECTOR}
        /// @return         Const reference to first element of the TVector4
        const    ValueType&    x(void)    const  {    return m_data[0];}

        /// @dspecref{1041}
        /// @dsphinx{TVector4 - x(), FUNC_SW_VFC_GEO_VECTOR4_X, closed, REQ_SW_VFC_4D_VECTOR}
        /// @return         Reference to first element of the TVector4
        ValueType&             x(void)               {    return m_data[0];} // PRQA S 4024 # Technical debt L2 id=01be996deff11844440b-5f5a43a8b99dedba

        /// @dspec{1042}    The SW component "vfc" shall return a reference to the second value
        ///                 of the given 4-dim vector.
        /// @dsphinx{TVector4 - const y(), FUNC_SW_VFC_GEO_VECTOR4_CONST_Y, closed, REQ_SW_VFC_4D_VECTOR}
        /// @return         Const reference to second element of the TVector4
        const    ValueType&    y(void)    const      {    return m_data[1];}

        /// @dspecref{1042}
        /// @dsphinx{TVector4 - y(), FUNC_SW_VFC_GEO_VECTOR4_Y, closed, REQ_SW_VFC_4D_VECTOR}
        /// @return         Reference to second element of the TVector4
        ValueType&             y(void)               {    return m_data[1];} // PRQA S 4024 # Technical debt L2 id=01bea8a42f0243a64ac2-16b4c9f316648f97

        /// @dspec{1043}    The SW component "vfc" shall return a reference to the third value
        ///                 of the given 4-dim vector.
        /// @dsphinx{TVector4 - const z(), FUNC_SW_VFC_GEO_VECTOR4_CONST_Z, closed, REQ_SW_VFC_4D_VECTOR}
        /// @return         Const reference to third element of the TVector4
        const    ValueType&    z(void)    const      {    return m_data[2];}

        /// @dspecref{1043}
        /// @dsphinx{TVector4 - z(), FUNC_SW_VFC_GEO_VECTOR4_Z, closed, REQ_SW_VFC_4D_VECTOR}
        /// @return         Reference to third element of the TVector4
        ValueType&             z(void)               {    return m_data[2];} // PRQA S 4024 # Technical debt L2 id=01becf4cfba6c2d04607-1f3bf3eec391a30a

        /// @dspec{1044}    The SW component "vfc" shall return a reference to the  fourth value
        ///                 of the given 4-dim vector.
        /// @dsphinx{TVector4 - w() const, FUNC_SW_VFC_GEO_VECTOR4_CONST_W, closed, REQ_SW_VFC_4D_VECTOR}
        /// @return         Const reference to fourth element of the TVector4
        const    ValueType&    w(void)    const      {    return m_data[3];}

        /// @dspecref{1044}
        /// @dsphinx{TVector4 - w(), FUNC_SW_VFC_GEO_VECTOR4_W, closed, REQ_SW_VFC_4D_VECTOR}
        /// @return         Reference to fourth element of the TVector4
        ValueType&             w(void)               {    return m_data[3];} // PRQA S 4024 # Technical debt L2 id=01be0baa8668ecae4b3b-7d49860aba1343ac

        /// @dspec{1045}    The SW component "vfc" shall return an iterator to the first entry
        ///                 of the given 4-dim vector.
        /// @dsphinx{TVector4 - const begin(), FUNC_SW_VFC_GEO_VECTOR4_CONST_BEGIN, closed, REQ_SW_VFC_4D_VECTOR}
        /// @return         Const random-access iterator addressing the first element in the TVector4
        const_iterator  begin   (void) const    {   return m_data;}

        /// @dspecref{1045}
        /// @dsphinx{TVector4 - begin(), FUNC_SW_VFC_GEO_VECTOR4_BEGIN, closed, REQ_SW_VFC_4D_VECTOR}
        /// @return         Random-access iterator addressing the first element in the TVector4
        iterator        begin   (void)          {   return m_data;}

        /// @dspec{1698}    The SW component "vfc" shall return an iterator to the entry after
        ///                 the last entry of the given 4-dim vector.
        /// @dsphinx{TVector4 - const end(), FUNC_SW_VFC_GEO_VECTOR4_CONST_END, closed, REQ_SW_VFC_4D_VECTOR}
        /// @return         Const random-access iterator to the end of the TVector4
        const_iterator  end     (void) const    {   return begin()+4;} // PRQA S 3705 # Technical debt L2 id=00c15f55920fc61e4a15-359e26c0eab061e3

        /// @dspecref{1698}
        /// @dsphinx{TVector4 - end(), FUNC_SW_VFC_GEO_VECTOR4_END, closed, REQ_SW_VFC_4D_VECTOR}
        /// @return         Random-access iterator to the end of the TVector4
        iterator        end     (void)          {   return begin()+4;} // PRQA S 3705 # Technical debt L2 id=00c1b67c7bedb9ab42ff-07a223b4d54a13df

    private:
        TVector4<ValueType>&    divide_assign(const ValueType& rhs, true_t);
        TVector4<ValueType>&    divide_assign(const ValueType& rhs, false_t);

    private:
        ValueType    m_data[4];
    };


    //-------------------------------------------------------------------------
    /// convenience function for generating a 4-dim vector with specified value
    /// type.
    /// @dspec{1695}    The SW component "vfc" shall construct a 4-dim vector with the given
    ///                 values and return the resulting 4-dim vector.
    /// @dsphinx{TVector4 - make_vec(), FUNC_SW_VFC_GEO_VECTOR4_MAKE_VEC, closed, REQ_SW_VFC_4D_VECTOR}
    /// @tparam ValueType    The type of the data the TVector4 holds
    /// @param val1     Value to initialize first element
    /// @param val2     Value to initialize second element
    /// @param val3     Value to initialize third element
    /// @param val4     Value to initialize fourth element
    /// @return         Generated 4-dim TVector4 with specified values
    /// @sa             TVector4
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class ValueType>
    inline
    TVector4<ValueType>    make_vec (const ValueType& val1, const ValueType& val2, const ValueType& val3, const ValueType& val4)
    {
        return TVector4<ValueType>(val1,val2,val3,val4);
    }

    using CVector4i = TVector4<int32_t>;
    using CVector4f = TVector4<float32_t>;
#ifdef VFC_ENABLE_FLOAT64_TYPE
    using CVector4d = TVector4<float64_t>;
#endif


    /// @dspec{1696}    The SW component "vfc" shall multiply each entry of the given 4-dim
    ///                 vector by a given scalar value and return the resulting 4-dim vector.
    /// @dsphinx{TVector4 - multiplication operator value * vector, FUNC_SW_VFC_GEO_VECTOR4_MULTIPLICATION_OPERATOR_VALUE_VECTOR, closed, REQ_SW_VFC_4D_VECTOR}
    /// @param f_scalar Scalar value used to multiply each element value of TVector4.
    /// @param f_vec4   Value to used to multiply each element value of TVector4.
    /// @return         TVector4 value after multiply source TVector4 with scalar.
    template< typename ValueType >
    auto operator*( const ValueType& f_scalar, TVector4<ValueType> f_vec4 ) -> TVector4<ValueType> // PRQA S 2008 # Technical debt L2 id=00c1a86a2615e40d4f07-e933586837f01202
    {
        return f_vec4 *= f_scalar;
    }

    /// @dspecref{1696}
    /// @dsphinx{TVector4 - multiplication operator vector * value, FUNC_SW_VFC_GEO_VECTOR4_MULTIPLICATION_OPERATOR_VECTOR_VALUE, closed, REQ_SW_VFC_4D_VECTOR}
    /// @param f_vec4   TVector4 that serves as the source of the multiplication.
    /// @param f_scalar Scalar value used to multiply each element value of TVector4.
    /// @return         TVector4 value after multiply source TVector4 with scalar.
    template< typename ValueType >
    auto operator*( TVector4<ValueType> f_vec4, const ValueType& f_scalar ) -> TVector4<ValueType> // PRQA S 2008 # Technical debt L2 id=00c1baa8c67339004ca2-a035e72b8e959dce
    {
        return f_vec4 *= f_scalar;
    }

    /// @dspec{1697}    The SW component "vfc" shall divide each entry of the given 4-dim vector
    ///                 by a given scalar value and return the resulting 4-dim vector.
    /// @dsphinx{TVector4 - division operator, FUNC_SW_VFC_GEO_VECTOR4_DIVISION_OPERATOR, closed, REQ_SW_VFC_4D_VECTOR}
    /// @param f_vec4   TVector4 that serves as the source of the division.
    /// @param f_scalar Scalar value used to divide each element value of TVector4.
    /// @return         TVector4 value after dividing source TVector4 with scalar.
    template< typename ValueType >
    auto operator/( TVector4<ValueType> f_vec4, const ValueType& f_scalar ) -> TVector4<ValueType> // PRQA S 2008 # Technical debt L2 id=00c16ae2bcb0bf7d42cd-66cc13d8e9bd0ca1
    {
        return f_vec4 /= f_scalar;
    }

}    // namespace vfc closed

#include "vfc/geo/vfc_vec4.inl"

#endif // VFC_VEC4_HPP_INCLUDED
