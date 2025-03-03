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
*     $Source: vfc_mat3_ops.hpp $
*     $Revision: 1.11 $
*     $Author: Zitzewitz Henning von (CR/AEM5) (zvh2hi) $
*     $Date: 2007/07/23 09:42:06MESZ $
*     $Locker:  $
*     $Name: 0032 RC1 Hello KW07  $
*     $State: In_Development $
*/
/*******************************************************************/

#ifndef VFC_MAT3_OPS_HPP_INCLUDED
#define VFC_MAT3_OPS_HPP_INCLUDED

#include "vfc/core/vfc_trig.hpp"
#include "vfc/geo/vfc_mat3.hpp"

namespace vfc
{    // namespace vfc opened

    //-----------------------------------------------------------------------------
    /// @dspec{914}         The SW component "vfc" shall calculate and return the determinant of a
    ///                     given 3-dim matrix.
    /// @dsphinx{TMatrix3 operations - det(), FUNC_SW_VFC_MATRIX3_OPS_DETERMINANT, closed, REQ_SW_VFC_3D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @param f_mat        TMatrix3 that serves as the source for calculating the determinant
    /// @return             Returns the determinant of specified matrix.
    /// @author             zvh2hi
    /// @sa                 TMatrix3
    //-----------------------------------------------------------------------------
    template <class ValueType>
    ValueType                det            (const TMatrix3<ValueType>& f_mat);

    //-----------------------------------------------------------------------------
    /// @dspec{915}         The SW component "vfc" shall calculate and return the trace of a
    ///                     given 3-dim matrix.
    /// @dsphinx{TMatrix3 operations - trace(), FUNC_SW_VFC_MATRIX3_OPS_TRACE, closed, REQ_SW_VFC_3D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @param f_mat        TMatrix3 that serves as the source for calculating the trace
    /// @return             Returns trace of specified matrix.
    /// @author             zvh2hi
    /// @sa                 TMatrix3
    //-----------------------------------------------------------------------------
    template <class ValueType>
    ValueType                trace        (const TMatrix3<ValueType>& f_mat);

    //-----------------------------------------------------------------------------
    /// @dspec{916}         The SW component "vfc" shall calculate and return the inverse 3-dim
    ///                     matrix of a given 3-dim matrix.
    /// @dsphinx{TMatrix3 operations - inverse(), FUNC_SW_VFC_MATRIX3_OPS_INVERSE, closed, REQ_SW_VFC_3D_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @param f_mat        TMatrix3 that serves as the source for calculating the inverse
    /// @return             Returns inverse of specified matrix.
    /// @author             zvh2hi
    /// @sa                 TMatrix3
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix3<ValueType>      inverse        (const TMatrix3<ValueType>& f_mat);

    //-----------------------------------------------------------------------------
    /// @dspec{917}         The SW component "vfc" shall calculate and return a transposed 3-dim
    ///                     matrix of a given 3-dim matrix.
    /// @dsphinx{TMatrix3 operations - transpose(), FUNC_SW_VFC_MATRIX3_OPS_TRANSPOSE, closed, REQ_SW_VFC_3D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @param f_mat        TMatrix3 that serves as the source for calculating the transpose
    /// @return             Returns specified matrix transposed.
    /// @author             zvh2hi
    /// @sa                 TMatrix3
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix3<ValueType>      transpose    (const TMatrix3<ValueType>& f_mat);

    //-----------------------------------------------------------------------------
    /// sets specified matrix to identity.
    /// @dspec{918}         The SW component "vfc" shall set all entries of a given 3-dim matrix
    ///                     to the corresponding entries of the 3-dim matrix that represents the
    ///                     identity mapping.
    /// @dsphinx{TMatrix3 operations - identity(), FUNC_SW_VFC_MATRIX3_OPS_IDENTITY, closed, REQ_SW_VFC_3D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @param[out] f_mat   TMatrix3 that serves as the destination for identity
    /// @code
    ///     1   0   0
    /// I=  0   1   0
    ///     0   0   1
    /// @endcode
    /// @author zvh2hi
    /// @sa     TMatrix3
    //-----------------------------------------------------------------------------
    template <class ValueType>
    void    identity    (TMatrix3<ValueType>& f_mat);

