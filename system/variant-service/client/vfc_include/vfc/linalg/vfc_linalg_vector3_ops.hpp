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
///     $Source: vfc_linalg_vector3_ops.hpp $
///     $Revision: 1.5 $
///     $Author: Muehlmann Karsten (CC/EYN2) (MUK2LR) $
///     $Date: 2010/07/23 18:09:04MESZ $
///     $Locker:  $
///     $Name:  $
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

#ifndef VFC_LINALG_VECTOR3_OPS_HPP_INCLUDED
#define VFC_LINALG_VECTOR3_OPS_HPP_INCLUDED

#include "vfc/linalg/vfc_linalg_vectorn.hpp"
#include "vfc/core/vfc_static_assert.hpp"

// forward declarations
namespace vfc
{  // namespace vfc opened

    namespace linalg
    {  // namespace linalg opened

        template <vfc::int32_t RowValue, vfc::int32_t ColValue>
        struct TStaticRectangle;

        //-------------------------------------------------------------------------
        // conditional doxygen documentation
        /// @cond VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

        namespace intern
        {   // namespace intern opened

            template <class ValueType, class OperatorType, class ShapeType>
            class TExp1D;

        }   // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

        template<class ValueType, class DerivedType, class ShapeType>
        class TVectorBase;

    }   // namespace linalg closed

}   // namespace vfc closed



namespace vfc
{// namespace vfc opened

    namespace linalg
    {// namespace linalg opened

        //=========================================================================
        //  DOXYGEN ADDTOGROUP vfc_group_linalg BEGIN
        //-------------------------------------------------------------------------
        /// @addtogroup vfc_group_linalg
        /// @{
        //-------------------------------------------------------------------------
        //---------------------------------------------------------------------
        /// cross function overload:
        /// Calculates cross product of two static vectors
        /// returns a vector
        /// static asserts if the vector size is not equal to 3
        /// @dspec{1184}     The SW component "vfc" shall calculate and return the cross product for two given
        ///                  vectors each of which can be given as a vector3 instance or 1D linear algebra expression.
        /// @dsphinx{TVector3 operations - cross() of two vectors, FUNC_SW_VFC_LINALG_VECTOR3_OPS_CROSS_2_VECTORS, closed, REQ_SW_VFC_3D_VECTOR}
        /// @tparam ValueType   Data type
        /// @tparam RowValue    Number of rows
        /// @tparam Vector1Type Derived vector type of the first given vector
        /// @tparam Vector2Type Derived vector type of the second given vector
        /// @param f_op1_r      Object for TVectorBase
        /// @param f_op2_r      Object for TVectorBase
        /// @param f_op1_r      Object for TVectorBase
        /// @param f_op2_r      Object for TVectorBase
        /// @return Returns a vector
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template<class ValueType, vfc::int32_t RowValue, class Vector1Type, class Vector2Type>
        TVectorN<ValueType, RowValue>
        cross (const TVectorBase<ValueType, Vector1Type,
                TStaticRectangle<RowValue, 1> >& f_op1_r,
            const TVectorBase<ValueType, Vector2Type,
                TStaticRectangle<RowValue, 1> >& f_op2_r);

        //---------------------------------------------------------------------
        /// cross function overload:
        /// Calculates cross product of a static vector and a 1d expression
        /// returns a vector
        /// static asserts if the vector size is not equal to 3
        /// @dspecref{1184}
        /// @dsphinx{TVector3 operations - cross() of vector and 1D expression, FUNC_SW_VFC_LINALG_VECTOR3_OPS_CROSS_VECTOR_EXP1D, closed, REQ_SW_VFC_3D_VECTOR}
        /// @tparam ValueType   Data type
        /// @tparam RowValue    Number of rows
        /// @tparam VectorType  Derived vector type of the given vector
        /// @tparam OperatorType Operator type of the given `TExp1D`
        /// @param f_op1_r      Object for TVectorBase
        /// @param f_op2_r      Object for TExp1D
        /// @return Returns a vector
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template<class ValueType, vfc::int32_t RowValue, class VectorType, class OperatorType>
        TVectorN<ValueType, RowValue>
        cross (const TVectorBase<ValueType, VectorType,
                TStaticRectangle<RowValue, 1> >& f_op1_r,
            const intern::TExp1D<ValueType, OperatorType,
                TStaticRectangle<RowValue, 1> >& f_op2_r);

