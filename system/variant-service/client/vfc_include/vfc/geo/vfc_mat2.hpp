//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2006 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname: vfc/geo
//          Synopsis:
//  Target system(s):
//       Compiler(s): VS7.1
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: zvh2hi
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_mat2.hpp $
///     $Revision: 1.11 $
///     $Author: Zitzewitz Henning von (CR/AEM5) (zvh2hi) $
///     $Date: 2007/07/23 09:41:36MESZ $
///     $Locker:  $
///     $Name: 0032 RC1 Hello KW07  $
///     $State: In_Development $
///
/// @par Review Information:
/// - Reviewed version:
/// - Type (use 'X' to mark):
///     - [ ] Formal Review
///     - [ ] Walkthrough
///     - [ ] Inspection
/// - State including date (DD.MM.YYYY)
///     - [--.--.----] Preparation
///     - [--.--.----] Review audit
///     - [--.--.----] Integration of findings
///     - [--.--.----] Test
///     - [--.--.----] Verification of integration of findings
///     - [--.--.----] Review release
/// - Responsible:
/// - Review-Document:
//=============================================================================

#ifndef VFC_MAT2_HPP_INCLUDED
#define VFC_MAT2_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"

namespace  vfc
{    // namespace  vfc opened

    //=========================================================================
    /// @class  TMatrix2
    /// @brief 2-dim matrix class.
    /// @tparam ValueType           The type of the data the TMatrix2 holds
    /// @author zvh2hi
    /// @ingroup vfc_group_geo_linalg
    //=========================================================================

    template <class ValueType>
    class    TMatrix2
    {
    public:
        using iterator = ValueType*;
        using const_iterator = ValueType const*;
        using value_type = ValueType;

    public:

        /// @dspec{513}     The SW component "vfc" shall construct a 2-dim matrix.
        /// @dsphinx{TMatrix2 - default constructor, FUNC_SW_VFC_MATRIX2_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_2D_MATRIX}
        TMatrix2    (void)    {} // PRQA S 2628 # Technical debt L2 id=00c14dd65d8ccf804b5e-870b72ece184125a

        /// @dspec{1919}    The SW component "vfc" shall construct a 2-dim matrix where
        ///                 all enties are set to the same given value.
        /// @dsphinx{TMatrix2 - parametrized constructor, FUNC_SW_VFC_MATRIX2_ONE_ARG_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_2D_MATRIX}
        /// @param val      Value to initialize elements with
        explicit
        TMatrix2    (const ValueType& val)    {    set(val);}

        /// @dspec{1920}    The SW component "vfc" shall construct a 2-dim matrix where
        ///                 the entries are set to the given values.
        /// @dsphinx{TMatrix2 - parametrized constructor, FUNC_SW_VFC_MATRIX2_FOUR_ARGS_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_2D_MATRIX}
        /// @param m00      Value to initialize first element
        /// @param m01      Value to initialize second element
        /// @param m10      Value to initialize third element
        /// @param m11      Value to initialize fourth element
        TMatrix2    (const ValueType& m00, const ValueType& m01,
                     const ValueType& m10, const ValueType& m11);

        /// @dspec{3015}    The SW component "vfc" shall construct a 2-dim matrix as a copy of a 
        ///                 given 2-dim matrix.
        /// @dsphinx{TMatrix2 - copy constructor, FUNC_SW_VFC_MATRIX2_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_2D_MATRIX}
        /// @param  rhs     TMatrix2 that serves as the source for the new TMatrix2
        TMatrix2    (const TMatrix2<ValueType>& rhs) = default;

        /// @dspec{889}         The SW component "vfc" shall create a new 2-dim matrix for a given
        ///                     data type as a copy of a given 2-dim matrix of another data type where
        ///                     each source entry is converted to destination data type.
        /// @dsphinx{TMatrix2 - template copy constructor, FUNC_SW_VFC_MATRIX2_TEMPLATE_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_2D_MATRIX}
        /// @tparam SourceType  The type of the data the source matrix holds
        /// @param  rhs         TMatrix2 that serves as the source for the new TMatrix2
        template <class SourceType> explicit
        TMatrix2    (const TMatrix2<SourceType>& rhs);

        /// @brief Request default destructor.
        ~TMatrix2() = default;

        /// @dspec{890}     The SW component "vfc" shall multiply all entries of the given 2-dim
        ///                 matrix by a given scalar value and store each resulting value back in
        ///                 the given instance.
        /// @dsphinx{TMatrix2 - multiplication assignment operator, FUNC_SW_VFC_MATRIX2_MULTIPLICATION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_2D_MATRIX}
        /// @param  rhs     Value used for multiplication
        /// @return         Reference to modified TMatrix2
        TMatrix2<ValueType>&    operator*= (const ValueType& rhs);