    //-----------------------------------------------------------------------------
    /// sets given matrix to a rotation matrix about x-axis with specified angle.
    /// @dspec{919}         The SW component "vfc" shall create a 3-dim matrix representing a rotation
    ///                     around a specified coordinate axis with a given angle and store the result in
    ///                     the given 3-dim matrix.
    /// @dsphinx{TMatrix3 operations - fromXAxisRotation(), FUNC_SW_VFC_MATRIX3_OPS_FROM_X_AXIS_ROTATION, closed, REQ_SW_VFC_3D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @tparam AnglePrec   The type used for specifying the angle
    /// @param f_mat        TMatrix3 that serves as the source for x-axis rotation
    /// @param f_angleX     TRadian with AnglePrec that serves as rotation angle for x-axis
    /// @code
    ///       1   0   0
    /// Rx=   0  cx -sx
    ///       0  sx  cx
    /// @endcode
    /// @author zvh2hi
    /// @sa     TMatrix3
    //-----------------------------------------------------------------------------
    template <class ValueType, typename AnglePrec>
    void    fromXAxisRotation   (TMatrix3<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleX);

    //-----------------------------------------------------------------------------
    /// sets given matrix to a rotation matrix about y-axis with specified angle.
    /// @dspecref{919}
    /// @dsphinx{TMatrix3 operations - fromYAxisRotation(), FUNC_SW_VFC_MATRIX3_OPS_FROM_Y_AXIS_ROTATION, closed, REQ_SW_VFC_3D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @tparam AnglePrec   The type used for specifying the angle
    /// @param f_mat        TMatrix3 that serves as the source for y-axis rotation
    /// @param f_angleY     TRadian with AnglePrec that serves as rotation angle for y-axis
    /// @code
    ///      cy   0  sy
    /// Ry=   0   1   0
    ///     -sy   0  cy
    /// @endcode
    /// @author zvh2hi
    /// @sa     TMatrix3
    //-----------------------------------------------------------------------------
    template <class ValueType, typename AnglePrec>
    void    fromYAxisRotation    (TMatrix3<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleY);

    //-----------------------------------------------------------------------------
    /// sets given matrix to a rotation matrix about z-axis with specified angle.
    /// @dspecref{919}
    /// @dsphinx{TMatrix3 operations - fromZAxisRotation(), FUNC_SW_VFC_MATRIX3_OPS_FROM_Z_AXIS_ROTATION, closed, REQ_SW_VFC_3D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @tparam AnglePrec   The type used for specifying the angle
    /// @param f_mat        TMatrix3 that serves as the source for z-axis rotation
    /// @param f_angleZ     TRadian with AnglePrec that serves as rotation angle for z-axis
    /// @code
    ///     cz -sz   0
    /// Rz= sz  cz   0
    ///      0   0  -1
    /// @endcode
    /// @author zvh2hi
    /// @sa     TMatrix3
    //-----------------------------------------------------------------------------
    template <class ValueType, typename AnglePrec>
    void    fromZAxisRotation    (TMatrix3<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleZ);

    //-----------------------------------------------------------------------------
    /// sets given matrix to a concatenated rotation matrix from specified
    /// euler angles with order: Rzyx = Rz*Ry*Rx.
    /// @dspec{1658}        The SW component "vfc" shall create a 3-dim matrix representing a rotation
    ///                     around the x axis with a given x axis angle followed by a rotation around the
    ///                     y axis with a given y axis angle followed by a rotation around the z axis with
    ///                     a given z axis angle and store the result in the given 3-dim matrix instance.
    /// @dsphinx{TMatrix3 operations - fromZYXAxisRotation(), FUNC_SW_VFC_MATRIX3_OPS_FROM_ZYX_AXIS_ROTATION, closed, REQ_SW_VFC_3D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @tparam AnglePrec   The type used for specifying the angle
    /// @param f_mat        TMatrix3 that serves as the source for z-axis rotation
    /// @param f_angleX     TRadian with AnglePrec that serves as rotation angle for x-axis
    /// @param f_angleY     TRadian with AnglePrec that serves as rotation angle for y-axis
    /// @param f_angleZ     TRadian with AnglePrec that serves as rotation angle for z-axis
    /// @code
    /// concatenated matrix Rzyx = Rz * Ry * Rx is:
    ///
    ///         cy * cz,  sx * sy * cz - cx * sz,  cx * sy * cz + sx * sz
    /// Rzyx =  cy * sz,  sx * sy * sz + cx * cz,  cx * sy * sz - sx * cz
    ///           -sy,            sx * cy,               cx * cy
    /// @endcode
    /// @author zvh2hi
    /// @sa     TMatrix3
    //-----------------------------------------------------------------------------
    template <class ValueType, typename AnglePrec>
    void    fromZYXAxisRotation (   TMatrix3<ValueType>&       f_mat,
                                    const TRadian<AnglePrec>&  f_angleX,
                                    const TRadian<AnglePrec>&  f_angleY,
                                    const TRadian<AnglePrec>&  f_angleZ);

