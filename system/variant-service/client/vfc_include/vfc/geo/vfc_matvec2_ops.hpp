/********************************************************************
* C O P Y R I G H T
*--------------------------------------------------------------------
* Copyright (c) 2005 by Robert Bosch GmbH. All rights reserved.
*
* This file is property of Robert Bosch GmbH. Any unauthorised copy,
* use or distribution is an offensive act against international law
* and may me prosecuted under federal law. Its content is company
* confidential.
*--------------------------------------------------------------------
* D E S C R I P T I O N
*--------------------------------------------------------------------
*   Projectname: ..\..\..\..\vfc\dummy\win32\vc_71\vfc_dummy
*      Synopsis:
* Target system:
*      Compiler: VS7.1
*--------------------------------------------------------------------
* N O T E S
*--------------------------------------------------------------------
* Notes:
*--------------------------------------------------------------------
* I N I T I A L   A U T H O R   I D E N T I T Y
*--------------------------------------------------------------------
*       Name:
* Department:
*--------------------------------------------------------------------
* R E V I S I O N   I N F O R M A T I O N
*------------------------------------------------------------------*/
/*!   \file
*     \par Revision History
*     $Source: vfc_matvec2_ops.hpp $
*     $Revision: 1.4 $
*     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
*     $Date: 2011/01/21 12:53:33MEZ $
*     $Locker:  $
*     $Name:  $
*     $State: in_work $
*/
/*******************************************************************/

#ifndef VFC_MATVEC2_OPS_HPP_INCLUDED
#define VFC_MATVEC2_OPS_HPP_INCLUDED

#include "vfc/geo/vfc_vec2.hpp"
#include "vfc/geo/vfc_mat2.hpp"

namespace vfc
{    // namespace vfc opened

    //=============================================================================
    /// @defgroup vfc_group_geo_matvec2_ops
    /// Functions related to 2D geo matrix-vector operations such as multiplication operator or dyadic product
    //=============================================================================

    //-----------------------------------------------------------------------------
    /// calculates the dyadic product of specified 2-dim vectors.
    /// @dspec{546}         The SW component "vfc" shall calculate and return the 2-dim matrix
    ///                     which is the dyadic product of two given 2-dim vectors.
    /// @dsphinx{2D Matrix-Vector Operations - dyad(), FUNC_SW_VFC_MATRIX_VECTOR_OPS_2D_DYAD, closed, REQ_SW_VFC_MATRIX_VECTOR}
    /// @tparam ValueType   The type of the data the source TVectors2 holds
    /// @param f_a_vec2     TVector2 that serves as the source for calculating the TMatrix2
    /// @param f_b_vec2     TVector2 that serves as the source for calculating the TMatrix2
    /// @return             Returns the dyadic product of two specified 2-dim vectors
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix2<ValueType>      dyad        (const TVector2<ValueType>& f_a_vec2, const TVector2<ValueType>& f_b_vec2);

    //-----------------------------------------------------------------------------
    /// @dspec{547}         The SW component "vfc" shall calculate and return the 2-dim vector that
    ///                     results from the multiplication of a given 2-dim matrix with a given 2-dim vector.
    /// @dsphinx{2D Matrix-Vector Operations - multiplication operator, FUNC_SW_VFC_MATRIX_VECTOR_OPS_2D_MULTIPLICATION_OPERATOR, closed, REQ_SW_VFC_MATRIX_VECTOR}
    /// @tparam ValueType   The type of the data the source TMatrix2 and TVector2 holds
    /// @param f_mat2       TMatrix2 that serves as source matrix for matrix*vector
    /// @param f_vec2       TVector2 that serves as source vector for matrix*vector
    /// @return             Returns matrix*vector product.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TVector2<ValueType>      operator*    (const TMatrix2<ValueType>& f_mat2, const TVector2<ValueType>& f_vec2);

}    // namespace vfc closed

#include "vfc/geo/vfc_matvec2_ops.inl"

#endif //VFC_MATVEC2_OPS_HPP_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_matvec2_ops.hpp  $
Revision 1.4 2011/01/21 12:53:33MEZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
- sometimes .hpp or namespace qualifiers are missing (mantis3599)
Revision 1.3 2007/07/23 09:45:11MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
- doxygen grouping (mantis1744)
Revision 1.2 2006/11/16 14:41:16CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
********************************************************************/
