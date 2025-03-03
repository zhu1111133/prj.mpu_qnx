/// @copyright Copyright (C) 2006-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief TVector2<> class

#ifndef VFC_VEC2_HPP_INCLUDED
#define VFC_VEC2_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"

namespace vfc
{    // namespace vfc opened

    //=========================================================================
    /// @class TVector2
    /// @brief 2-dim vector class.
    /// @tparam ValueType           The type of the data the TVector2 holds
    /// @author zvh2hi
    /// @ingroup vfc_group_geo_linalg
    //=========================================================================

    template <class ValueType>
    class TVector2
    {
    public:
        using iterator = ValueType*;
        using const_iterator = ValueType const*;

        using value_type = ValueType;

    public:
        /// @dspec{1681}    The SW component "vfc" shall construct a 2-dim vector.
        /// @dsphinx{TVector2 - default constructor, FUNC_SW_VFC_GEO_VECTOR2_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_2D_VECTOR}
        TVector2    (void) = default;

        /// @dspec{568}     The SW component "vfc" shall construct a 2-dim vector with the given values.
        /// @dsphinx{TVector2 - parametrized constructor all values, FUNC_SW_VFC_GEO_VECTOR2_PARAMETRIZED_CONSTRUCTOR_ALL_VALUES, closed, REQ_SW_VFC_2D_VECTOR}
        /// @param val      Value to initialize elements with
        explicit
        TVector2    (const ValueType& val) : m_data{val, val} {}

        /// @dspecref{568}
        /// @dsphinx{TVector2 - parametrized constructor each value, FUNC_SW_VFC_GEO_VECTOR2_PARAMETRIZED_CONSTRUCTOR_EACH_VALUE, closed, REQ_SW_VFC_2D_VECTOR}
        /// @param val1     Value to initialize first element
        /// @param val2     Value to initialize second element
        TVector2    (const ValueType& val1, const ValueType& val2) : m_data{val1, val2} {}

        /// @dspecref{569}
        /// @dsphinx{TVector2 - default copy constructor, FUNC_SW_VFC_GEO_VECTOR2_DEFAULT_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_2D_VECTOR}
        /// @brief Request default copy constructor for non type-changing copies.
        TVector2    (const TVector2<ValueType>&) = default;

        /// @dspec{569}         The SW component "vfc" shall construct a 2-dim vector as a
        ///                     copy of a given 2-dim vector with a possibly different data type.
        /// @dsphinx{TVector2 - template copy constructor, FUNC_SW_VFC_GEO_VECTOR2_TEMPLATE_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_2D_VECTOR}
        /// @tparam SourceType  The type of the data the source vector holds
        /// @param  rhs         TVector2 that serves as the source for the new TVector2
        template <class SourceType> explicit
        TVector2    (const TVector2<SourceType>& rhs);

        /// @brief Request default destructor.
        ~TVector2() = default;

        /// @dspec{966}         The SW component "vfc" shall multiply each entry of the given
        ///                     2-dim vector by a given scalar value and store the resulting
        ///                     entries in the given vector.
        /// @dsphinx{TVector2 - multiplication assignment operator, FUNC_SW_VFC_GEO_VECTOR2_MULTIPLICATION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_2D_VECTOR}
        /// @param  rhs         Value used for multiplication
        /// @return             Reference to modified TVector2
        TVector2<ValueType>&    operator*= (const ValueType& rhs);

        /// @dspec{967}         The SW component "vfc" shall divide each entry of the given
        ///                     2-dim vector by a given scalar value and store the resulting
        ///                     entries in the given vector.
        /// @dsphinx{TVector2 - division assignment operator, FUNC_SW_VFC_GEO_VECTOR2_DIVISION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_2D_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @param  rhs         Value used for division
        /// @return             Reference to modified TVector2
        TVector2<ValueType>&    operator/= (const ValueType& rhs);

        /// @dspec{968}         The SW component "vfc" shall add the first given 2-dim vector
        ///                     and the second given vector componentwise and store the result
        ///                     in the first given 2-dim vector.
        /// @dsphinx{TVector2 - addition assignment operator, FUNC_SW_VFC_GEO_VECTOR2_ADDITION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_2D_VECTOR}
        /// @param  rhs         TVector2 that serves as the source of the elementwise addition
        /// @return             Reference to modified TVector2
        TVector2<ValueType>&    operator+= (const TVector2<ValueType>& rhs);

