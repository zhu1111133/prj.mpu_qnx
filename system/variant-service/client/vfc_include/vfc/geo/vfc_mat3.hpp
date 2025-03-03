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
///     $Source: vfc_mat3.hpp $
///     $Revision: 1.11 $
///     $Author: Zitzewitz Henning von (CR/AEM5) (zvh2hi) $
///     $Date: 2007/07/23 09:42:36MESZ $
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

#ifndef VFC_MAT3_HPP_INCLUDED
#define VFC_MAT3_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"

namespace vfc
{    // namespace vfc opened

    //=========================================================================
    /// @class TMatrix3
    /// @brief 3-dim matrix class.
    /// @tparam ValueType   The type of the data the TMatrix3 holds
    /// @author             zvh2hi
    /// @ingroup            vfc_group_geo_linalg
    //=========================================================================

    template <class ValueType>
    class    TMatrix3
    {
    public:
        using iterator = ValueType*;
        using const_iterator = ValueType const*;
        using value_type = ValueType;

    public:

        /// @dspec{524}     The SW component "vfc" shall construct a 3-dim matrix.
        /// @dsphinx{TMatrix3 - default constructor, FUNC_SW_VFC_MATRIX3_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_3D_MATRIX}
        TMatrix3    (void)  {} // PRQA S 2628 # Technical debt L2 id=00c1acef5d9efd4c4c6f-8a21670824c1c25b

        /// @dspec{1923}    The SW component "vfc" shall construct a 3-dim matrix where all
        ///                 enties are set to the same given value.
        /// @dsphinx{TMatrix3 - parametrized constructor, FUNC_SW_VFC_MATRIX3_ONE_ARG_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_3D_MATRIX}
        /// @param val      Value to initialize elements with
        explicit
        TMatrix3    (const ValueType& val)    {    set(val);}

        /// @dspec{1924}    The SW component "vfc" shall construct a 3-dim matrix where the
        ///                 entries are set to the given values.
        /// @dsphinx{TMatrix3 - parametrized constructor, FUNC_SW_VFC_MATRIX3_NINE_ARGS_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_3D_MATRIX}
        /// @param m00      Value to initialize element in row zero and col zero
        /// @param m01      Value to initialize element in row zero and col one
        /// @param m02      Value to initialize element in row zero and col two
        /// @param m10      Value to initialize element in row one and col zero
        /// @param m11      Value to initialize element in row one and col one
        /// @param m12      Value to initialize element in row one and col two
        /// @param m20      Value to initialize element in row two and col zero
        /// @param m21      Value to initialize element in row two and col one
        /// @param m22      Value to initialize element in row two and col two
        TMatrix3    (   const ValueType& m00, const ValueType& m01, const ValueType& m02,
                        const ValueType& m10, const ValueType& m11, const ValueType& m12,
                        const ValueType& m20, const ValueType& m21, const ValueType& m22    );

        /// @dspec{3016}        The SW component "vfc" shall construct a 3-dim matrix as a copy of a 
        ///                     given 3-dim matrix of the same data type.
        /// @dsphinx{TMatrix3 - copy constructor, FUNC_SW_VFC_MATRIX3_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_3D_MATRIX}
        /// @param rhs          TMatrix3 that serves as the source for the new TMatrix3
        TMatrix3    (const TMatrix3<ValueType>& rhs) = default;

        /// @dspec{906}         The SW component "vfc" shall create a new 3-dim matrix for a given data
        ///                     type as a copy of a given 3-dim matrix of another data type where each
        ///                     source entry is converted to destination data type.
        /// @dsphinx{TMatrix3 - template copy constructor, FUNC_SW_VFC_MATRIX3_TEMPLATE_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_3D_MATRIX}
        /// @tparam SourceType  The type of the data the source matrix holds
        /// @param  rhs         TMatrix3 that serves as the source for the new TMatrix3
        template <class SourceType> explicit
        TMatrix3    (const TMatrix3<SourceType>& rhs);

        /// @brief Request default destructor.
        ~TMatrix3() = default;

        /// @dspec{907}         The SW component "vfc" shall multiply all entries of the given 3-dim matrix
        ///                     by a given scalar value and store each resulting value back in the given instance.
        /// @dsphinx{TMatrix3 - multiplication assignment operator, FUNC_SW_VFC_MATRIX3_MULTIPLICATION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_3D_MATRIX}
        /// @param  rhs         Value used for multiplication
        /// @return             Reference to modified TMatrix3
        TMatrix3<ValueType>&   operator*= (const ValueType& rhs);

        /// @dspec{908}         The SW component "vfc" shall divide all entries of the given 3-dim matrix
        ///                     by a given scalar value and store each resulting value back in the given instance.
        /// @dsphinx{TMatrix3 - division assignment operator, FUNC_SW_VFC_MATRIX3_DIVISION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_3D_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
        /// @param  rhs         Value used for division
        /// @return             Reference to modified TMatrix3
        TMatrix3<ValueType>&   operator/= (const ValueType& rhs);

