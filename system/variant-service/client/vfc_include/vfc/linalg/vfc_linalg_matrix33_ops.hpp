/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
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
///     $Source: vfc_linalg_matrix33_ops.hpp $
///     $Revision: 1.4 $
///     $Author: gaj2kor $
///     $Date: 2008/08/29 15:04:49MESZ $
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

#ifndef VFC_LINALG_MATRIX33_OPS_HPP_INCLUDED
#define VFC_LINALG_MATRIX33_OPS_HPP_INCLUDED

#include "vfc/linalg/vfc_linalg_matrix33.hpp"
#include "vfc/core/vfc_trig.hpp"

namespace vfc
{    // namespace vfc opened
    namespace linalg
    {    // namespace linalg opened

        //=========================================================================
        //  DOXYGEN ADDTOGROUP vfc_group_linalg_tiny BEGIN
        //-------------------------------------------------------------------------
        /// @addtogroup vfc_group_linalg_tiny
        /// @{
        //-------------------------------------------------------------------------
        //---------------------------------------------------------------------
        /// Returns matrix determinant
        /// @dspec{1115}        The SW component "vfc" shall calculate and return the determinant of a given matrix33 instance.
        /// @dsphinx{TMatrix33 Ops - det(), FUNC_SW_VFC_MATRIX33_OPS_DETERMINANT, closed, REQ_SW_VFC_3D_MATRIX}
        /// @tparam  ValueType  specified class
        /// @param   f_mat      Object of TMatrix33
        /// @return  Returns matrix determinant
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType>
        ValueType                det            (const TMatrix33<ValueType>& f_mat);

        //---------------------------------------------------------------------
        /// Returns matrix trace
        /// @dspec{1114}        The SW component "vfc" shall calculate and return the trace of a given matrix33 instance.
        /// @dsphinx{TMatrix33 Ops - trace(), FUNC_SW_VFC_MATRIX33_OPS_TRACE, closed, REQ_SW_VFC_3D_MATRIX}
        /// @tparam  ValueType  specified class
        /// @param   f_mat      Object of TMatrix33
        /// @return  Returns matrix trace
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType>
        ValueType                trace        (const TMatrix33<ValueType>& f_mat);

        //---------------------------------------------------------------------
        /// Returns the inverse of given matrix
        /// @dspec{1113}        The SW component "vfc" shall calculate and return the inverse matrix of a given matrix33 instance.
        /// @dsphinx{TMatrix33 Ops - inverse(), FUNC_SW_VFC_MATRIX33_OPS_INVERSE, closed, REQ_SW_VFC_3D_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
        /// @tparam  ValueType  specified class
        /// @param   f_mat      Object of TMatrix33
        /// @return  Returns matrix inverse
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType>
        TMatrix33<ValueType>      inverse        (const TMatrix33<ValueType>& f_mat);

        //---------------------------------------------------------------------
        /// Sets given matrix to a rotation matrix about x-axis with specified angle
        /// @dspec{1112}     The SW component "vfc" shall initialize a matrix33 instance from given axis and the
        ///                  given angle parameters.
        /// @dsphinx{TMatrix33 Ops - fromXAxisRotation(), FUNC_SW_VFC_MATRIX33_OPS_FROM_X_AXIS_ROTATION, closed, REQ_SW_VFC_3D_MATRIX}
        /// @tparam  ValueType the type of entries of the resulting matrix
        /// @tparam  AnglePrec the type used for specifying the angle
        /// @param   f_mat     Object of TMatrix33
        /// @param   f_angleX  Object of TRadian<AnglePrec>
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, typename AnglePrec>
        void fromXAxisRotation (TMatrix33<ValueType>& f_mat,
                                const TRadian<AnglePrec>& f_angleX);

        //---------------------------------------------------------------------
        /// Sets given matrix to a rotation matrix about y-axis with specified angle
        /// @dspecref{1112}
        /// @dsphinx{TMatrix33 Ops - fromYAxisRotation(), FUNC_SW_VFC_MATRIX33_OPS_FROM_Y_AXIS_ROTATION, closed, REQ_SW_VFC_3D_MATRIX}
        /// @tparam  ValueType the type of entries of the resulting matrix
        /// @tparam  AnglePrec the type used for specifying the angle
        /// @param   f_mat     Object of TMatrix33
        /// @param   f_angleY  Object of TRadian<AnglePrec>
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, typename AnglePrec>
        void fromYAxisRotation (TMatrix33<ValueType>& f_mat,
                                const TRadian<AnglePrec>& f_angleY);

