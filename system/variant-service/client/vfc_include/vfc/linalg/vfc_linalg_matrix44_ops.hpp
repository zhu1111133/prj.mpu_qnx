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
///     $Source: vfc_linalg_matrix44_ops.hpp $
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

#ifndef VFC_LINALG_MATRIX44_OPS_HPP_INCLUDED
#define VFC_LINALG_MATRIX44_OPS_HPP_INCLUDED

#include "vfc/linalg/vfc_linalg_matrix44.hpp"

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
        /// Function to find out the determinant of 4X4 matrix
        /// Method: Laplace Expansion
        /// @dspec{1123}     The SW component "vfc" shall calculate and return the determinant of a given matrix44 instance.
        /// @dsphinx{TMatrix44 Ops - det(), FUNC_SW_VFC_MATRIX44_OPS_DETERMINANT, closed, REQ_SW_VFC_4D_MATRIX}
        /// @tparam  ValueType specified class
        /// @param   mat     Object of TMatrix44
        /// @return  Returns matrix determinant
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType>
        ValueType                det            (const TMatrix44<ValueType>& mat);

        //---------------------------------------------------------------------
        /// Function to find out the trace of 4X4 matrix
        /// Method: Computes the sum of the elements along the main diagonal
        /// @dspec{1122}     The SW component "vfc" shall calculate and return the trace of a given matrix44 instance.
        /// @dsphinx{TMatrix44 Ops - trace(), FUNC_SW_VFC_MATRIX44_OPS_TRACE, closed, REQ_SW_VFC_4D_MATRIX}
        /// @tparam  ValueType specified class
        /// @param   mat     Object of TMatrix44
        /// @return  Returns matrix trace
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType>
        ValueType                trace        (const TMatrix44<ValueType>& mat);

        //---------------------------------------------------------------------
        /// Function to find out the inverse of 4X4 matrix
        /// Method: Cramer's rule
        /// @dspec{1121}     The SW component "vfc" shall calculate and return the inverse matrix of a given matrix44 instance.
        /// @dsphinx{TMatrix44 Ops - inverse(), FUNC_SW_VFC_MATRIX44_OPS_INVERSE, closed, REQ_SW_VFC_4D_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
        /// @tparam  ValueType specified class
        /// @param   mat     Object of TMatrix44
        /// @return  Returns matrix inverse
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType>
        TMatrix44<ValueType>        inverse        (const TMatrix44<ValueType>& mat);

        //=========================================================================
        //  DOXYGEN ADDTOGROUP vfc_group_linalg_tiny END
        //-------------------------------------------------------------------------
        /// @}
        //-------------------------------------------------------------------------
        namespace intern
        {
            /// @brief Bundle of functions to calculate the determinant's of a 4X4 matrix sub matrix.
            /// @details Those determinant functions are used to calculate the determinant or invariant of a 4X4 matrix
            ///          based on the laplace expansion method. All those determinant functions has been grouped
            ///          with in this struct to emphasize the relation among each other and the among the
            ///          4X4 matrix. Additionally the maintainability should be improved via this design.
            /// @tparam  ValueType specified class of 4X4 matrix
            template <class ValueType>
            struct Determinant
            {
                /// @brief Calculate determinant a of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant a.
                static constexpr const ValueType a (const TMatrix44<ValueType>& mat) { return (mat(0,2) * mat(1,3) - mat(0,3) * mat(1,2)); }

                /// @brief Calculate determinant b of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant b.
                static constexpr const ValueType b (const TMatrix44<ValueType>& mat) { return (mat(0,1) * mat(1,3) - mat(0,3) * mat(1,1)); }

                /// @brief Calculate determinant c of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant c.
                static constexpr const ValueType c (const TMatrix44<ValueType>& mat) { return (mat(0,1) * mat(1,2) - mat(0,2) * mat(1,1)); }

                /// @brief Calculate determinant d of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant d.
                static constexpr const ValueType d (const TMatrix44<ValueType>& mat) { return (mat(0,0) * mat(1,3) - mat(1,0) * mat(0,3)); }

                /// @brief Calculate determinant e of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant e.
                static constexpr const ValueType e (const TMatrix44<ValueType>& mat) { return (mat(0,0) * mat(1,2) - mat(1,0) * mat(0,2)); }

                /// @brief Calculate determinant f of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant f.
                static constexpr const ValueType f (const TMatrix44<ValueType>& mat) { return (mat(0,0) * mat(1,1) - mat(1,0) * mat(0,1)); }

                /// @brief Calculate determinant g of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant g.
                static constexpr const ValueType g (const TMatrix44<ValueType>& mat) { return (mat(2,2) * mat(3,3) - mat(2,3) * mat(3,2)); }

                /// @brief Calculate determinant h of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant h.
                static constexpr const ValueType h (const TMatrix44<ValueType>& mat) { return (mat(1,2) * mat(3,3) - mat(1,3) * mat(3,2)); }

                /// @brief Calculate determinant i of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant i.
                static constexpr const ValueType i (const TMatrix44<ValueType>& mat) { return (mat(1,2) * mat(2,3) - mat(1,3) * mat(2,2)); }

                /// @brief Calculate determinant j of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant j.
                static constexpr const ValueType j (const TMatrix44<ValueType>& mat) { return (mat(2,1) * mat(3,3) - mat(2,3) * mat(3,1)); }

                /// @brief Calculate determinant k of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant k.
                static constexpr const ValueType k (const TMatrix44<ValueType>& mat) { return (mat(1,1) * mat(3,3) - mat(1,3) * mat(3,1)); }

                /// @brief Calculate determinant l of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant l.
                static constexpr const ValueType l (const TMatrix44<ValueType>& mat) { return (mat(1,1) * mat(2,3) - mat(1,3) * mat(2,1)); }

                /// @brief Calculate determinant m of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant m.
                static constexpr const ValueType m (const TMatrix44<ValueType>& mat) { return (mat(2,1) * mat(3,2) - mat(2,2) * mat(3,1)); }

                /// @brief Calculate determinant n of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant n.
                static constexpr const ValueType n (const TMatrix44<ValueType>& mat) { return (mat(1,1) * mat(3,2) - mat(1,2) * mat(3,1)); }

                /// @brief Calculate determinant o of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant o.
                static constexpr const ValueType o (const TMatrix44<ValueType>& mat) { return (mat(1,1) * mat(2,2) - mat(1,2) * mat(2,1)); }

                /// @brief Calculate determinant p of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant p.
                static constexpr const ValueType p (const TMatrix44<ValueType>& mat) { return (mat(0,2) * mat(3,3) - mat(0,3) * mat(3,2)); }

                /// @brief Calculate determinant q of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant q.
                static constexpr const ValueType q (const TMatrix44<ValueType>& mat) { return (mat(0,2) * mat(2,3) - mat(0,3) * mat(2,2)); }

                /// @brief Calculate determinant r of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant r.
                static constexpr const ValueType r (const TMatrix44<ValueType>& mat) { return (mat(0,1) * mat(3,3) - mat(0,3) * mat(3,1)); }

                /// @brief Calculate determinant s of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant s.
                static constexpr const ValueType s (const TMatrix44<ValueType>& mat) { return (mat(0,1) * mat(2,3) - mat(0,3) * mat(2,1)); }

                /// @brief Calculate determinant t of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant t.
                static constexpr const ValueType t (const TMatrix44<ValueType>& mat) { return (mat(0,1) * mat(3,2) - mat(0,2) * mat(3,1)); }

                /// @brief Calculate determinant u of laplace expansion.
                /// @param[in] 4X4 Matrix.
                /// @return determinant u.
                static constexpr const ValueType u (const TMatrix44<ValueType>& mat) { return (mat(0,1) * mat(2,2) - mat(0,2) * mat(2,1)); }

            };

            template <class ValueType>
            inline
            ValueType det    (const TMatrix44<ValueType>& mat, const ValueType determinant_a, const ValueType determinant_b, const ValueType determinant_c // PRQA S 2755 # Technical debt L6 id=01bdb31415e4ca74445f-4c3b2bfc953b10ee
                                                   , const ValueType determinant_d, const ValueType determinant_e, const ValueType determinant_f)
            {
                static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for det(TMatrix44)");

                return ( - mat(3, 0) * (mat(2, 1) * determinant_a - mat(2, 2) * determinant_b + mat(2, 3) * determinant_c)
                         + mat(3, 1) * (mat(2, 0) * determinant_a - mat(2, 2) * determinant_d + mat(2, 3) * determinant_e)
                         - mat(3, 2) * (mat(2, 0) * determinant_b - mat(2, 1) * determinant_d + mat(2, 3) * determinant_f)
                         + mat(3, 3) * (mat(2, 0) * determinant_c - mat(2, 1) * determinant_e + mat(2, 2) * determinant_f));
            }

        } // namespace intern closed
    }    // namespace linalg closed
}    // namespace vfc closed

#include "vfc/linalg/vfc_linalg_matrix44_ops.inl"



#endif //VFC_LINALG_MATRIX44_OPS_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_matrix44_ops.hpp  $
//  Revision 1.4 2016/01/27 11:38:37MEZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - wrong documentation for trace (mantis0004037)
//  Revision 1.3 2008/08/29 15:04:51MESZ gaj2kor
//  Addition of doxygen ingroup comment  (Mantis :2269)
//  Revision 1.2 2008/07/31 14:08:28IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  doxy comments added ( Mantis :- 1744 )
//  Revision 1.1 2007/05/09 13:51:21IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================

