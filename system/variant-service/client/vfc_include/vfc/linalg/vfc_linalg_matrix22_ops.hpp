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
///     $Source: vfc_linalg_matrix22_ops.hpp $
///     $Revision: 1.4 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2016/01/27 11:38:37MEZ $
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

#ifndef VFC_LINALG_MATRIX22_OPS_HPP_INCLUDED
#define VFC_LINALG_MATRIX22_OPS_HPP_INCLUDED

#include "vfc/linalg/vfc_linalg_matrix22.hpp"

namespace vfc
{    // namespace vfc opened
    namespace linalg
    {
        //=========================================================================
        //  DOXYGEN ADDTOGROUP vfc_group_linalg_tiny BEGIN
        //-------------------------------------------------------------------------
        /// @addtogroup vfc_group_linalg_tiny
        /// @{
        //-------------------------------------------------------------------------

        //---------------------------------------------------------------------
        /// Function to find out the determinant of 2X2 matrix
        /// @dspec{1107}        The SW component "vfc" shall calculate and return the determinant of a given matrix22 instance.
        /// @dsphinx{TMatrix22 Ops - det(), FUNC_SW_VFC_MATRIX22_OPS_DETERMINANT, closed, REQ_SW_VFC_2D_MATRIX}
        /// @tparam  ValueType  specified class
        /// @param   mat        Object of TMatrix22
        /// @return  Returns the determinant of 2X2 matrix
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType>
        ValueType                det            (const TMatrix22<ValueType>& mat);

        //---------------------------------------------------------------------
        /// Function to find out the trace of 2X2 matrix
        /// @dspec{1106}        The SW component "vfc" shall calculate and return the trace of a given matrix22 instance.
        /// @dsphinx{TMatrix22 Ops - trace(), FUNC_SW_VFC_MATRIX22_OPS_TRACE, closed, REQ_SW_VFC_2D_MATRIX}
        /// @tparam  ValueType  specified class
        /// @param   mat        Object of TMatrix22
        /// @return  Returns the trace of 2X2 matrix
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType>
        ValueType                trace        (const TMatrix22<ValueType>& mat);

        //---------------------------------------------------------------------
        /// Function to find out the inverse of 2X2 matrix
        /// @dspec{1105}        The SW component "vfc" shall calculate and return the inverse matrix of a given matrix22 instance.
        /// @dsphinx{TMatrix22 Ops - inverse(), FUNC_SW_VFC_MATRIX22_OPS_INVERSE, closed, REQ_SW_VFC_2D_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
        /// @tparam  ValueType  specified class
        /// @param   mat        Object of TMatrix22
        /// @return  Returns the inverse of 2X2 matrix
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType>
        TMatrix22<ValueType>        inverse        (const TMatrix22<ValueType>& mat);

        //=========================================================================
        //  DOXYGEN ADDTOGROUP vfc_group_linalg_tiny END
        //-------------------------------------------------------------------------
        /// @}
        //-------------------------------------------------------------------------


    }    // namespace linalg closed
}    // namespace vfc closed

#include "vfc/linalg/vfc_linalg_matrix22_ops.inl"

#endif //VFC_LINALG_MATRIX22_OPS_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_matrix22_ops.hpp  $
//  Revision 1.4 2016/01/27 11:38:37MEZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - wrong documentation for trace (mantis0004037)
//  Revision 1.3 2008/08/29 15:04:47MESZ gaj2kor
//  Addition of doxygen ingroup comment  (Mantis :2269)
//  Revision 1.2 2008/07/31 14:08:25IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  doxy comments added ( Mantis :- 1744 )
//  Revision 1.1 2007/05/09 13:51:20IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================

