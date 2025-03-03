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
*     $Source: vfc_vec2_ops.hpp $
*     $Revision: 1.13 $
*     $Author: gaj2kor $
*     $Date: 2009/01/31 08:39:59MEZ $
*     $Locker:  $
*     $Name: 0032 RC1  $
*     $State: in_work $
*/
/*******************************************************************/

#ifndef VFC_VEC2_OPS_HPP_INCLUDED
#define VFC_VEC2_OPS_HPP_INCLUDED

#include "vfc/core/vfc_trig.hpp"
#include "vfc/geo/vfc_vec2.hpp"         //using TVector2

namespace vfc
{    // namespace vfc opened
    ///////////////////////////////////////////////////////////////////////////
    // elementwise ops
    ///////////////////////////////////////////////////////////////////////////

    //-------------------------------------------------------------------------
    /// @dspec{975}         The SW component "vfc" shall create and return a 2-dim vector with
    ///                     the corresponding absolute values of each entry of the given 2-dim vector.
    /// @dsphinx{TVector2 operations - abs(), FUNC_SW_VFC_GEO_VECTOR2_OPS_ABS, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param vec          TVector2 that serves as the source of the componentwise abs
    /// @return             Returns componentwise abs of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector2<ValueType>        abs    (const TVector2<ValueType>& vec);

    //-------------------------------------------------------------------------
    /// @dspec{976}         The SW component "vfc" shall create and return a 2-dim vector
    ///                     where each entry contains the smaller value of the corresponding
    ///                     entries of two given 2-dim vectors.
    /// @dsphinx{TVector2 operations - min(), FUNC_SW_VFC_GEO_VECTOR2_OPS_MIN, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param op1          TVector2 that serves as first vector of componentwise min
    /// @param op2          TVector2 that serves as second vector of componentwise min
    /// @return             Returns componentwise min of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector2<ValueType>        min    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2);