        /// @dspec{891}     The SW component "vfc" shall divide all entries of the given 2-dim matrix
        ///                 by a given scalar value and store each resulting value back in the given
        ///                 instance.
        /// @dsphinx{TMatrix2 - division assignment operator, FUNC_SW_VFC_MATRIX2_DIVISION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_2D_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
        /// @param  rhs     Value used for division
        /// @return         Reference to modified TMatrix2
        TMatrix2<ValueType>&    operator/= (const ValueType& rhs);

        /// @dspec{892}     The SW component "vfc" shall add two given 2-dim matrices componentwise
        ///                 and store the result back in the first given 2-dim matrix.
        /// @dsphinx{TMatrix2 - addition assignment operator, FUNC_SW_VFC_MATRIX2_ADDITION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_2D_MATRIX}
        /// @param  rhs     TMatrix2 that serves as the source of the elementwise addition
        /// @return         Reference to modified TMatrix2
        TMatrix2<ValueType>&    operator+= (const TMatrix2<ValueType>& rhs);

        /// @dspec{893}     The SW component "vfc" shall subtract the second given 2-dim matrix
        ///                 componentwise from the first given 2-dim matrix and store the result
        ///                 in the first given 2-dim matrix.
        /// @dsphinx{TMatrix2 - subtraction assignment operator, FUNC_SW_VFC_MATRIX2_SUBTRACTION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_2D_MATRIX}
        /// @param  rhs     TMatrix2 that serves as the source of the elementwise substraction
        /// @return         Reference to modified TMatrix2
        TMatrix2<ValueType>&    operator-= (const TMatrix2<ValueType>& rhs);

        /// @dspec{894}     The SW component "vfc" shall set all entries of a given 2-dim matrix
        ///                 to given values.
        /// @dsphinx{TMatrix2 - set(), FUNC_SW_VFC_MATRIX2_SET_ONE_ARG, closed, REQ_SW_VFC_2D_MATRIX}
        /// @param val      Value to initialize elements with
        void    set (   const ValueType& val);

        /// @dspecref{894}
        /// @dsphinx{TMatrix2 - set(), FUNC_SW_VFC_MATRIX2_SET_FOUR_ARGS, closed, REQ_SW_VFC_2D_MATRIX}
        /// @param m00      Value to initialize first element
        /// @param m01      Value to initialize second element
        /// @param m10      Value to initialize third element
        /// @param m11      Value to initialize fourth element
        void    set (   const ValueType& m00, const ValueType& m01,
                        const ValueType& m10, const ValueType& m11);

        /// @dspec{905}     The SW component "vfc" shall return the entry at the given row
        ///                 and column position of the given 2-dim matrix.
        /// @dsphinx{TMatrix2 - function call operator, FUNC_SW_VFC_MATRIX2_FUNCTION_CALL_OPERATOR, closed, REQ_SW_VFC_2D_MATRIX}
        /// @param row      Index of element in row to access
        /// @param col      Index of element in column to access
        /// @return         Const reference to specified element
        const    ValueType&  operator()(int32_t row, int32_t col)    const;

        /// @dspecref{905}
        /// @param row      Index of element in row to access
        /// @param col      Index of element in column to access
        /// @return         Reference to specified element
        ValueType&           operator()(int32_t row, int32_t col);

        /// @dspec{895}     The SW component "vfc" shall return an iterator to the first entry of
        ///                 the given 2-dim matrix.
        /// @dsphinx{TMatrix2 - begin(), FUNC_SW_VFC_MATRIX2_BEGIN, closed, REQ_SW_VFC_2D_MATRIX}
        /// @return         Const random-access iterator addressing the first element in the TMatrix2
        const_iterator  begin   (void) const    {   return &m_data[0][0];}
        /// @dspecref{895}
        /// @return         Random-access iterator addressing the first element in the TMatrix2
        iterator        begin   (void)          {   return &m_data[0][0];} // PRQA S 4024 # Technical debt L2 id=00c11a4fc2b080f74400-95d043144dd70073

        /// @dspec{1655}    The SW component "vfc" shall return an iterator to the entry after the
        ///                 last entry of the given 2-dim matrix.
        /// @dsphinx{TMatrix2 - end(), FUNC_SW_VFC_MATRIX2_END, closed, REQ_SW_VFC_2D_MATRIX}
        /// @return         Const random-access iterator to the end of the TMatrix2
        const_iterator  end     (void) const    {   return begin()+4;} // PRQA S 3705 # Technical debt L2 id=00c164c3966c659042bf-359e26c0eab061e3
        /// @dspecref{1655}
        /// @return         Random-access iterator to the end of the TMatrix2
        iterator        end     (void)          {   return begin()+4;} // PRQA S 3705 # Technical debt L2 id=00c15d48272fbd734f2b-07a223b4d54a13df