        //---------------------------------------------------------------------
        /// cross function overload:
        /// Calculates cross product of a 1d expression and a static vector
        /// returns a vector
        /// static asserts if the vector size is not equal to 3
        /// @dspecref{1184}
        /// @dsphinx{TVector3 operations - cross() of 1D expression and vector, FUNC_SW_VFC_LINALG_VECTOR3_OPS_CROSS_EXP1D_VECTOR, closed, REQ_SW_VFC_3D_VECTOR}
        /// @tparam ValueType   Data type
        /// @tparam RowValue    Number of rows
        /// @tparam VectorType  Derived vector type of the given vector
        /// @tparam OperatorType Operator type of the given `TExp1D`
        /// @param f_op1_r      Object for TExp1D
        /// @param f_op2_r      Object for TVectorBase
        /// @return Returns a vector
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template<class ValueType, vfc::int32_t RowValue, class VectorType, class OperatorType>
        TVectorN<ValueType, RowValue>
        cross (const intern::TExp1D<ValueType, OperatorType,
                TStaticRectangle<RowValue, 1> >& f_op1_r,
            const TVectorBase<ValueType, VectorType,
                TStaticRectangle<RowValue, 1> >& f_op2_r);

        //---------------------------------------------------------------------
        /// cross function overload:
        /// Calculates cross product of two 1d expressions
        /// returns a vector
        /// static asserts if the vector size is not equal to 3
        /// @dspecref{1184}
        /// @dsphinx{TVector3 operations - cross() of two 1D expressions, FUNC_SW_VFC_LINALG_VECTOR3_OPS_CROSS_2_EXP1D, closed, REQ_SW_VFC_3D_VECTOR}
        /// @tparam ValueType   Data type
        /// @tparam RowValue    Number of rows
        /// @tparam Operator1Type Operator type of the first given `TExp1D`
        /// @tparam Operator2Type Operator type of the second given `TExp1D`
        /// @param f_op1_r      Object for TExp1D
        /// @param f_op2_r      Object for TExp1D
        /// @return Returns a vector
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template<class ValueType, vfc::int32_t RowValue, class Operator1Type, class Operator2Type>
        TVectorN<ValueType, RowValue>
        cross (const intern::TExp1D<ValueType, Operator1Type,
                TStaticRectangle<RowValue, 1> >& f_op1_r,
            const intern::TExp1D<ValueType, Operator2Type,
                TStaticRectangle<RowValue, 1> >& f_op2_r);

        //---------------------------------------------------------------------
        /// area function overload:
        /// @dspec{1183}     The SW component "vfc" shall calculate and return the area spanned by two given
        ///                  vectors each of which can be given as vector3 instance or a 1D linear algebra expression.
        /// @dsphinx{TVector3 operations - area() spanned by two vectors, FUNC_SW_VFC_LINALG_VECTOR3_OPS_AREA_2_VECTORS, closed, REQ_SW_VFC_3D_VECTOR}
        /// @tparam ValueType   Data type
        /// @tparam RowValue    Number of rows
        /// @tparam Vector1Type Derived vector type of the first given vector
        /// @tparam Vector2Type Derived vector type of the second given vector
        /// @param f_op1_r      Object for TVectorBase
        /// @param f_op2_r      Object for TVectorBase
        /// @return Returns scalar value of type ValueType
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template<class ValueType, vfc::int32_t RowValue, class Vector1Type, class Vector2Type>
        ValueType
        area (const TVectorBase<ValueType, Vector1Type,
                TStaticRectangle<RowValue, 1> >& f_op1_r,
            const TVectorBase<ValueType, Vector2Type,
                TStaticRectangle<RowValue, 1> >& f_op2_r);