    //-------------------------------------------------------------------------
    /// @dspec{3096}        The SW component "vfc" shall create and return a 2-dim vector
    ///                     where each entry contains the smaller value of the corresponding
    ///                     entries of two given 2-dim vectors.
    ///                     NaN Values shall be propagated.
    /// @dsphinx{TVector2 operations - minNaNPropagate(), FUNC_SW_VFC_GEO_VECTOR2_OPS_MIN_NAN_PROPAGATE, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param op1          TVector2 that serves as first vector of componentwise min
    /// @param op2          TVector2 that serves as second vector of componentwise min
    /// @return             Returns componentwise min of specified vector.
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector2<ValueType>        minNaNPropagate    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2);

    //-------------------------------------------------------------------------
    /// @dspec{977}         The SW component "vfc" shall create and return a 2-dim vector
    ///                     where each entry contains the larger value of the corresponding
    ///                     entries of two given 2-dim vectors.
    /// @dsphinx{TVector2 operations - max(), FUNC_SW_VFC_GEO_VECTOR2_OPS_MAX, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param op1          TVector2 that serves as first vector of componentwise max
    /// @param op2          TVector2 that serves as second vector of componentwise max
    /// @return             Returns componentwise max of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector2<ValueType>        max    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2);

    //-------------------------------------------------------------------------
    /// @dspec{3097}        The SW component "vfc" shall create and return a 2-dim vector
    ///                     where each entry contains the larger value of the corresponding
    ///                     entries of two given 2-dim vectors.
    ///                     NaN Values shall be propagated.
    /// @dsphinx{TVector2 operations - maxNaNPropagate(), FUNC_SW_VFC_GEO_VECTOR2_OPS_MAX_NAN_PROPAGATE, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param op1          TVector2 that serves as first vector of componentwise max
    /// @param op2          TVector2 that serves as second vector of componentwise max
    /// @return             Returns componentwise max of specified vector.
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector2<ValueType>        maxNaNPropagate    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2);

    //-------------------------------------------------------------------------
    /// @dspec{1692}        The SW component "vfc" shall calculate and return the sum
    ///                     of all entries of the given 2-dim vector
    /// @dsphinx{TVector2 operations - sum(), FUNC_SW_VFC_GEO_VECTOR2_OPS_SUM, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param vec          TVector2 that serves as the source to calculate the sum
    /// @return             Returns sum of vector components.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType    sum    (const TVector2<ValueType>& vec);

    ///////////////////////////////////////////////////////////////////////////
    // cross, dot
    ///////////////////////////////////////////////////////////////////////////

    //-------------------------------------------------------------------------
    /// @dspec{978}         The SW component "vfc" shall calculate and return the value
    ///                     of the dot product of two given 2-dim vectors.
    /// @dsphinx{TVector2 operations - dot(), FUNC_SW_VFC_GEO_VECTOR2_OPS_DOT, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param op1          TVector2 that serves as first vector of dot product
    /// @param op2          TVector2 that serves as second vector of dot product
    /// @return             Returns dot product of specified vectors.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType    dot    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2);

    //-------------------------------------------------------------------------
    /// @dspec{979}         The SW component "vfc" shall calculate and return the value
    ///                     a.x*b.y-a.x*b.x for two given 2-dim vectors a and b.
    /// @dsphinx{TVector2 operations - cross(), FUNC_SW_VFC_GEO_VECTOR2_OPS_CROSS, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param op1          TVector2 that serves as first vector of cross product
    /// @param op2          TVector2 that serves as second vector of cross product
    /// @return             Returns cross product of specified vectors.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType    cross    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2);

    ///////////////////////////////////////////////////////////////////////////
    // vector norm
    ///////////////////////////////////////////////////////////////////////////

    //-------------------------------------------------------------------------
    /// @dspec{980}         The SW component "vfc" shall calculate and return the L1 norm
    ///                     of the given 2-dim vector.
    /// @dsphinx{TVector2 operations - norm_L1(), FUNC_SW_VFC_GEO_VECTOR2_OPS_NORM_L1, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param vec          TVector2 that serves as the source to calculate the L1 norm
    /// @return             Returns L1 norm of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType    norm_L1        (const TVector2<ValueType>& vec);

    //-------------------------------------------------------------------------
    /// @dspec{981}         The SW component "vfc" shall calculate and return the L2 norm of
    ///                     the given 2-dim vector.
    /// @dsphinx{TVector2 operations - norm_L2(), FUNC_SW_VFC_GEO_VECTOR2_OPS_NORM_L2, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param vec          TVector2 that serves as the source to calculate the L2 norm
    /// @return             Returns L2 norm of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType    norm_L2        (const TVector2<ValueType>& vec);

    //-------------------------------------------------------------------------
    /// @dspec{982}         The SW component "vfc" shall calculate and return the Linf
    ///                     norm of the given 2-dim vector.
    /// @dsphinx{TVector2 operations - norm_Linf(), FUNC_SW_VFC_GEO_VECTOR2_OPS_NORM_LINF, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param vec          TVector2 that serves as the source to calculate the Linf norm
    /// @return             Returns Linf norm of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType    norm_Linf    (const TVector2<ValueType>& vec);

    //-------------------------------------------------------------------------
    /// @dspecref{981}
    /// @dsphinx{TVector2 operations - length(), FUNC_SW_VFC_GEO_VECTOR2_OPS_LENGTH, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param vec          TVector2 that serves as the source to calculate the length
    /// @return             Returns length of specified vector.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType    length        (const TVector2<ValueType>& vec);

    //-------------------------------------------------------------------------
    /// @dspec{1862}        The SW component "vfc" shall normalize the given non-zero 2-dim
    ///                     vector to unit length and return the resulting vector.
    /// @dsphinx{TVector2 operations - normalized(), FUNC_SW_VFC_GEO_VECTOR2_OPS_NORMALIZED, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param vec          TVector2 that serves as the source for the normalized vector
    /// @return             Returns specified vector normalized.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector2<ValueType>        normalized    (const TVector2<ValueType>& vec);

    //-------------------------------------------------------------------------
    /// @dspec{984}         The SW component "vfc" shall normalize the given 2-dim vector
    ///                     to unit length, store the resulting entries in the given vector
    ///                     and return the original vector length.
    /// @dsphinx{TVector2 operations - normalize(), FUNC_SW_VFC_GEO_VECTOR2_OPS_NORMALIZE, closed, REQ_SW_VFC_2D_VECTOR}
    /// normalizes specified vector
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param vec          TVector2 that serves as the source to calculate original length
    /// @return             Returns old vector length.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType    normalize    (TVector2<ValueType>& vec);

    ///////////////////////////////////////////////////////////////////////////
    // derived values: distance, angle, area, volume
    ///////////////////////////////////////////////////////////////////////////

    //-------------------------------------------------------------------------
    /// @dspec{985}         The SW component "vfc" shall calculate and return the angle
    ///                     value between two given 2-dim vectors in radians.
    /// @dsphinx{TVector2 operations - angle(), FUNC_SW_VFC_GEO_VECTOR2_OPS_ANGLE, closed, REQ_SW_VFC_2D_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param op1          TVector2 that serves as first vector of radian angle
    /// @param op2          TVector2 that serves as second vector of radian angle
    /// @return             Returns angle between specified vectors in radians.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    TRadian<ValueType>      angle    (const TVector2<ValueType>& f_op1, const TVector2<ValueType>& f_op2);