    //-----------------------------------------------------------------------------
    /// Specialisation of from ZYXAxisRotation to switch between 64 and 32 bit calculation
    /// cos_func, sin_func are function types
    /// @dspecref{1658}
    /// @dsphinx{TMatrix3 operations - fromZYXAxisRotation() templated, FUNC_SW_VFC_MATRIX3_OPS_FROM_ZYX_AXIS_ROTATION_TEMPLATE, closed, REQ_SW_VFC_3D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @tparam AnglePrec   The type used for specifying the angle
    /// @tparam cos_func    Implementation of cos function taking TRadian<AnglePrec> and returning AnglePrec
    /// @tparam sin_func    Implementation of sin function taking TRadian<AnglePrec> and returning AnglePrec
    /// @param f_mat        TMatrix3 that serves as the source for z-axis rotation
    /// @param f_angleX     TRadian with AnglePrec that serves as rotation angle for x-axis
    /// @param f_angleY     TRadian with AnglePrec that serves as rotation angle for y-axis
    /// @param f_angleZ     TRadian with AnglePrec that serves as rotation angle for z-axis
    //-----------------------------------------------------------------------------
    template <class ValueType, typename AnglePrec, AnglePrec(cos_func)(const TRadian<AnglePrec>&), AnglePrec(sin_func)(const TRadian<AnglePrec>&)>
    void    fromZYXAxisRotation (   TMatrix3<ValueType>&       f_mat,
                                    const TRadian<AnglePrec>&  f_angleX,
                                    const TRadian<AnglePrec>&  f_angleY,
                                    const TRadian<AnglePrec>&  f_angleZ);

#ifdef VFC_ENABLE_QM_MATH
    // Non qualified functions for ASIL moved to separate namespace
    namespace only_qm
    {
        /// @dspecref{919}
        /// @dsphinx{TMatrix3 operations - fromXAxisRotation() QM Math, FUNC_SW_VFC_MATRIX3_OPS_FROM_X_AXIS_ROTATION_QM, closed, REQ_SW_VFC_3D_MATRIX}
        /// @tparam ValueType The type of the data the source TMatrix3 holds
        /// @tparam AnglePrec The type used for specifying the angle
        /// @param f_mat      TMatrix3 that serves as the source for x-axis rotation
        /// @param f_angleX   TRadian with AnglePrec that serves as rotation angle for x-axis
        template <class ValueType, typename AnglePrec>
        void    fromXAxisRotation(TMatrix3<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleX);

        /// @dspecref{919}
        /// @dsphinx{TMatrix3 operations - fromYAxisRotation() QM Math, FUNC_SW_VFC_MATRIX3_OPS_FROM_Y_AXIS_ROTATION_QM, closed, REQ_SW_VFC_3D_MATRIX}
        /// @tparam ValueType The type of the data the source TMatrix3 holds
        /// @tparam AnglePrec The type used for specifying the angle
        /// @param f_mat      TMatrix3 that serves as the source for x-axis rotation
        /// @param f_angleY   TRadian with AnglePrec that serves as rotation angle for y-axis
        template <class ValueType, typename AnglePrec>
        void    fromYAxisRotation(TMatrix3<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleY);

        /// @dspecref{919}
        /// @dsphinx{TMatrix3 operations - fromZAxisRotation() QM Math, FUNC_SW_VFC_MATRIX3_OPS_FROM_Z_AXIS_ROTATION_QM, closed, REQ_SW_VFC_3D_MATRIX}
        /// @tparam ValueType The type of the data the source TMatrix3 holds
        /// @tparam AnglePrec The type used for specifying the angle
        /// @param f_mat      TMatrix3 that serves as the source for x-axis rotation
        /// @param f_angleZ   TRadian with AnglePrec that serves as rotation angle for z-axis
        template <class ValueType, typename AnglePrec>
        void    fromZAxisRotation(TMatrix3<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleZ);

        /// @dspecref{1658}
        /// @dsphinx{TMatrix3 operations - fromZYXAxisRotation() QM Math, FUNC_SW_VFC_MATRIX3_OPS_FROM_ZYX_AXIS_ROTATION_QM, closed, REQ_SW_VFC_3D_MATRIX}
        /// @tparam ValueType The type of the data the source TMatrix3 holds
        /// @tparam AnglePrec The type used for specifying the angle
        /// @param f_mat      TMatrix3 that serves as the source for z-axis rotation
        /// @param f_angleX   TRadian with AnglePrec that serves as rotation angle for x-axis
        /// @param f_angleY   TRadian with AnglePrec that serves as rotation angle for y-axis
        /// @param f_angleZ   TRadian with AnglePrec that serves as rotation angle for z-axis
        template <class ValueType, typename AnglePrec>
        void    fromZYXAxisRotation(TMatrix3<ValueType>&       f_mat,
                                    const TRadian<AnglePrec>&  f_angleX,
                                    const TRadian<AnglePrec>&  f_angleY,
                                    const TRadian<AnglePrec>&  f_angleZ);
    }
#endif

