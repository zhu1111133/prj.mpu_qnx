/// @copyright Copyright (C) 2006-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief TVector3<> class

#ifndef VFC_VEC3_HPP_INCLUDED
#define VFC_VEC3_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"

namespace vfc
{    // namespace vfc opened

    //=========================================================================
    /// @class TVector3
    /// @brief 3-dim vector class.
    /// @tparam ValueType           The type of the data the TVector3 holds
    /// @author zvh2hi
    /// @ingroup vfc_group_geo_linalg
    //=========================================================================

    template <class ValueType>
    class TVector3
    {
    public:
        using iterator = ValueType*;
        using const_iterator = ValueType const*;

        using value_type = ValueType;

    public:
        /// @dspec{579}     The SW component "vfc" shall construct a 3-dim vector.
        /// @dsphinx{TVector3 - default constructor, FUNC_SW_VFC_GEO_VECTOR3_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_3D_VECTOR}
        TVector3    (void) = default;

        /// @dspec{1687}    The SW component "vfc" shall construct a 3-dim vector with
        ///                 the given values.
        /// @dsphinx{TVector3 - parametrized constructor all values, FUNC_SW_VFC_GEO_VECTOR3_PARAMETRIZED_CONSTRUCTOR_ALL_VALUES, closed, REQ_SW_VFC_3D_VECTOR}
        /// @param val      Value to initialize elements with
        explicit
        TVector3    (const ValueType& val) : m_data{val, val, val} {}

        /// @dspecref{1687}
        /// @dsphinx{TVector3 - parametrized constructor each value, FUNC_SW_VFC_GEO_VECTOR3_PARAMETRIZED_CONSTRUCTOR_EACH_VALUE, closed, REQ_SW_VFC_3D_VECTOR}
        /// @param val1     Value to initialize first element
        /// @param val2     Value to initialize second element
        /// @param val3     Value to initialize third element
        TVector3    (const ValueType& val1, const ValueType& val2, const ValueType& val3) : m_data{val1, val2, val3} {}

        /// @dspecref{580}
        /// @dsphinx{TVector3 - default copy constructor, FUNC_SW_VFC_GEO_VECTOR3_DEFAULT_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_3D_VECTOR}
        /// @brief Request default copy constructor for non type-changing copies.
        TVector3    (const TVector3<ValueType>&) = default;

        /// @dspec{580}         The SW component "vfc" shall construct a 3-dim vector as a copy of a
        ///                     given 3-dim vector with a possibly different data type.
        /// @dsphinx{TVector3 - template copy constructor, FUNC_SW_VFC_GEO_VECTOR3_TEMPLATE_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_3D_VECTOR}
        /// @tparam SourceType  The type of the data the source vector holds
        /// @param  rhs         TVector3 that serves as the source for the new TVector3
        template <class SourceType>    explicit
        TVector3    (const TVector3<SourceType>& rhs);

        /// @brief Request default destructor.
        ~TVector3() = default;

        /// @dspec{997}         The SW component "vfc" shall multiply each entry of the given 3-dim
        ///                     vector by a given scalar value and store the resulting entries in the
        ///                     given vector.
        /// @dsphinx{TVector3 - multiplication assignment operator, FUNC_SW_VFC_GEO_VECTOR3_MULTIPLICATION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_3D_VECTOR}
        /// @param  rhs         Value used for multiplication
        /// @return             Reference to modified TVector3
        TVector3<ValueType>&    operator*= (const ValueType& rhs);

        /// @dspec{996}         The SW component "vfc" shall divide each entry of the given 3-dim vector
        ///                     by a given scalar value and store the resulting entries in the given vector.
        /// @dsphinx{TVector3 - division assignment operator, FUNC_SW_VFC_GEO_VECTOR3_DIVISION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_3D_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @param  rhs         Value used for division
        /// @return             Reference to modified TVector3
        TVector3<ValueType>&    operator/= (const ValueType& rhs);

        /// @dspec{995}         The SW component "vfc" shall add the first given 3-dim vector and the
        ///                     second given 3-dim vector componentwise and store the result in the first
        ///                     given 3-dim vector.
        /// @dsphinx{TVector3 - addition assignment operator, FUNC_SW_VFC_GEO_VECTOR3_ADDITION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_3D_VECTOR}
        /// @param  rhs         TVector3 that serves as the source of the elementwise addition
        /// @return             Reference to modified TVector3
        TVector3<ValueType>&    operator+= (const TVector3<ValueType>& rhs);

        /// @dspec{994}         The SW component "vfc" shall subtract the second given 3-dim vector
        ///                     componentwise from the first given 3-dim vector  and store the result
        ///                     in the first given 3-dim vector.
        /// @dsphinx{TVector3 - subtraction assignment operator, FUNC_SW_VFC_GEO_VECTOR3_SUBTRACTION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_3D_VECTOR}
        /// @param  rhs         TVector3 that serves as the source of the elementwise substraction
        /// @return             Reference to modified TVector3
        TVector3<ValueType>&    operator-= (const TVector3<ValueType>& rhs);