#ifdef VFC_ENABLE_QM_MATH
    // Non qualified functions for ASIL moved to separate namespace
    namespace only_qm
    {
        //-------------------------------------------------------------------------
        /// @dspecref{985}
        /// @dsphinx{TVector2 operations - angle() qm, FUNC_SW_VFC_GEO_VECTOR2_OPS_ANGLE_QM, closed, REQ_SW_VFC_2D_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
        /// @tparam ValueType   The type of the data the source TVector2 holds
        /// @param op1          TVector2 that serves as first vector of radian angle
        /// @param op2          TVector2 that serves as second vector of radian angle
        /// @return             Returns angle between specified vectors in radians.
        //-------------------------------------------------------------------------
        template <class ValueType>
        TRadian<ValueType>      angle(const TVector2<ValueType>& f_op1, const TVector2<ValueType>& f_op2);
    }
#endif

    //-------------------------------------------------------------------------
    /// @dspec{986}         The SW component "vfc" shall calculate and return the area spanned
    ///                     by two given 2-dim vectors.
    /// @dsphinx{TVector2 operations - area(), FUNC_SW_VFC_GEO_VECTOR2_OPS_AREA, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param op1          TVector2 that serves as first vector of spanned areas
    /// @param op2          TVector2 that serves as second vector of spanned areas
    /// @return             Returns area spanned by specified vectors.
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    ValueType    area    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2);

    ///////////////////////////////////////////////////////////////////////////
    // overloaded ops
    ///////////////////////////////////////////////////////////////////////////

    //-------------------------------------------------------------------------
    /// unary minus operator.
    /// @dspec{987}         The SW component "vfc" shall return a 2-dim vector where each
    ///                     entry is the negation of the corresponding entry of the given 2-dim vector.
    /// @dsphinx{TVector2 operations - unary minus operator, FUNC_SW_VFC_GEO_VECTOR2_OPS_UNARY_MINUS_OPERATOR, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param vec          TVector2 that serves as the source of componentwise negation
    /// @return             The componentwise negation of specified vector
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector2<ValueType>    operator-    (const TVector2<ValueType>& vec);

    //-------------------------------------------------------------------------
    /// binary minus operator.
    /// @dspec{988}         The SW component "vfc" shall subtract from the first given
    ///                     2-dim vector the second given 2-dim vector componentwise and
    ///                     return the resulting 2-dim vector.
    /// @dsphinx{TVector2 operations - binary minus operator, FUNC_SW_VFC_GEO_VECTOR2_OPS_BINARY_MINUS_OPERATOR, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param op1          TVector2 that serves as first vector of componentwise substraction
    /// @param op2          TVector2 that serves as second vector of componentwise substraction
    /// @return             Componentwise substraction of the specified vectors
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector2<ValueType>    operator-    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2);

    //-------------------------------------------------------------------------
    /// binary plus operator.
    /// @dspec{989}         The SW component "vfc" shall add two given 2-dim vectors componentwise
    ///                     and return the resulting 2-dim vector.
    /// @dsphinx{TVector2 operations - binary plus operator, FUNC_SW_VFC_GEO_VECTOR2_OPS_BINARY_PLUS_OPERATOR, closed, REQ_SW_VFC_2D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector2 holds
    /// @param op1          TVector2 that serves as first vector of componentwise addition
    /// @param op2          TVector2 that serves as second vector of componentwise addition
    /// @return             Componentwise addition of the specified vectors
    /// @author             zvh2hi
    /// @sa                 TVector2
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector2<ValueType>    operator+    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2);


}    // namespace vfc closed

#include "vfc/geo/vfc_vec2_ops.inl"

#endif //VFC_VEC2_OPS_HPP_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_vec2_ops.hpp  $
Revision 1.13 2009/01/31 08:39:59MEZ gaj2kor
- Inclusion of missing header file.
(Mantis : 0002509)
Revision 1.12 2008/10/07 17:32:20IST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- rewrote vfc::angle() function (mantis 2369)
Revision 1.11 2008/07/11 10:52:29CEST Dilip Krishna (RBEI/EAE6) (dkn2kor)
- Removed paranthesis added by mistake (mantis2168)
Revision 1.10 2008/07/10 17:37:19IST Dilip Krishna (RBEI/EAE6) (dkn2kor)
- fixed min/max errors due to macro definitions of min & max (mantis2168)
Revision 1.9 2007/07/23 13:18:09IST Zitzewitz Henning von (CR/AEM5) (zvh2hi)
- doxygen grouping (mantis1744)
Revision 1.8 2006/11/16 14:41:13CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.7 2006/03/02 13:31:58CET Dilipkrishna Natesan (RBIN/EAE3 AE-DA/ESA3) * (DIN1LR)
-Added vfc_trig.hpp include file (mantis1014)
Revision 1.6 2005/12/19 15:38:56CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-normalize() returns old length again
Revision 1.5 2005/12/19 15:21:16CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-renamed as_normalized() to normalized()
Revision 1.4 2005/12/07 16:11:47CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-restructuring
Revision 1.3 2005/11/30 09:59:49CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-more ops
Revision 1.2 2005/11/08 12:19:41CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-update
********************************************************************/