    //-----------------------------------------------------------------------------
    /// unary minus operator.
    /// @dspec{920}         The SW component "vfc" shall return a 3-dim matrix that is the componentwise
    ///                     negation of a given 3-dim matrix.
    /// @dsphinx{TMatrix3 operations - unary negation operator, FUNC_SW_VFC_MATRIX3_OPS_UNARY_NEGATION_OPERATOR, closed, REQ_SW_VFC_3D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @param f_mat        TMatrix3 that serves as the source of componentwise negation
    /// @return             The componentwise negation of specified matrix
    /// @author             zvh2hi
    /// @sa                 TMatrix3
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix3<ValueType>      operator-    (const TMatrix3<ValueType>& f_mat);

    //-----------------------------------------------------------------------------
    /// @dspec{921}         The SW component "vfc" shall multiply two given 3-dim matrices using the
    ///                     matrix product and return the resulting 3-dim matrix.
    /// @dsphinx{TMatrix3 operations - multiplication operator, FUNC_SW_VFC_MATRIX3_OPS_MULTIPLICATION_OPERATOR, closed, REQ_SW_VFC_3D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @param f_op1        TMatrix3 that serves as first matrix of componentwise addition
    /// @param f_op2        TMatrix3 that serves as second matrix of componentwise addition
    /// @return             Returns matrix*matrix product.
    /// @author             zvh2hi
    /// @sa                 TMatrix3
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix3<ValueType>      operator*    (const TMatrix3<ValueType>& f_op1, const TMatrix3<ValueType>& f_op2);

    //-----------------------------------------------------------------------------
    /// binary plus operator.
    /// @dspec{922}         The SW component "vfc" shall add two given 3-dim matrices componentwise
    ///                     and return the resulting 3-dim matrix.
    /// @dsphinx{TMatrix3 operations - addition operator, FUNC_SW_VFC_MATRIX3_OPS_ADDITION_OPERATOR, closed, REQ_SW_VFC_3D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @param f_op1        TMatrix3 that serves as first matrix of componentwise addition
    /// @param f_op2        TMatrix3 that serves as second matrix of componentwise addition
    /// @return             Componentwise addition of the specified matrices
    /// @author             zvh2hi
    /// @sa                 TMatrix3
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix3<ValueType>      operator+    (const TMatrix3<ValueType>& f_op1, const TMatrix3<ValueType>& f_op2);

    //-----------------------------------------------------------------------------
    /// binary minus operator.
    /// @dspec{923}         The SW component "vfc" shall subtract the second given 3-dim matrix
    ///                     componentwise  from the first given 3-dim matrix and return the resulting
    ///                     3-dim matrix.
    /// @dsphinx{TMatrix3 operations - subtraction operator, FUNC_SW_VFC_MATRIX3_OPS_SUBTRACTION_OPERATOR, closed, REQ_SW_VFC_3D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix3 holds
    /// @param f_op1        TMatrix3 that serves as first matrix of componentwise substraction
    /// @param f_op2        TMatrix3 that serves as second matrix of componentwise substraction
    /// @return             Componentwise substraction of the specified matrices
    /// @author             zvh2hi
    /// @sa                 TMatrix3
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix3<ValueType>      operator-    (const TMatrix3<ValueType>& f_op1, const TMatrix3<ValueType>& f_op2);

}    // namespace vfc closed

#include "vfc/geo/vfc_mat3_ops.inl"

#endif //VFC_MAT3_OPS_HPP_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_mat3_ops.hpp  $
Revision 1.11 2007/07/23 09:42:06MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
- doxygen grouping (mantis1744)
Revision 1.10 2006/11/16 14:41:09CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.9 2006/02/14 09:06:09CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed function names
Revision 1.8 2005/12/19 15:34:40CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed rotation functions
Revision 1.7 2005/12/15 10:45:06CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed docu
Revision 1.6 2005/12/15 10:17:52CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-added generation of rotation matrices
Revision 1.5 2005/12/07 16:09:22CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-moved f_mat*vec to own header
Revision 1.4 2005/11/30 09:59:47CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-more ops
Revision 1.3 2005/11/08 14:56:36CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-renamed funcs
Revision 1.2 2005/11/07 18:20:57CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed project name to vfc/geo
********************************************************************/