        /// @dspec{909}         The SW component "vfc" shall add two given 3-dim matrices component-wise
        ///                     and store the result back in the first given 3-dim matrix.
        /// @dsphinx{TMatrix3 - addition assignment operator, FUNC_SW_VFC_MATRIX3_ADDITION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_3D_MATRIX}
        /// @param  rhs         TMatrix3 that serves as the source of the elementwise addition
        /// @return             Reference to modified TMatrix3
        TMatrix3<ValueType>&   operator+= (const TMatrix3<ValueType>& rhs);

        /// @dspec{910}         The SW component "vfc" shall subtract the second given 3-dim matrix
        ///                     componentwise from the first given 3-dim matrix and store the result in
        ///                     the first given 3-dim matrix.
        /// @dsphinx{TMatrix3 - subtraction assignment operator, FUNC_SW_VFC_MATRIX3_SUBTRACTION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_3D_MATRIX}
        /// @param  rhs         TMatrix3 that serves as the source of the elementwise subtraction
        /// @return             Reference to modified TMatrix3
        TMatrix3<ValueType>&   operator-= (const TMatrix3<ValueType>& rhs);

        /// @dspec{911}     The SW component "vfc" shall set the all entries of a given 3-dim matrix
        ///                 to given values.
        /// @dsphinx{TMatrix3 - set(), FUNC_SW_VFC_MATRIX3_SET_ONE_ARG, closed, REQ_SW_VFC_3D_MATRIX}
        /// @param val      Value to initialize elements with
        void    set (    const ValueType& val);

        /// @dspecref{911}
        /// @dsphinx{TMatrix3 - set(), FUNC_SW_VFC_MATRIX3_SET_NINE_ARGS, closed, REQ_SW_VFC_3D_MATRIX}
        /// @param m00      Value to initialize element in row zero and col zero
        /// @param m01      Value to initialize element in row zero and col one
        /// @param m02      Value to initialize element in row zero and col two
        /// @param m10      Value to initialize element in row one and col zero
        /// @param m11      Value to initialize element in row one and col one
        /// @param m12      Value to initialize element in row one and col two
        /// @param m20      Value to initialize element in row two and col zero
        /// @param m21      Value to initialize element in row two and col one
        /// @param m22      Value to initialize element in row two and col two
        void    set (   const ValueType& m00, const ValueType& m01, const ValueType& m02,
                        const ValueType& m10, const ValueType& m11, const ValueType& m12,
                        const ValueType& m20, const ValueType& m21, const ValueType& m22    );

        /// @dspec{912}     The SW component "vfc" shall return the entry at the given row and
        ///                 column position of the given 3-dim matrix.
        /// @dsphinx{TMatrix3 - function call operator, FUNC_SW_VFC_MATRIX3_FUNCTION_CALL_OPERATOR, closed, REQ_SW_VFC_3D_MATRIX}
        /// @param row      Index of element in row to access
        /// @param col      Index of element in column to access
        /// @return         Const reference to specified element
        const    ValueType&      operator()    (int32_t row, int32_t col)    const;

        /// @dspecref{912}
        /// @param row      Index of element in row to access
        /// @param col      Index of element in column to access
        /// @return         Reference to specified element
        ValueType&               operator()    (int32_t row, int32_t col);

        /// @dspec{913}     The SW component "vfc" shall return an iterator to the first entry of
        ///                 the given 3-dim matrix.
        /// @dsphinx{TMatrix3 - begin(), FUNC_SW_VFC_MATRIX3_BEGIN, closed, REQ_SW_VFC_3D_MATRIX}
        /// @return         Const random-access iterator addressing the first element in the TMatrix3
        const_iterator  begin   (void) const    {   return &m_data[0][0];}
        /// @dspecref{913}
        /// @return         Random-access iterator addressing the first element in the TMatrix3
        iterator        begin   (void)          {   return &m_data[0][0];} // PRQA S 4024 # Technical debt L2 id=00c1f584ca8e5fa14a1a-95d043144dd70073

        /// @dspec{1657}    The SW component "vfc" shall return an iterator to the entry after the
        ///                 last entry of the given 3-dim matrix.
        /// @dsphinx{TMatrix3 - end(), FUNC_SW_VFC_MATRIX3_END, closed, REQ_SW_VFC_3D_MATRIX}
        /// @return         Const random-access iterator to the end of the TMatrix3
        const_iterator  end     (void) const    {   return begin()+9;} // PRQA S 3705 # Technical debt L2 id=00c16c09adf247334a62-cd0c632b9f1149fb
        /// @dspecref{1657}
        /// @return         Random-access iterator to the end of the TMatrix3
        iterator        end     (void)          {   return begin()+9;} // PRQA S 3705 # Technical debt L2 id=00c1402e01c0dd7e4c5d-67416f976ebba306