        /// @dspec{969}         The SW component "vfc" shall subtract the second given 2-dim vector
        ///                     componentwise from the first given 2-dim vector  and store the result
        ///                     in the first given 2-dim vector.
        /// @dsphinx{TVector2 - subtraction assignment operator, FUNC_SW_VFC_GEO_VECTOR2_SUBTRACTION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_2D_VECTOR}
        /// @param  rhs         TVector2 that serves as the source of the elementwise substraction
        /// @return             Reference to modified TVector2
        TVector2<ValueType>&    operator-= (const TVector2<ValueType>& rhs);

        /// @dspec{970}         The SW component "vfc" shall set the entries of the given 2-dim vector
        ///                     to the given values.
        /// @dsphinx{TVector2 - set() each value, FUNC_SW_VFC_GEO_VECTOR2_SET_EACH_VALUE, closed, REQ_SW_VFC_2D_VECTOR}
        /// @param val1         Value to initialize first element
        /// @param val2         Value to initialize second element
        void    set    (const ValueType& val1, const ValueType& val2);

        /// @dspecref{970}
        /// @dsphinx{TVector2 - set() set all values, FUNC_SW_VFC_GEO_VECTOR2_SET_ALL_VALUES, closed, REQ_SW_VFC_2D_VECTOR}
        /// @param val          Value to initialize elements with
        void    set    (const ValueType& val);

        /// @dspec{971}         The SW component "vfc" shall return a reference to the entry at
        ///                     the given index of the given 2-dim vector.
        /// @dsphinx{TVector2 - const array subscript operator, FUNC_SW_VFC_GEO_VECTOR2_CONST_ARRAY_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_2D_VECTOR}
        /// @param idx          Index of element to access
        /// @return             Const reference to specified element
        const    ValueType&     operator[](int32_t idx)    const;

        /// @dspecref{971}
        /// @dsphinx{TVector2 - array subscript operator, FUNC_SW_VFC_GEO_VECTOR2_ARRAY_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_2D_VECTOR}
        /// @param idx          Index of element to access
        /// @return             Reference to specified element
        ValueType&              operator[](int32_t idx);

        /// @dspec{972}         The SW component "vfc" shall return a reference to the first
        ///                     value of the given 2-dim vector.
        /// @dsphinx{TVector2 - const x(), FUNC_SW_VFC_GEO_VECTOR2_CONST_X, closed, REQ_SW_VFC_2D_VECTOR}
        /// @return             Const reference to first element of the TVector2
        const    ValueType&    x(void)    const    {    return m_data[0];}

        /// @dspecref{972}
        /// @dsphinx{TVector2 - x(), FUNC_SW_VFC_GEO_VECTOR2_X, closed, REQ_SW_VFC_2D_VECTOR}
        /// @return             Reference to first element of the TVector2
        ValueType&             x(void)            {    return m_data[0];} // PRQA S 4024 # Technical debt L2 id=01bef799e451953541d2-5f5a43a8b99dedba

        /// @dspec{973}         The SW component "vfc" shall return a reference to the second
        ///                     value of the given 2-dim vector.
        /// @dsphinx{TVector2 - const y(), FUNC_SW_VFC_GEO_VECTOR2_CONST_Y, closed, REQ_SW_VFC_2D_VECTOR}
        /// @return             Const reference to second element of the TVector2
        const    ValueType&    y(void)    const    {    return m_data[1];}

        /// @dspecref{973}
        /// @dsphinx{TVector2 - y(), FUNC_SW_VFC_GEO_VECTOR2_Y, closed, REQ_SW_VFC_2D_VECTOR}
        /// @return             Reference to second element of the TVector2
        ValueType&             y(void)            {    return m_data[1];} // PRQA S 4024 # Technical debt L2 id=01becb4de780dfe14c5b-16b4c9f316648f97

        /// @dspec{974}         The SW component "vfc" shall return an iterator to the first entry
        ///                     of the given 2-dim vector.
        /// @dsphinx{TVector2 - const begin(), FUNC_SW_VFC_GEO_VECTOR2_CONST_BEGIN, closed, REQ_SW_VFC_2D_VECTOR}
        /// @return             Const random-access iterator addressing the first element in the TVector2
        const_iterator  begin   (void) const    {   return m_data;}

        /// @dspecref{974}
        /// @dsphinx{TVector2 - begin(), FUNC_SW_VFC_GEO_VECTOR2_BEGIN, closed, REQ_SW_VFC_2D_VECTOR}
        /// @return             Random-access iterator addressing the first element in the TVector2
        iterator        begin   (void)          {   return m_data;}