        /// @dspec{1921}    The SW component "vfc" shall multiply each entry of a given 2-dim
        ///                 matrix by a given scalar value and return the resulting 2-dim matrix.
        /// @dsphinx{TMatrix2 - multiplication operator, FUNC_SW_VFC_MATRIX2_MULTIPLICATION_OPERATOR_SCALAR_MATRIX, closed, REQ_SW_VFC_2D_MATRIX}
        /// @param f_scalar Scalar value used to multiply each element value of TMatrix2
        /// @param f_mat2   Value to used to multiply each element value of TMatrix2
        /// @return         Reference to modified TMatrix2
        friend TMatrix2<ValueType>   operator* (const ValueType& f_scalar, TMatrix2<ValueType> f_mat2) { return f_mat2*=f_scalar;} // PRQA S 2008 # Technical debt L2 id=01be5d4e747a88a64adf-8ea8abc2b4866867 // PRQA S 2107 # Technical debt L2 id=01be48085bcd934f467f-418e58ba58d09653 // PRQA S 2513 # Technical debt L4 id=01be6736f218d7d54d09-172e38a9cf81966c
        /// @dspecref{1921}
        /// @dsphinx{TMatrix2 - multiplication operator, FUNC_SW_VFC_MATRIX2_MULTIPLICATION_OPERATOR_MATRIX_SCALAR, closed, REQ_SW_VFC_2D_MATRIX}
        /// @param f_mat2   TMatrix2 that serves as the source of the multiplication
        /// @param f_scalar Scalar value used to multiply each element value of TMatrix2
        /// @return         Reference to modified TMatrix2
        friend TMatrix2<ValueType>   operator* (TMatrix2<ValueType> f_mat2, const ValueType& f_scalar) { return f_mat2*=f_scalar;} // PRQA S 2008 # Technical debt L2 id=01be71e24a349b44480f-391063e7bce89375 // PRQA S 2107 # Technical debt L2 id=01be515b34899ca04025-903537f6b2896144 // PRQA S 2513 # Technical debt L4 id=01be20b5583074b24888-a8319c3201542cc1
        /// @dspec{1922}    The SW component "vfc" shall divide each entry of a given 2-dim matrix
        ///                 by a given scalar value and return the resulting 2-dim matrix.
        /// @dsphinx{TMatrix2 - division operator, FUNC_SW_VFC_MATRIX2_DIVISION_OPERATOR, closed, REQ_SW_VFC_2D_MATRIX}
        /// @param f_mat2   TMatrix2 that serves as the source of the division
        /// @param f_scalar Scalar value used to divide each element value of TMatrix2
        /// @return         Reference to modified TMatrix2
        friend TMatrix2<ValueType>   operator/ (TMatrix2<ValueType> f_mat2, const ValueType& f_scalar) { return f_mat2/=f_scalar;} // PRQA S 2008 # Technical debt L2 id=01be04c420adfca94869-9b432615e51a1602 // PRQA S 2107 # Technical debt L2 id=01bebf0a08176072496d-3f8b936501b7ea28 // PRQA S 2513 # Technical debt L4 id=01be73a2cf0131d14fb7-98b4a8a29fb052ba

    private:
        void   divide_assign(const ValueType& rhs, true_t);
        void   divide_assign(const ValueType& rhs, false_t);

    private:
        ValueType    m_data[2][2];
    };

    using CMatrix2i = TMatrix2<int32_t>;
    using CMatrix2f = TMatrix2<float32_t>;
#ifdef VFC_ENABLE_FLOAT64_TYPE
    using CMatrix2d = TMatrix2<float64_t>;
#endif

}    // namespace  vfc closed

#include "vfc/geo/vfc_mat2.inl"

#endif //VFC_MAT2_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_mat2.hpp  $
//  Revision 1.11 2007/07/23 09:41:36MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
//  - doxgen grouping (mantis1744)
//  Revision 1.10 2006/11/16 14:41:18CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - replaced tabs with 4 spaces (mantis1294)
//  Revision 1.9 2006/10/26 10:17:56CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - removed explicit template instantiations (mantis1239)
//  - replaced header/footer templates
//  Revision 1.8 2006/07/07 10:37:15CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  -added begin(), end() methods (mantis1121)
//  Revision 1.7 2006/07/07 10:04:57CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  -cosmetics
//  Revision 1.6 2006/02/14 16:16:21CET Muehlmann Karsten (AE-DA/ESA3) * (muk2lr)
//  moved explicit instantiations at very end of file, removes compiler warnings (mantis943)
//  Revision 1.5 2005/12/07 16:17:25CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -added explicit c'tor for setting all elements
//  Revision 1.4 2005/12/07 16:08:56CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -added scalar-mat functions as friend
//  Revision 1.3 2005/11/08 08:32:47CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -added explicit template instantiation for int32, float32 and float64 types
//  -added typedefs for int32, float32 and float64 types
//  Revision 1.2 2005/11/07 18:20:56CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -changed project name to vfc/geo
//=============================================================================
