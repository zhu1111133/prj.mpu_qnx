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
*   Projectname: vfc/geo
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
*     $Source: vfc_vec3_ops.hpp $
*     $Revision: 1.11 $
*     $Author: gaj2kor $
*     $Date: 2008/09/11 14:25:49MESZ $
*     $Locker:  $
*     $Name: 0032 RC1  $
*     $State: in_work $
*/
/*******************************************************************/

#ifndef VFC_VEC3_OPS_HPP_INCLUDED
#define VFC_VEC3_OPS_HPP_INCLUDED

#include "vfc/core/vfc_trig.hpp"
#include "vfc/geo/vfc_vec3.hpp"

namespace vfc
{    // namespace vfc opened

    ///////////////////////////////////////////////////////////////////////////
    // elementwise ops
    ///////////////////////////////////////////////////////////////////////////

    //-------------------------------------------------------------------------
    /// @dspec{1006}        The SW component "vfc" shall create and return a 3-dim vector
    ///                     with the corresponding absolute values of each entry of the
    ///                     given 3-dim vectors
    /// @dsphinx{TVector3 operations - abs(), FUNC_SW_VFC_GEO_VECTOR3_OPS_ABS, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_vec3       TVector3 that serves as the source of the componentwise abs
    /// @return             Returns componentwise abs of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector3<ValueType>      abs    (const TVector3<ValueType>& f_vec3);

    //-------------------------------------------------------------------------
    /// @dspec{1005}        The SW component "vfc" shall create and return a 3-dim vector
    ///                     where each entry contains the smaller value of the corresponding
    ///                     entries of two given 3-dim vectors.
    /// @dsphinx{TVector3 operations - min(), FUNC_SW_VFC_GEO_VECTOR3_OPS_MIN, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_a_vec3     TVector3 that serves as first vector of componentwise min
    /// @param f_b_vec3     TVector3 that serves as second vector of componentwise min
    /// @return             Returns componentwise min of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector3<ValueType>      min    (const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3);

    //-------------------------------------------------------------------------
    /// @dspec{3098}        The SW component "vfc" shall create and return a 3-dim vector
    ///                     where each entry contains the smaller value of the corresponding
    ///                     entries of two given 3-dim vectors.
    ///                     NaN Values shall be propagated.
    /// @dsphinx{TVector3 operations - minNaNPropagate(), FUNC_SW_VFC_GEO_VECTOR3_OPS_MIN_NAN_PROPAGATE, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param op1          TVector3 that serves as first vector of componentwise min
    /// @param op2          TVector3 that serves as second vector of componentwise min
    /// @return             Returns componentwise min of specified vector.
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector3<ValueType>        minNaNPropagate    (const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3);

    //-------------------------------------------------------------------------
    /// @dspec{1004}        The SW component "vfc" shall create and return a 3-dim vector where
    ///                     each entry contains the larger value of the corresponding entries of
    ///                     two given 3-dim vectors.
    /// @dsphinx{TVector3 operations - max(), FUNC_SW_VFC_GEO_VECTOR3_OPS_MAX, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_a_vec3     TVector3 that serves as first vector of componentwise max
    /// @param f_b_vec3     TVector3 that serves as second vector of componentwise max
    /// @return             Returns componentwise max of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector3<ValueType>      max    (const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3);

    //-------------------------------------------------------------------------
    /// @dspec{3099}        The SW component "vfc" shall create and return a 3-dim vector
    ///                     where each entry contains the larger value of the corresponding
    ///                     entries of two given 3-dim vectors.
    ///                     NaN Values shall be propagated.
    /// @dsphinx{TVector3 operations - maxNaNPropagate(), FUNC_SW_VFC_GEO_VECTOR3_OPS_MAX_NAN_PROPAGATE, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param op1          TVector3 that serves as first vector of componentwise max
    /// @param op2          TVector3 that serves as second vector of componentwise max
    /// @return             Returns componentwise max of specified vector.
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector3<ValueType>        maxNaNPropagate    (const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3);

    //-------------------------------------------------------------------------
    /// @dspec{1003}        The SW component "vfc" shall calculate and return the sum of all entries
    ///                     of the given 3-dim vector
    /// @dsphinx{TVector3 operations - sum(), FUNC_SW_VFC_GEO_VECTOR3_OPS_SUM, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_vec3       TVector3 that serves as the source to calculate the sum
    /// @return             Returns sum of vector components.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType                sum    (const TVector3<ValueType>& f_vec3);

    ///////////////////////////////////////////////////////////////////////////
    // cross, dot
    ///////////////////////////////////////////////////////////////////////////

    //-------------------------------------------------------------------------
    /// @dspec{1002}        The SW component "vfc" shall calculate and return the value of the dot
    ///                     product of two given 3-dim vectors.
    /// @dsphinx{TVector3 operations - dot(), FUNC_SW_VFC_GEO_VECTOR3_OPS_DOT, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_a_vec3     TVector3 that serves as first vector of dot product
    /// @param f_b_vec3     TVector3 that serves as second vector of dot product
    /// @return             Returns dot product of specified vectors.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType                dot    (const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3);