        /// @dspec{1684}        The SW component "vfc" shall return an iterator to the entry after
        ///                     the last of the given 2-dim vector.
        /// @dsphinx{TVector2 - const end(), FUNC_SW_VFC_GEO_VECTOR2_CONST_END, closed, REQ_SW_VFC_2D_VECTOR}
        /// @return             Const random-access iterator to the end of the TVector2
        const_iterator  end     (void) const    {   return begin()+2;} // PRQA S 3705 # Technical debt L2 id=00c1067c8f9582134080-54662171a6a6f912

        /// @dspecref{1684}
        /// @dsphinx{TVector2 - end(), FUNC_SW_VFC_GEO_VECTOR2_END, closed, REQ_SW_VFC_2D_VECTOR}
        /// @return             Random-access iterator to the end of the TVector2
        iterator        end     (void)          {   return begin()+2;} // PRQA S 3705 # Technical debt L2 id=00c17587f7cb9b16474a-d4a1dad66720cbd3

    private:
        TVector2<ValueType>&    divide_assign(const ValueType& rhs, true_t);
        TVector2<ValueType>&    divide_assign(const ValueType& rhs, false_t);

    private:
        ValueType    m_data[2];
    };


    //-------------------------------------------------------------------------
    /// convenience function for generating a 2-dim vector with specified value
    /// type.
    /// @dspec{1685}    The SW component "vfc" shall construct a 2-dim vector with
    ///                 the given values and return the resulting 2-dim vector.
    /// @dsphinx{TVector2 - make_vec(), FUNC_SW_VFC_GEO_VECTOR2_MAKE_VEC, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType    The type of the data the TVector2 holds
    /// @param val1     Value to initialize first element
    /// @param val2     Value to initialize second element
    /// @return         Generated 2-dim TVector2 with specified values
    /// @sa             TVector2
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class ValueType>
    inline
    TVector2<ValueType>    make_vec (const ValueType& val1, const ValueType& val2)
    {
        return TVector2<ValueType>(val1,val2);
    }

    using CVector2i = TVector2<int32_t>;
    using CVector2f = TVector2<float32_t>;
#ifdef VFC_ENABLE_FLOAT64_TYPE
    using CVector2d = TVector2<float64_t>;
#endif


    /// @dspec{1682}    The SW component "vfc" shall multiply each entry of the given
    ///                 2-dim vector by a given scalar value and return the resulting 2-dim vector.
    /// @dsphinx{TVector2 - multiplication operator value * vector, FUNC_SW_VFC_GEO_VECTOR2_MULTIPLICATION_OPERATOR_VALUE_VECTOR, closed, REQ_SW_VFC_2D_VECTOR}
    /// @param f_scalar Scalar value used to multiply each element value of TVector2.
    /// @param f_vec2   Value used to multiply each element value of TVector2.
    /// @return         TVector2 value after multiply source TVector2 with scalar.
    template< typename ValueType >
    auto operator*( const ValueType& f_scalar, TVector2<ValueType> f_vec2 ) -> TVector2<ValueType>
    {
        return f_vec2 *= f_scalar;
    }

    /// @dspecref{1682}
    /// @dsphinx{TVector2 - multiplication operator vector * value, FUNC_SW_VFC_GEO_VECTOR2_MULTIPLICATION_OPERATOR_VECTOR_VALUE, closed, REQ_SW_VFC_2D_VECTOR}
    /// @param f_vec2   TVector2 that serves as the source of the multiplication.
    /// @param f_scalar Scalar value used to multiply each element value of TVector2.
    /// @return         TVector2 value after multiply source TVector2 with scalar.
    template< typename ValueType >
    auto operator*( TVector2<ValueType> f_vec2, const ValueType& f_scalar ) -> TVector2<ValueType>
    {
        return f_vec2 *= f_scalar;
    }

    /// @dspec{1683}    The SW component "vfc" shall divide each entry of the given 2-dim
    ///                 vector by a given scalar value and return the resulting 2-dim vector.
    /// @dsphinx{TVector2 - division operator, FUNC_SW_VFC_GEO_VECTOR2_DIVISION_OPERATOR, closed, REQ_SW_VFC_2D_VECTOR}
    /// @param f_vec2   TVector2 that serves as the source of the division.
    /// @param f_scalar Scalar value used to divide each element value of TVector2.
    /// @return         TVector2 value after dividing source TVector2 with scalar.
    template< typename ValueType >
    auto operator/( TVector2<ValueType> f_vec2, const ValueType& f_scalar ) -> TVector2<ValueType>
    {
        return f_vec2 /= f_scalar;
    }

}    // namespace vfc closed

#include "vfc/geo/vfc_vec2.inl"

#endif // VFC_VEC2_HPP_INCLUDED