        /// @dspec{993}         The SW component "vfc" shall set the entries of the given 3-dim vector
        ///                     to the given values.
        /// @dsphinx{TVector3 - set() each value, FUNC_SW_VFC_GEO_VECTOR3_SET_EACH_VALUE, closed, REQ_SW_VFC_3D_VECTOR}
        /// @param val1         Value to initialize first element
        /// @param val2         Value to initialize second element
        /// @param val3         Value to initialize third element
        void    set    (const ValueType& val1, const ValueType& val2, const ValueType& val3);

        /// @dspecref{993}
        /// @dsphinx{TVector3 - set() set all values, FUNC_SW_VFC_GEO_VECTOR3_SET_ALL_VALUES, closed, REQ_SW_VFC_3D_VECTOR}
        /// @param val          Value to initialize elements with
        void    set    (const ValueType& val);

        /// @dspec{992}         The SW component "vfc" shall return a reference to the entry at the given
        ///                     index of the given 3-dim vector.
        /// @dsphinx{TVector3 - const array subscript operator, FUNC_SW_VFC_GEO_VECTOR3_CONST_ARRAY_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_3D_VECTOR}
        /// @param idx          Index of element to access
        /// @return             Const reference to specified element
        const    ValueType&     operator[](int32_t idx)    const;

        /// @dspecref{992}
        /// @dsphinx{TVector3 - array subscript operator, FUNC_SW_VFC_GEO_VECTOR3_ARRAY_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_3D_VECTOR}
        /// @param idx          Index of element to access
        /// @return             Reference to specified element
        ValueType&              operator[](int32_t idx);

        /// @dspec{991}         The SW component "vfc" shall return a reference to the first value of
        ///                     the given 3-dim vector.
        /// @dsphinx{TVector3 - const x(), FUNC_SW_VFC_GEO_VECTOR3_CONST_X, closed, REQ_SW_VFC_3D_VECTOR}
        /// @return             Const reference to first element of the TVector3
        const    ValueType&    x(void)    const    {    return m_data[0];}

        /// @dspecref{991}
        /// @dsphinx{TVector3 - x(), FUNC_SW_VFC_GEO_VECTOR3_X, closed, REQ_SW_VFC_3D_VECTOR}
        /// @return             Reference to first element of the TVector3
        ValueType&             x(void)            {    return m_data[0];} // PRQA S 4024 # Technical debt L2 id=01bed5f0d3bc7f744c42-5f5a43a8b99dedba

        /// @dspec{990}         The SW component "vfc" shall return a reference to the second value of
        ///                     the given 3-dim vector.
        /// @dsphinx{TVector3 - const y(), FUNC_SW_VFC_GEO_VECTOR3_CONST_Y, closed, REQ_SW_VFC_3D_VECTOR}
        /// @return             Const reference to second element of the TVector3
        const    ValueType&    y(void)    const    {    return m_data[1];}

        /// @dspecref{990}
        /// @dsphinx{TVector3 - y(), FUNC_SW_VFC_GEO_VECTOR3_Y, closed, REQ_SW_VFC_3D_VECTOR}
        /// @return             Reference to second element of the TVector3
        ValueType&             y(void)            {    return m_data[1];} // PRQA S 4024 # Technical debt L2 id=01be4538012d823b4f8b-16b4c9f316648f97

        /// @dspec{1008}        The SW component "vfc" shall return a reference to the third value of
        ///                     the given 3-dim vector.
        /// @dsphinx{TVector3 - const z(), FUNC_SW_VFC_GEO_VECTOR3_CONST_Z, closed, REQ_SW_VFC_3D_VECTOR}
        /// @return             Const reference to third element of the TVector3
        const    ValueType&    z(void)    const    {    return m_data[2];}

        /// @dspecref{1008}
        /// @dsphinx{TVector3 - z(), FUNC_SW_VFC_GEO_VECTOR3_Z, closed, REQ_SW_VFC_3D_VECTOR}
        /// @return             Reference to third element of the TVector3
        ValueType&             z(void)            {    return m_data[2];} // PRQA S 4024 # Technical debt L2 id=01bed9d4c6aec21846e1-1f3bf3eec391a30a

        /// @dspec{1007}        The SW component "vfc" shall return an iterator to the first entry of
        ///                     the given 3-dim vector.
        /// @dsphinx{TVector3 - const begin(), FUNC_SW_VFC_GEO_VECTOR3_CONST_BEGIN, closed, REQ_SW_VFC_3D_VECTOR}
        /// @return             Const random-access iterator addressing the first element in the TVector3
        const_iterator  begin   (void) const    {   return m_data;}

        /// @dspecref{1007}
        /// @dsphinx{TVector3 - begin(), FUNC_SW_VFC_GEO_VECTOR3_BEGIN, closed, REQ_SW_VFC_3D_VECTOR}
        /// @return             Random-access iterator addressing the first element in the TVector3
        iterator        begin   (void)          {   return m_data;}