        //---------------------------------------------------------------------
        /// Sets given matrix to a rotation matrix about z-axis with specified angle
        /// @dspecref{1112}
        /// @dsphinx{TMatrix33 Ops - fromZAxisRotation(), FUNC_SW_VFC_MATRIX33_OPS_FROM_Z_AXIS_ROTATION, closed, REQ_SW_VFC_3D_MATRIX}
        /// @tparam  ValueType the type of entries of the resulting matrix
        /// @tparam  AnglePrec the type used for specifying the angle
        /// @param   f_mat     Object of TMatrix33
        /// @param   f_angleZ  Object of TRadian<AnglePrec>
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, typename AnglePrec>
        void fromZAxisRotation (TMatrix33<ValueType>& f_mat,
                                const TRadian<AnglePrec>& f_angleZ);

        //---------------------------------------------------------------------
        /// Sets given matrix to a concatenated rotation matrix from specified angles
        /// @dspecref{1112}
        /// @dsphinx{TMatrix33 Ops - fromZYXAxisRotation(), FUNC_SW_VFC_MATRIX33_OPS_FROM_ZYX_AXIS_ROTATION, closed, REQ_SW_VFC_3D_MATRIX}
        /// @tparam  ValueType the type of entries of the resulting matrix
        /// @tparam  AnglePrec the type used for specifying the angles
        /// @param   f_mat     Object of TMatrix33
        /// @param   f_angleX  Object of TRadian<AnglePrec>
        /// @param   f_angleY  Object of TRadian<AnglePrec>
        /// @param   f_angleZ  Object of TRadian<AnglePrec>
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, typename AnglePrec>
        void fromZYXAxisRotation (TMatrix33<ValueType>& f_mat,
                                const TRadian<AnglePrec>& f_angleX,
                                const TRadian<AnglePrec>& f_angleY,
                                const TRadian<AnglePrec>& f_angleZ);

#ifdef VFC_ENABLE_QM_MATH
        // Non qualified functions for ASIL moved to separate namespace
        namespace only_qm
        {
            template <class ValueType, typename AnglePrec>
            void fromXAxisRotation(TMatrix33<ValueType>& f_mat,
                const TRadian<AnglePrec>& f_angleX);

            template <class ValueType, typename AnglePrec>
            void fromYAxisRotation(TMatrix33<ValueType>& f_mat,
                const TRadian<AnglePrec>& f_angleY);

            template <class ValueType, typename AnglePrec>
            void fromZAxisRotation(TMatrix33<ValueType>& f_mat,
                const TRadian<AnglePrec>& f_angleZ);

            template <class ValueType, typename AnglePrec>
            void fromZYXAxisRotation(TMatrix33<ValueType>& f_mat,
                const TRadian<AnglePrec>& f_angleX,
                const TRadian<AnglePrec>& f_angleY,
                const TRadian<AnglePrec>& f_angleZ);
        }
#endif

        //=========================================================================
        //  DOXYGEN ADDTOGROUP vfc_group_linalg_tiny END
        //-------------------------------------------------------------------------
        /// @}
        //-------------------------------------------------------------------------

    }    // namespace linalg closed
}    // namespace vfc closed

#include "vfc/linalg/vfc_linalg_matrix33_ops.inl"

#endif //VFC_LINALG_MATRIX33_OPS_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_matrix33_ops.hpp  $
//  Revision 1.4 2008/08/29 15:04:49MESZ gaj2kor
//  Addition of doxygen ingroup comment  (Mantis :2269)
//  Revision 1.3 2008/07/31 14:08:27IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  doxy comments added ( Mantis :- 1744 )
//  Revision 1.2 2007/06/22 18:40:00IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  - corrected redeclared function parameter names (mantis 1692)
//  Revision 1.1 2007/05/09 10:21:21CEST Jaeger Thomas (AE-DA/ESA3) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================