    //-------------------------------------------------------------------------
    /// @dspec{1001}        The SW component "vfc" shall calculate the cross product of two given
    ///                     3-dim vectors and return the resulting 3-dim vector.
    /// @dsphinx{TVector3 operations - cross(), FUNC_SW_VFC_GEO_VECTOR3_OPS_CROSS, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_a_vec3     TVector3 that serves as first vector of cross product
    /// @param f_b_vec3     TVector3 that serves as second vector of cross product
    /// @return             Returns cross product of specified vectors.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector3<ValueType>      cross    (const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3);

    ///////////////////////////////////////////////////////////////////////////
    // vector norm
    ///////////////////////////////////////////////////////////////////////////

    //-------------------------------------------------------------------------
    /// @dspec{1000}        The SW component "vfc" shall calculate and return the L1 norm
    ///                     of the given 3-dim vector.
    /// @dsphinx{TVector3 operations - norm_L1(), FUNC_SW_VFC_GEO_VECTOR3_OPS_NORM_L1, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_vec3       TVector3 that serves as the source to calculate the L1 norm
    /// @return             Returns L1 norm of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType    norm_L1     (const TVector3<ValueType>& f_vec3);

    //-------------------------------------------------------------------------
    /// @dspec{999}         The SW component "vfc" shall calculate and return the L2 norm of
    ///                     the given 3-dim vector.
    /// @dsphinx{TVector3 operations - norm_L2(), FUNC_SW_VFC_GEO_VECTOR3_OPS_NORM_L2, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_vec3       TVector3 that serves as the source to calculate the L2 norm
    /// @return             Returns L2 norm of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType    norm_L2     (const TVector3<ValueType>& f_vec3);

    //-------------------------------------------------------------------------
    /// @dspec{1015}        The SW component "vfc" shall calculate and return the Linf norm of
    ///                     the given 3-dim vector.
    /// @dsphinx{TVector3 operations - norm_Linf(), FUNC_SW_VFC_GEO_VECTOR3_OPS_NORM_LINF, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_vec3       TVector3 that serves as the source to calculate the Linf norm
    /// @return             Returns Linf norm of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType    norm_Linf   (const TVector3<ValueType>& f_vec3);

    //-------------------------------------------------------------------------
    /// @dspecref{999}
    /// @dsphinx{TVector3 operations - length(), FUNC_SW_VFC_GEO_VECTOR3_OPS_LENGTH, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_vec3       TVector3 that serves as the source to calculate the length
    /// @return             Returns length of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType    length      (const TVector3<ValueType>& f_vec3);

    //-------------------------------------------------------------------------
    /// @dspec{1864}        The SW component "vfc" shall normalize the given non-zero 3-dim
    ///                     vector to unit length and return the resulting vector.
    /// @dsphinx{TVector3 operations - normalized(), FUNC_SW_VFC_GEO_VECTOR3_OPS_NORMALIZED, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_vec3       TVector3 that serves as the source for the normalized vector
    /// @return             Returns specified vector normalized.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector3<ValueType>      normalized  (const TVector3<ValueType>& f_vec3);

    //-------------------------------------------------------------------------
    /// normalizes specified vector
    /// @dspec{1013}        The SW component "vfc" shall normalize the given 3-dim vector
    ///                     to unit length, store the resulting entries in the given vector
    ///                     and return the original vector length.
    /// @dsphinx{TVector3 operations - normalize(), FUNC_SW_VFC_GEO_VECTOR3_OPS_NORMALIZE, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_vec3       TVector3 that serves as the source to calculate original length
    /// @return             Returns old vector length.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType                normalize   (TVector3<ValueType>& f_vec3);

    ///////////////////////////////////////////////////////////////////////////
    // derived values: distance, angle, area, volume
    ///////////////////////////////////////////////////////////////////////////

    //-------------------------------------------------------------------------
    /// @dspec{1012}        The SW component "vfc" shall calculate and return the angle between
    ///                     two given 3-dim vectors in radians.
    /// @dsphinx{TVector3 operations - angle(), FUNC_SW_VFC_GEO_VECTOR3_OPS_ANGLE, closed, REQ_SW_VFC_3D_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_a_vec3     TVector3 that serves as first vector of radian angle
    /// @param f_b_vec3     TVector3 that serves as second vector of radian angle
    /// @return             Returns angle between specified vectors in radians.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    TRadian<ValueType>       angle    (const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3);

#ifdef VFC_ENABLE_QM_MATH
    // Non qualified functions for ASIL moved to separate namespace
    namespace only_qm
    {
        //-------------------------------------------------------------------------
        /// @dspecref{1012}
        /// @dsphinx{TVector3 operations - angle() qm, FUNC_SW_VFC_GEO_VECTOR3_OPS_ANGLE_QM, closed, REQ_SW_VFC_3D_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @tparam ValueType   The type of the data the source TVector3 holds
        /// @param f_a_vec3     TVector3 that serves as first vector of radian angle
        /// @param f_b_vec3     TVector3 that serves as second vector of radian angle
        /// @return             Returns angle between specified vectors in radians.
        //-------------------------------------------------------------------------
        template <class ValueType>
        TRadian<ValueType>      angle(const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3);
    }
#endif
    //-------------------------------------------------------------------------
    /// @dspec{1011}        The SW component "vfc" shall calculate and return the area spanned
    ///                     by two given 3-dim vectors.
    /// @dsphinx{TVector3 operations - area(), FUNC_SW_VFC_GEO_VECTOR3_OPS_AREA, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_a_vec3     TVector3 that serves as first vector of spanned areas
    /// @param f_b_vec3     TVector3 that serves as second vector of spanned areas
    /// @return             Returns area spanned by specified vectors.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType                area    (const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3);