        /// @dspec{1691}        The SW component "vfc" shall return an iterator to the entry after the
        ///                     last entry of the given 3-dim vector.
        /// @dsphinx{TVector3 - const end(), FUNC_SW_VFC_GEO_VECTOR3_CONST_END, closed, REQ_SW_VFC_3D_VECTOR}
        /// @return             Const random-access iterator to the end of the TVector3
        const_iterator  end     (void) const    {   return begin()+3;} // PRQA S 3705 # Technical debt L2 id=00c1880d20e3bf5a4d4a-f6fd1a9d445a2cc8

        /// @dspecref{1691}
        /// @dsphinx{TVector3 - end(), FUNC_SW_VFC_GEO_VECTOR3_END, closed, REQ_SW_VFC_3D_VECTOR}
        /// @return             Random-access iterator to the end of the TVector3
        iterator        end     (void)          {   return begin()+3;} // PRQA S 3705 # Technical debt L2 id=00c1a71fed7e737a41e4-337feedb18cc490a

    private:
        TVector3<ValueType>&    divide_assign(const ValueType& rhs, true_t);
        TVector3<ValueType>&    divide_assign(const ValueType& rhs, false_t);

    private:
        ValueType    m_data[3];
    };

    //-------------------------------------------------------------------------
    /// convenience function for generating a 3-dim vector with specified value
    /// type.
    /// @dspec{1688}    The SW component "vfc" shall construct a 3-dim vector with the
    ///                 given values and return the resulting 3-dim vector.
    /// @dsphinx{TVector3 - make_vec(), FUNC_SW_VFC_GEO_VECTOR3_MAKE_VEC, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType    The type of the data the TVector3 holds
    /// @param val1     Value to initialize first element
    /// @param val2     Value to initialize second element
    /// @param val3     Value to initialize third element
    /// @return         Generated 3-dim TVector3 with specified values
    /// @sa             TVector3
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class ValueType>
    inline
    TVector3<ValueType>    make_vec (const ValueType& val1, const ValueType& val2, const ValueType& val3)
    {
        return TVector3<ValueType>(val1,val2,val3);
    }

    using CVector3i = TVector3<int32_t>;
    using CVector3f = TVector3<float32_t>;
#ifdef VFC_ENABLE_FLOAT64_TYPE
    using CVector3d = TVector3<float64_t>;
#endif


    /// @dspec{1689}    The SW component "vfc" shall multiply each entry of the given 3-dim
    ///                 vector by a given scalar value and return the resulting 3-dim vector.
    /// @dsphinx{TVector3 - multiplication operator value * vector, FUNC_SW_VFC_GEO_VECTOR3_MULTIPLICATION_OPERATOR_VALUE_VECTOR, closed, REQ_SW_VFC_3D_VECTOR}
    /// @param f_scalar Scalar value used to multiply each element value of TVector3.
    /// @param f_vec3   Value to used to multiply each element value of TVector3.
    /// @return         TVector3 value after multiply source TVector3 with scalar.
    template< typename ValueType >
    auto operator*( const ValueType& f_scalar, TVector3<ValueType> f_vec3 ) -> TVector3<ValueType> // PRQA S 2008 # Technical debt L2 id=00c1b26ef877c30f473a-dbce1459b9393506
    {
        return f_vec3 *= f_scalar;
    }

    /// @dspecref{1689}
    /// @dsphinx{TVector3 - multiplication operator vector * value, FUNC_SW_VFC_GEO_VECTOR3_MULTIPLICATION_OPERATOR_VECTOR_VALUE, closed, REQ_SW_VFC_3D_VECTOR}
    /// @param f_vec3   TVector3 that serves as the source of the multiplication.
    /// @param f_scalar Scalar value used to multiply each element value of TVector3.
    /// @return         TVector3 value after multiply source TVector3 with scalar.
    template< typename ValueType >
    auto operator*( TVector3<ValueType> f_vec3, const ValueType& f_scalar ) -> TVector3<ValueType> // PRQA S 2008 # Technical debt L2 id=00c16b707efccf31406a-dd54ef4d4bd5d66c
    {
        return f_vec3 *= f_scalar;
    }

    /// @dspec{1690}    The SW component "vfc" shall divide each entry of the given 3-dim vector
    ///                 by a given scalar value and return the resulting 3-dim vector.
    /// @dsphinx{TVector3 - division operator, FUNC_SW_VFC_GEO_VECTOR3_DIVISION_OPERATOR, closed, REQ_SW_VFC_3D_VECTOR}
    /// @param f_vec3   TVector3 that serves as the source of the division.
    /// @param f_scalar Scalar value used to divide each element value of TVector3.
    /// @return         TVector3 value after dividing source TVector3 with scalar.
    template< typename ValueType >
    auto operator/( TVector3<ValueType> f_vec3, const ValueType& f_scalar ) -> TVector3<ValueType> // PRQA S 2008 # Technical debt L2 id=00c1c8721cef1bed4cbf-652e3236f8c785ab
    {
        return f_vec3 /= f_scalar;
    }

}    // namespace vfc closed

#include "vfc/geo/vfc_vec3.inl"

#endif // VFC_VEC3_HPP_INCLUDED