        /// @dspec{1925}        The SW component "vfc" shall multiply each entry of a given 3-dim matrix
        ///                     by a given scalar value and return the resulting 3-dim matrix.
        /// @dsphinx{TMatrix3 - multiplication operator, FUNC_SW_VFC_MATRIX3_MULTIPLICATION_OPERATOR_SCALAR_MATRIX, closed, REQ_SW_VFC_3D_MATRIX}
        /// @param f_scalar     Scalar value used to multiply each element value of TMatrix3
        /// @param f_mat2       Value to used to multiply each element value of TMatrix3
        /// @return             Reference to modified TMatrix3
        friend TMatrix3<ValueType>   operator* (const ValueType& f_scalar, TMatrix3<ValueType> f_mat3) { return f_mat3*=f_scalar;} // PRQA S 2107 # Technical debt L2 id=01bed26ebd5e85354175-5e86226883eb4e0a // PRQA S 2008 # Technical debt L2 id=01be92bf019f7a914a9f-d6a1d0b0b0f2f546 // PRQA S 2513 # Technical debt L4 id=01be41df7f85b2d742d2-31284ff2618a62da
        /// @dspecref{1925}
        /// @dsphinx{TMatrix3 - multiplication operator, FUNC_SW_VFC_MATRIX3_MULTIPLICATION_OPERATOR_MATRIX_SCALAR, closed, REQ_SW_VFC_3D_MATRIX}
        /// @param f_mat2       TMatrix3 that serves as the source of the multiplication
        /// @param f_scalar     Scalar value used to multiply each element value of TMatrix3
        /// @return             Reference to modified TMatrix3
        friend TMatrix3<ValueType>   operator* (TMatrix3<ValueType> f_mat3, const ValueType& f_scalar) { return f_mat3*=f_scalar;} // PRQA S 2008 # Technical debt L2 id=01be1bf5b89f266948aa-d5c4eeba2b72a2f6 // PRQA S 2107 # Technical debt L2 id=01be21b975a1fe3a4f1d-0c16fa8776d728ec // PRQA S 2513 # Technical debt L4 id=01be64ae90788beb4436-1200644dd91e3031
        
        /// @dspec{1926}        The SW component "vfc" shall divide each entry of a given 3-dim matrix by
        ///                     a given scalar value and return the resulting 3-dim matrix.
        /// @dsphinx{TMatrix3 - division operator, FUNC_SW_VFC_MATRIX3_DIVISION_OPERATOR, closed, REQ_SW_VFC_3D_MATRIX}
        /// @param f_mat2       TMatrix3 that serves as the source of the division
        /// @param f_scalar     Scalar value used to divide each element value of TMatrix3
        /// @return             Reference to modified TMatrix3
        friend TMatrix3<ValueType>   operator/ (TMatrix3<ValueType> f_mat3, const ValueType& f_scalar) { return f_mat3/=f_scalar;} // PRQA S 2008 # Technical debt L2 id=01be97462e001a04403b-3bdd91fc1fe2c929 // PRQA S 2107 # Technical debt L2 id=01be583d8365f9704ced-57cd373dcfdb723d // PRQA S 2513 # Technical debt L4 id=01bee1ae0c7a847e4d6d-dc8d104a25ea17f8

    private:
        void    divide_assign(const ValueType& rhs, true_t);
        void    divide_assign(const ValueType& rhs, false_t);

    private:
        ValueType    m_data[3][3];
    };

    using CMatrix3i = TMatrix3<int32_t>;
    using CMatrix3f = TMatrix3<float32_t>;
#ifdef VFC_ENABLE_FLOAT64_TYPE
    using CMatrix3d = TMatrix3<float64_t>;
#endif

}    // namespace vfc closed

#include "vfc/geo/vfc_mat3.inl"

#endif //VFC_MAT3_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_mat3.hpp  $
//  Revision 1.11 2007/07/23 09:42:36MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
//  - doxygen grouping (mantis1744)
//  Revision 1.10 2006/11/16 14:41:14CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - replaced tabs with 4 spaces (mantis1294)
//  Revision 1.9 2006/10/26 10:17:57CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - removed explicit template instantiations (mantis1239)
//  - replaced header/footer templates
//  Revision 1.8 2006/07/07 10:37:16CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  -added begin(), end() methods (mantis1121)
//  Revision 1.7 2006/07/07 10:04:57CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  -cosmetics
//  Revision 1.6 2006/02/14 16:16:22CET Muehlmann Karsten (AE-DA/ESA3) * (muk2lr)
//  moved explicit instantiations at very end of file, removes compiler warnings (mantis943)
//  Revision 1.5 2005/12/07 16:17:25CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -added explicit c'tor for setting all elements
//  Revision 1.4 2005/12/07 16:10:07CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -added mat-scalar friend functions
//  Revision 1.3 2005/11/08 08:32:49CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -added explicit template instantiation for int32, float32 and float64 types
//  -added typedefs for int32, float32 and float64 types
//  Revision 1.2 2005/11/07 18:20:58CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -changed project name to vfc/geo
//=============================================================================
