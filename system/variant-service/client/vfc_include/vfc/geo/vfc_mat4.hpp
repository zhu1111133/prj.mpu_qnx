/// @copyright Copyright (C) 2006-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief TMatrix4<> class

#ifndef VFC_MAT4_HPP_INCLUDED
#define VFC_MAT4_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"

namespace vfc
{    // namespace vfc opened

    //=========================================================================
    /// @class TMatrix4
    /// @brief 4-dim matrix class.
    /// @tparam ValueType           The type of the data the TMatrix4 holds
    /// @author zvh2hi
    /// @ingroup vfc_group_geo_linalg
    //=========================================================================

    template <class ValueType>
    class    TMatrix4
    {
    public:
        using iterator = ValueType*;
        using const_iterator = ValueType const*;
        using value_type = ValueType;

    public:
        /// @dspec{535}     The SW component "vfc" shall construct a 4-dim matrix.
        /// @dsphinx{TMatrix4 - default constructor, FUNC_SW_VFC_MATRIX4_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_4D_MATRIX}
        TMatrix4    (void) {}; // PRQA S 2628 # Technical debt L2 id=00c156e658cb5500473b-f5379932e4bfc551 // PRQA S 4206 # Technical debt L2 id=00c199a99d0cedf04fc3-a04ecea73f7514e4

        /// @dspec{1927}    The SW component "vfc" shall construct a 4-dim matrix where
        ///                 all enties are set to the same given value.
        /// @dsphinx{TMatrix4 - parametrized constructor, FUNC_SW_VFC_MATRIX4_ONE_ARG_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_4D_MATRIX}
        /// @param val      Value to initialize elements with
        explicit
        TMatrix4    (const ValueType& val)    {    set(val);}

        /// @dspec{1928}    The SW component "vfc" shall construct a 4-dim matrix where the
        ///                 entries are set to the given values.
        /// @dsphinx{TMatrix4 - parametrized constructor, FUNC_SW_VFC_MATRIX4_SIXTEEN_ARGS_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_4D_MATRIX}
        /// @param m00      Value to initialize element in row zero and col zero
        /// @param m01      Value to initialize element in row zero and col one
        /// @param m02      Value to initialize element in row zero and col two
        /// @param m03      Value to initialize element in row zero and col three
        /// @param m10      Value to initialize element in row one and col zero
        /// @param m11      Value to initialize element in row one and col one
        /// @param m12      Value to initialize element in row one and col two
        /// @param m13      Value to initialize element in row one and col three
        /// @param m20      Value to initialize element in row two and col zero
        /// @param m21      Value to initialize element in row two and col one
        /// @param m22      Value to initialize element in row two and col two
        /// @param m23      Value to initialize element in row two and col three
        /// @param m30      Value to initialize element in row three and col zero
        /// @param m31      Value to initialize element in row three and col one
        /// @param m32      Value to initialize element in row three and col two
        /// @param m33      Value to initialize element in row three and col three
        TMatrix4    (   const ValueType& m00, const ValueType& m01, const ValueType& m02, const ValueType& m03,
                        const ValueType& m10, const ValueType& m11, const ValueType& m12, const ValueType& m13,
                        const ValueType& m20, const ValueType& m21, const ValueType& m22, const ValueType& m23,
                        const ValueType& m30, const ValueType& m31, const ValueType& m32, const ValueType& m33 );

        /// @dspecref{924}
        /// @dsphinx{TMatrix4 - copy constructor, FUNC_SW_VFC_MATRIX4_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_4D_MATRIX}
        /// @brief Request default copy constructor for non type-changing copies.
        TMatrix4(const TMatrix4& rhs) = default;

        /// @dspec{924}         The SW component "vfc" shall create a new 4-dim matrix for a given
        ///                     data type as a copy of a given 4-dim matrix of another data type where
        ///                     each source entry is converted to destination data type.
        /// @dsphinx{TMatrix4 - template copy constructor, FUNC_SW_VFC_MATRIX4_TEMPLATE_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_4D_MATRIX}
        /// @tparam SourceType  The type of the data the source matrix holds
        /// @param  rhs         TMatrix4 that serves as the source for the new TMatrix4
        template <class SourceType>    explicit
        TMatrix4    (const TMatrix4<SourceType>& rhs);

        /// @brief Request default destructor.
        ~TMatrix4() = default;

        /// @dspec{925}         The SW component "vfc" shall multiply all entries of the given 4-dim
        ///                     matrix by a given scalar value and store each resulting value back in
        ///                     the given instance.
        /// @dsphinx{TMatrix4 - multiplication assignment operator, FUNC_SW_VFC_MATRIX4_MULTIPLICATION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_4D_MATRIX}
        /// @param  rhs         Value used for multiplication
        /// @return             Reference to modified TMatrix4
        TMatrix4<ValueType>&    operator*= (const ValueType& rhs);