    //-------------------------------------------------------------------------
    /// @dspec{1010}        The SW component "vfc" shall calculate and return the volume
    ///                     spanned by three given 3-dim vectors.
    /// @dsphinx{TVector3 operations - volume(), FUNC_SW_VFC_GEO_VECTOR3_OPS_VOLUME, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_a_vec3     TVector3 that serves as first vector of spanned volume
    /// @param f_b_vec3     TVector3 that serves as second vector of spanned volume
    /// @param f_c_vec3     TVector3 that serves as third vector of spanned volume
    /// @return             Returns volume spanned by specified vectors.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType                volume    (const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3, const TVector3<ValueType>& f_c_vec3);

    ///////////////////////////////////////////////////////////////////////////
    // overloaded ops
    ///////////////////////////////////////////////////////////////////////////

    //-------------------------------------------------------------------------
    /// unary minus operator.
    /// @dspec{1009}        The SW component "vfc" shall return a 3-dim vector where each entry
    ///                     is the negation of the corresponding entry of the given 3-dim vector.
    /// @dsphinx{TVector3 operations - unary minus operator, FUNC_SW_VFC_GEO_VECTOR3_OPS_UNARY_MINUS_OPERATOR, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_vec3       TVector3 that serves as the source of componentwise negation
    /// @return             The componentwise negation of specified vector
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector3<ValueType>      operator-    (const TVector3<ValueType>& f_vec3);

    //-------------------------------------------------------------------------
    /// binary minus operator.
    /// @dspec{1017}        The SW component "vfc" shall subtract from the first given 3-dim vector
    ///                     the second given 3-dim vector componentwise and return the resulting 3-dim vector.
    /// @dsphinx{TVector3 operations - binary minus operator, FUNC_SW_VFC_GEO_VECTOR3_OPS_BINARY_MINUS_OPERATOR, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_a_vec3     TVector3 that serves as first vector of componentwise substraction
    /// @param f_b_vec3     TVector3 that serves as second vector of componentwise substraction
    /// @return             Componentwise substraction of the specified vectors
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector3<ValueType>      operator-    (const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3);

    //-------------------------------------------------------------------------
    /// binary plus operator.
    /// @dspec{1016}        The SW component "vfc" shall add two given 3-dim vectors componentwise
    ///                     and return the resulting 3-dim vector.
    /// @dsphinx{TVector3 operations - binary plus operator, FUNC_SW_VFC_GEO_VECTOR3_OPS_BINARY_PLUS_OPERATOR, closed, REQ_SW_VFC_3D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector3 holds
    /// @param f_a_vec3     TVector3 that serves as first vector of componentwise addition
    /// @param f_b_vec3     TVector3 that serves as second vector of componentwise addition
    /// @return             Componentwise addition of the specified vectors
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector3<ValueType>      operator+    (const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3);

}    // namespace vfc closed

#include "vfc/geo/vfc_vec3_ops.inl"

#endif //VFC_VEC3_OPS_HPP_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_vec3_ops.hpp  $
Revision 1.11 2008/09/11 14:25:49MESZ gaj2kor
-Resolution of QAC++ warning related to Rule 9.0.3
(Mantis : 2221)
Revision 1.10 2008/07/11 14:22:28IST Dilip Krishna (RBEI/EAE6) (dkn2kor)
- Removed paranthesis added by mistake (mantis2168)
Revision 1.9 2008/07/10 17:37:17IST Dilip Krishna (RBEI/EAE6) (dkn2kor)
- fixed min/max errors due to macro definitions of min & max (mantis2168)
Revision 1.8 2007/07/23 13:19:41IST Zitzewitz Henning von (CR/AEM5) (zvh2hi)
- doxygen grouping (mantis1744)
Revision 1.7 2006/11/16 14:41:06CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.6 2005/12/19 15:38:55CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-normalize() returns old length again
Revision 1.5 2005/12/19 15:21:15CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-renamed as_normalized() to normalized()
Revision 1.4 2005/12/07 16:11:45CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-restructuring
Revision 1.3 2005/11/30 09:59:46CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-more ops
Revision 1.2 2005/11/07 18:21:01CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed project name to vfc/geo
********************************************************************/
