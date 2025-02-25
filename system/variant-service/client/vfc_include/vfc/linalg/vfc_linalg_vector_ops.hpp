//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2007 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorised copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname:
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
//        Name: dkn2kor
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_linalg_vector_ops.hpp $
///     $Revision: 1.4 $
///     $Author: gaj2kor $
///     $Date: 2009/03/25 14:48:25MEZ $
///     $Locker:  $
///     $Name: 0032 RC1  $
///     $State: in_work $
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

#ifndef VFC_LINALG_VECTOR_OPS_HPP_INCLUDED
#define VFC_LINALG_VECTOR_OPS_HPP_INCLUDED

#include "vfc/linalg/vfc_linalg_vector.hpp"

// forward declarations
namespace vfc
{  // namespace vfc opened

    namespace linalg
    {  // namespace linalg opened

        //-------------------------------------------------------------------------
        // conditional doxygen documentation
        /// @cond VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

        namespace intern
        {  // namespace intern opened

            template <class ValueType, class OperatorType, class ShapeType>
            class TExp1D;

        }   // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

    }   // namespace linalg closed

}   // namespace vfc closed


namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        //=========================================================================
        //  DOXYGEN ADDTOGROUP vfc_group_linalg BEGIN
        //-------------------------------------------------------------------------
        /// @addtogroup vfc_group_linalg
        /// @{
        //-------------------------------------------------------------------------

        //---------------------------------------------------------------------
        /// @dspec{3139}     The SW component "vfc" shall calculate and return the cross product for two given
        ///                  vectors each of which can be given as a vector base instance or 1D linear algebra expression.
        /// @dsphinx{TVector operations - cross() of two vectors, FUNC_SW_VFC_LINALG_VECTOR_OPS_CROSS_2_VECTORS, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
        /// @brief
        /// cross function overload:
        /// Calculates cross product of two vectors and returns a vector
        /// Asserts if the vector size is not equal to 3
        /// Only usable with dynamic vectors and `VFC_ENABLE_MALLOC`
        /// @tparam ValueType   Data type
        /// @tparam Vector1Type Derived vector type of the first given vector
        /// @tparam Vector2Type Derived vector type of the second given vector
        /// @tparam Shape1Type  Shape type of the first given vector
        /// @tparam Shape2Type  Shape type of the second given vector
        /// @param f_op1_r      Object for TVectorBase
        /// @param f_op2_r      Object for TVectorBase
        /// @return  Returns a vector
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class Vector1Type, class Vector2Type,
                    class Shape1Type, class Shape2Type>
        TVector<ValueType>
        cross (
            const TVectorBase<ValueType, Vector1Type, Shape1Type>& f_op1_r,
            const TVectorBase<ValueType, Vector2Type, Shape2Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// @dspecref{3139}
        /// @dsphinx{TVector operations - cross() of vector and 1D expression, FUNC_SW_VFC_LINALG_VECTOR_OPS_CROSS_VECTOR_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
        /// @brief
        /// cross function overload:
        /// Calculates cross product of a vector and a 1d expression and returns a vector
        /// Asserts if the vector size is not equal to 3
        /// Only usable with dynamic vectors and `VFC_ENABLE_MALLOC`
        /// @tparam ValueType   Data type
        /// @tparam VectorType  Derived vector type of the given vector
        /// @tparam OperatorType Operator type of the given `TExp1D`
        /// @tparam Shape1Type  Shape type of the first given vector
        /// @tparam Shape2Type  Shape type of the second given vector
        /// @param f_op1_r      Object for TVectorBase
        /// @param f_op2_r      Object for TExp1D
        /// @return  Returns a vector
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class VectorType, class OperatorType,
                    class Shape1Type, class Shape2Type>
        TVector<ValueType>
        cross (
            const TVectorBase<ValueType, VectorType, Shape1Type>& f_op1_r,
            const intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// @dspecref{3139}
        /// @dsphinx{TVector operations - cross() of 1D expression and vector, FUNC_SW_VFC_LINALG_VECTOR_OPS_CROSS_EXP1D_VECTOR, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
        /// @brief
        /// cross function overload:
        /// Calculates cross product of a 1d expression and a vector and returns a vector
        /// Asserts if the vector size is not equal to 3
        /// Only usable with dynamic vectors and `VFC_ENABLE_MALLOC`
        /// @tparam ValueType   Data type
        /// @tparam VectorType  Derived vector type of the given vector
        /// @tparam OperatorType Operator type of the given `TExp1D`
        /// @tparam Shape1Type  Shape type of the first given vector
        /// @tparam Shape2Type  Shape type of the second given vector
        /// @param f_op1_r      Object for TExp1D
        /// @param f_op2_r      Object for TVectorBase
        /// @return  Returns a vector
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class VectorType, class OperatorType,
                    class Shape1Type, class Shape2Type>
        TVector<ValueType>
        cross (
            const intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op1_r,
            const TVectorBase<ValueType, VectorType, Shape1Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// @dspecref{3139}
        /// @dsphinx{TVector operations - cross() of two 1D expressions, FUNC_SW_VFC_LINALG_VECTOR_OPS_CROSS_2_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
        /// @brief
        /// cross function overload:
        /// Calculates cross product of two 1d expressions and returns a vector
        /// Asserts if the vector size is not equal to 3
        /// Only usable with dynamic vectors and `VFC_ENABLE_MALLOC`
        /// @tparam ValueType   Data type
        /// @tparam VectorType  Derived vector type of the given vector
        /// @tparam OperatorType Operator type of the given `TExp1D`
        /// @tparam Shape1Type  Shape type of the first given vector
        /// @tparam Shape2Type  Shape type of the second given vector
        /// @param f_op1_r      Object for TExp1D
        /// @param f_op2_r      Object for TExp1D
        /// @return  Returns a vector
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class Operator1Type, class Operator2Type,
                    class Shape1Type, class Shape2Type>
        TVector<ValueType>
        cross (
            const intern::TExp1D<ValueType, Operator1Type, Shape1Type>& f_op1_r,
            const intern::TExp1D<ValueType, Operator2Type, Shape2Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// @dspec{3140}     The SW component "vfc" shall calculate and return the area spanned by two given vectors,
        ///                  each of which can be given as a vector base instance or a linear algebra expression.
        /// @dsphinx{TVector operations - area() spanned by two vectors, FUNC_SW_VFC_LINALG_VECTOR_OPS_AREA_2_VECTORS, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
        /// @brief
        /// Area function overload:
        /// Asserts if the size of the inputs are not equal and not equal to 3 or 2
        /// @tparam ValueType   Data type
        /// @tparam Vector1Type Derived vector type of the first given vector
        /// @tparam Vector2Type Derived vector type of the second given vector
        /// @tparam Shape1Type  Shape type of the first given vector
        /// @tparam Shape2Type  Shape type of the second given vector
        /// @param f_op1_r      Object for TVectorBase
        /// @param f_op2_r      Object for TVectorBase
        /// @return  Returns a scalar value of type ValueType
        /// @author  jat2hi
        //---------------------------------------------------------------------
       template <class ValueType, class Vector1Type, class Vector2Type,
                    class Shape1Type, class Shape2Type>
        ValueType
        area (
            const TVectorBase<ValueType, Vector1Type, Shape1Type>& f_op1_r,
            const TVectorBase<ValueType, Vector2Type, Shape2Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// @dspecref{3140}
        /// @dsphinx{TVector operations - area() spanned by vector and 1D expression, FUNC_SW_VFC_LINALG_VECTOR_OPS_AREA_VECTOR_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
        /// @brief
        /// Area function overload:
        /// Asserts if the size of the inputs are not equal and not equal to 3 or 2
        /// @tparam ValueType   Data type
        /// @tparam VectorType  Derived vector type of the given vector
        /// @tparam OperatorType Operator type of the given `TExp1D`
        /// @tparam Shape1Type  Shape type of the first given vector
        /// @tparam Shape2Type  Shape type of the second given vector
        /// @param f_op1_r      Object for TVectorBase
        /// @param f_op2_r      Object for TExp1D
        /// @return  Returns a scalar value of type ValueType
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class VectorType, class OperatorType,
                    class Shape1Type, class Shape2Type>
        ValueType
        area (
            const TVectorBase<ValueType, VectorType, Shape1Type>& f_op1_r,
            const intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// @dspecref{3140}
        /// @dsphinx{TVector operations - area() spanned by 1D expression and vector, FUNC_SW_VFC_LINALG_VECTOR_OPS_AREA_EXP1D_VECTOR, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
        /// @brief
        /// Area function overload:
        /// Asserts if the size of the inputs are not equal and not equal to 3 or 2
        /// @tparam ValueType   Data type
        /// @tparam VectorType  Derived vector type of the given vector
        /// @tparam OperatorType Operator type of the given `TExp1D`
        /// @tparam Shape1Type  Shape type of the first given vector
        /// @tparam Shape2Type  Shape type of the second given vector
        /// @param f_op1_r      Object for TExp1D
        /// @param f_op2_r      Object for TVectorBase
        /// @return  Returns a scalar value of type ValueType
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class VectorType, class OperatorType,
                    class Shape1Type, class Shape2Type>
        ValueType
        area (
            const intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op1_r,
            const TVectorBase<ValueType, VectorType, Shape1Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// @dspecref{3140}
        /// @dsphinx{TVector operations - area() spanned by two 1D expressions, FUNC_SW_VFC_LINALG_VECTOR_OPS_AREA_2_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
        /// @brief
        /// Area function overload:
        /// Asserts if the size of the inputs are not equal and not equal to 3 or 2
        /// @tparam ValueType   Data type
        /// @tparam VectorType  Derived vector type of the given vector
        /// @tparam OperatorType Operator type of the given `TExp1D`
        /// @param f_op1_r      Object for TExp1D
        /// @param f_op2_r      Object for TExp1D
        /// @return  Returns a scalar value of type ValueType
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class Operator1Type, class Operator2Type,
                    class Shape1Type, class Shape2Type>
        ValueType
        area (
            const intern::TExp1D<ValueType, Operator1Type, Shape1Type>& f_op1_r,
            const intern::TExp1D<ValueType, Operator2Type, Shape2Type>& f_op2_r);

        //=========================================================================
        //  DOXYGEN ADDTOGROUP vfc_group_linalg END
        //-------------------------------------------------------------------------
        /// @}
        //-------------------------------------------------------------------------

        }   // namespace linalg closed


}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_vector_ops.inl"

#endif //VFC_LINALG_VECTOR_OPS_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_vector_ops.hpp  $
//  Revision 1.4 2009/03/25 14:48:25MEZ gaj2kor
//  -Wrap vfc::linalg::intern members with doxygen statements for conditional documentation generation. (mantis 1758)
//  Revision 1.3 2008/08/29 18:35:02IST Gaurav Jain (RBEI/EAE5) (gaj2kor)
//  Addition of doxygen ingroup comment  (Mantis :2269)
//  Revision 1.2 2008/07/31 14:08:46IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  doxy comments added ( Mantis :- 1744 )
//  Revision 1.1 2007/05/09 13:51:29IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================