        /// @dspec{926}         The SW component "vfc" shall divide all entries of the given 4-dim
        ///                     matrix by a given scalar value and store each resulting value back
        ///                     in the given instance.
        /// @dsphinx{TMatrix4 - division assignment operator, FUNC_SW_VFC_MATRIX4_DIVISION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_4D_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
        /// @param  rhs         Value used for division
        /// @return             Reference to modified TMatrix4
        TMatrix4<ValueType>&    operator/= (const ValueType& rhs);

        /// @dspec{927}         The SW component "vfc" shall add two given 4-dim matrices componentwise
        ///                     and store the result back in the first given 4-dim matrix.
        /// @dsphinx{TMatrix4 - addition assignment operator, FUNC_SW_VFC_MATRIX4_ADDITION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_4D_MATRIX}
        /// @param  rhs         TMatrix4 that serves as the source of the elementwise addition
        /// @return             Reference to modified TMatrix4
        TMatrix4<ValueType>&    operator+= (const TMatrix4<ValueType>& rhs);

        /// @dspec{928}         The SW component "vfc" shall subtract the second given 4-dim matrix
        ///                     componentwise from the first given 4-dim matrix  and store the result
        ///                     in the first given 4-dim matrix.
        /// @dsphinx{TMatrix4 - subtraction assignment operator, FUNC_SW_VFC_MATRIX4_SUBTRACTION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_4D_MATRIX}
        /// @param  rhs         TMatrix4 that serves as the source of the elementwise substraction
        /// @return             Reference to modified TMatrix4
        TMatrix4<ValueType>&    operator-= (const TMatrix4<ValueType>& rhs);

        /// @dspec{929}     The SW component "vfc" shall set the all entries of a given 4-dim matrix
        ///                 to given values.
        /// @dsphinx{TMatrix4 - set(), FUNC_SW_VFC_MATRIX4_SET_ONE_ARG, closed, REQ_SW_VFC_4D_MATRIX}
        /// @param val      Value to initialize elements with
        void    set (    const ValueType& val);

        /// @dspecref{929}
        /// @dsphinx{TMatrix4 - set(), FUNC_SW_VFC_MATRIX4_SET_SIXTEEN_ARGS, closed, REQ_SW_VFC_4D_MATRIX}
        /// @param m00      Value to initialize element in row zero and col zero
        /// @param m01      Value to initialize element in row zero and col one
        /// @param m02      Value to initialize element in row zero and col two
        /// @param m03      Value to initialize element in row zero and col three
        /// @param m10      Value to initialize element in row one and col zero
        /// @param m11      Value to initialize element in row one and col one
        /// @param m12      Value to initialize element in row one and col two
        /// @param m13      Value to initialize element in row one and col three
        /// @param m20      Value to initialize element in row two and col zero
        /// @param m21      Value to initialize element in row two and col one
        /// @param m22      Value to initialize element in row two and col two
        /// @param m23      Value to initialize element in row two and col three
        /// @param m30      Value to initialize element in row three and col zero
        /// @param m31      Value to initialize element in row three and col one
        /// @param m32      Value to initialize element in row three and col two
        /// @param m33      Value to initialize element in row three and col three
        void    set (   const ValueType& m00, const ValueType& m01, const ValueType& m02, const ValueType& m03,
                        const ValueType& m10, const ValueType& m11, const ValueType& m12, const ValueType& m13,
                        const ValueType& m20, const ValueType& m21, const ValueType& m22, const ValueType& m23,
                        const ValueType& m30, const ValueType& m31, const ValueType& m32, const ValueType& m33 );

        /// @dspec{930}     The SW component "vfc" shall return the entry at the given row and
        ///                 column position of the given 4-dim matrix.
        /// @dsphinx{TMatrix4 - function call operator, FUNC_SW_VFC_MATRIX4_FUNCTION_CALL_OPERATOR, closed, REQ_SW_VFC_4D_MATRIX}
        /// @param row      Index of element in row to access
        /// @param col      Index of element in column to access
        /// @return         Const reference to specified element
        const ValueType&    operator()(int32_t row, int32_t col)    const;

        /// @dspecref{930}
        /// @param row      Index of element in row to access
        /// @param col      Index of element in column to access
        /// @return         Reference to specified element
        ValueType&          operator()(int32_t row, int32_t col);