        //---------------------------------------------------------------------
        /// area function overload:
        /// @dspecref{1183}
        /// @dsphinx{TVector3 operations - area() spanned by vector and 1D expression, FUNC_SW_VFC_LINALG_VECTOR3_OPS_AREA_VECTOR_EXP1D, closed, REQ_SW_VFC_3D_VECTOR}
        /// @tparam ValueType   Data type
        /// @tparam RowValue    Number of rows
        /// @tparam VectorType  Derived vector type of the given vector
        /// @tparam OperatorType Operator type of the given `TExp1D`
        /// @param f_op1_r      Object for TVectorBase
        /// @param f_op2_r      Object for TExp1D
        /// @return Returns scalar value of type ValueType
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template<class ValueType, vfc::int32_t RowValue, class VectorType, class OperatorType>
        ValueType
        area (const TVectorBase<ValueType, VectorType,
                TStaticRectangle<RowValue, 1> >& f_op1_r,
            const intern::TExp1D<ValueType, OperatorType,
                TStaticRectangle<RowValue, 1> >& f_op2_r);

        //---------------------------------------------------------------------
        /// area function overload:
        /// @dspecref{1183}
        /// @dsphinx{TVector3 operations - area() spanned by 1D expression and vector, FUNC_SW_VFC_LINALG_VECTOR3_OPS_AREA_EXP1D_VECTOR, closed, REQ_SW_VFC_3D_VECTOR}
        /// @tparam ValueType   Data type
        /// @tparam RowValue    Number of rows
        /// @tparam VectorType  Derived vector type of the given vector
        /// @tparam OperatorType Operator type of the given `TExp1D`
        /// @param f_op1_r      Object for TExp1D
        /// @param f_op2_r      Object for TVectorBase
        /// @return Returns scalar value of type ValueType
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template<class ValueType, vfc::int32_t RowValue, class VectorType, class OperatorType>
        ValueType
        area (const intern::TExp1D<ValueType, OperatorType,
                TStaticRectangle<RowValue, 1> >& f_op1_r,
            const TVectorBase<ValueType, VectorType,
                TStaticRectangle<RowValue, 1> >& f_op2_r);

        //---------------------------------------------------------------------
        /// area function overload:
        /// @dspecref{1183}
        /// @dsphinx{TVector3 operations - area() spanned by two 1D expressions, FUNC_SW_VFC_LINALG_VECTOR3_OPS_AREA_2_EXP1D, closed, REQ_SW_VFC_3D_VECTOR}
        /// @tparam ValueType   Data type
        /// @tparam RowValue    Number of rows
        /// @tparam Operator1Type Operator type of the first given `TExp1D`
        /// @tparam Operator2Type Operator type of the second given `TExp1D`
        /// @param f_op1_r      Object for TExp1D
        /// @param f_op2_r      Object for TExp1D
        /// @return Returns scalar value of type ValueType
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template<class ValueType, vfc::int32_t RowValue, class Operator1Type, class Operator2Type>
        ValueType
        area (const intern::TExp1D<ValueType, Operator1Type,
                TStaticRectangle<RowValue, 1> >& f_op1_r,
            const intern::TExp1D<ValueType, Operator2Type,
                TStaticRectangle<RowValue, 1> >& f_op2_r);

        //=========================================================================
        //  DOXYGEN ADDTOGROUP vfc_group_linalg END
        //-------------------------------------------------------------------------
        /// @}
        //-------------------------------------------------------------------------

    }   // namespace linalg closed


}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_vector3_ops.inl"

#endif //VFC_LINALG_VECTOR3_OPS_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_vector3_ops.hpp  $
//  Revision 1.5 2010/07/23 18:09:04MESZ Muehlmann Karsten (CC/EYN2) (MUK2LR)
//  removed double definition (mantis2230)
//  Revision 1.4 2009/03/25 14:48:28CET Gaurav Jain (RBEI/EAC1) (gaj2kor)
//  -Wrap vfc::linalg::intern members with doxygen statements for conditional documentation generation. (mantis 1758)
//  Revision 1.3 2008/08/29 18:35:04IST Gaurav Jain (RBEI/EAE5) (gaj2kor)
//  Addition of doxygen ingroup comment  (Mantis :2269)
//  Revision 1.2 2008/07/31 14:08:51IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  doxy comments added ( Mantis :- 1744 )
//  Revision 1.1 2007/05/09 13:51:28IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================