        /// @dspec{931}     The SW component "vfc" shall return an iterator to the first entry of
        ///                 the given 4-dim matrix.
        /// @dsphinx{TMatrix4 - begin(), FUNC_SW_VFC_MATRIX4_BEGIN, closed, REQ_SW_VFC_4D_MATRIX}
        /// @return         Const random-access iterator addressing the first element in the TMatrix4
        const_iterator  begin   (void) const    {   return &m_data[0][0];}
        /// @dspecref{931}
        /// @return         Random-access iterator addressing the first element in the TMatrix4
        iterator        begin   (void)          {   return &m_data[0][0];} // PRQA S 4024 # Technical debt L2 id=00c10ceb6314387e408f-95d043144dd70073

        /// @dspec{1668}    The SW component "vfc" shall return an iterator to the entry after the
        ///                 last entry of the given 4-dim matrix.
        /// @dsphinx{TMatrix4 - end(), FUNC_SW_VFC_MATRIX4_END, closed, REQ_SW_VFC_4D_MATRIX}
        /// @return         Const random-access iterator to the end of the TMatrix4
        const_iterator  end     (void) const    {   return begin()+16;} // PRQA S 3705 # Technical debt L2 id=00c13e4c8551807f43c9-d9d7c559f75fa597
        /// @dspecref{1668}
        /// @return         Random-access iterator to the end of the TMatrix4
        iterator        end     (void)          {   return begin()+16;} // PRQA S 3705 # Technical debt L2 id=00c1d92c832a3ff8447a-89b81ccd76a92bab

    private:
        TMatrix4<ValueType>& divide_assign(const ValueType& rhs, true_t);
        TMatrix4<ValueType>& divide_assign(const ValueType& rhs, false_t);

    private:
        ValueType    m_data[4][4];
    };

    using CMatrix4i = TMatrix4<int32_t>;
    using CMatrix4f = TMatrix4<float32_t>;
#ifdef VFC_ENABLE_FLOAT64_TYPE
    using CMatrix4d = TMatrix4<float64_t>;
#endif



    /// @dspec{1929}    The SW component "vfc" shall multiply each entry of a given 4-dim matrix
    ///                 by a given scalar value and return the resulting 4-dim matrix.
    /// @dsphinx{TMatrix4 - multiplication operator, FUNC_SW_VFC_MATRIX4_MULTIPLICATION_OPERATOR_SCALAR_MATRIX, closed, REQ_SW_VFC_4D_MATRIX}
    /// @param f_scalar Scalar value used to multiply each element value of TMatrix4
    /// @param f_mat2   Value to used to multiply each element value of TMatrix4
    /// @return         Modified TMatrix4
    template< typename ValueType >
    inline auto operator*( const ValueType& f_scalar, TMatrix4<ValueType> f_mat4 ) -> TMatrix4<ValueType> // PRQA S 2008 # Technical debt L2 id=00c16d43df635f3b470d-0177f84376849db2
    {
        return f_mat4 *= f_scalar;
    }

    /// @dspecref{1929}
    /// @dsphinx{TMatrix4 - multiplication operator, FUNC_SW_VFC_MATRIX4_MULTIPLICATION_OPERATOR_MATRIX_SCALAR, closed, REQ_SW_VFC_4D_MATRIX}
    /// @param f_mat2   TMatrix4 that serves as the source of the multiplication
    /// @param f_scalar Scalar value used to multiply each element value of TMatrix4
    /// @return         Modified TMatrix4
    template< typename ValueType >
    inline auto operator*( TMatrix4<ValueType> f_mat4, const ValueType& f_scalar ) -> TMatrix4<ValueType> // PRQA S 2008 # Technical debt L2 id=00c164d37113e3ff48bc-eea2867f5251f3a2
    {
        return f_mat4 *= f_scalar;
    }

    /// @dspec{1930}    The SW component "vfc" shall divide each entry of a given 4-dim matrix
    ///                 by a given scalar value and return the resulting 4-dim matrix.
    /// @dsphinx{TMatrix4 - division operator, FUNC_SW_VFC_MATRIX4_DIVISION_OPERATOR, closed, REQ_SW_VFC_4D_MATRIX}
    /// @param f_mat2   TMatrix4 that serves as the source of the division
    /// @param f_scalar Scalar value used to divide each element value of TMatrix4
    /// @return         Modified TMatrix4
    template< typename ValueType >
    inline auto operator/( TMatrix4<ValueType> f_mat4, const ValueType& f_scalar ) -> TMatrix4<ValueType> // PRQA S 2008 # Technical debt L2 id=00c1cdd6b3e59b1d490d-7fe3d280bb15b9e9
    {
        return f_mat4 /= f_scalar;
    }

}    // namespace vfc closed

#include "vfc/geo/vfc_mat4.inl"

#endif // VFC_MAT4_HPP_INCLUDED
