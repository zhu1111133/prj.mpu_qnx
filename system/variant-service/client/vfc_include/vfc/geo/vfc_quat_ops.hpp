//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2006 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorised copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname: vfc/geo
//          Synopsis: Quaternion implementation
//  Target system(s):
//       Compiler(s): VC_71
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: zvh2hi
//  Department: CR/AEM
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_quat_ops.hpp $
///     $Revision: 1.4 $
///     $Author: Zitzewitz Henning von (CR/AEM5) (zvh2hi) $
///     $Date: 2007/07/23 09:46:51MESZ $
///     $Locker:  $
///     $Name: 0032 RC1 Hello KW07  $
///     $State: In_Development $
///
/// @par Review Information:
/// - Reviewed version:
/// - Type (use "X" to mark):
///        - [ ] Formal Review
///        - [ ] Walkthrough
///        - [ ] Inspection
/// - State including date (DD.MM.YYYY)
///        - [--.--.----] Preparation
///        - [--.--.----] Review audit
///        - [--.--.----] Integration of findings
///        - [--.--.----] Test
///        - [--.--.----] Verification of integration of findings
///        - [--.--.----] Review release
///    - Responsible:
///    - Review-Document:
//=============================================================================

#ifndef VFC_QUAT_OPS_HPP_INCLUDED
#define VFC_QUAT_OPS_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_trig.hpp"

#include "vfc/geo/vfc_quat.hpp"

namespace vfc
{    // namespace vfc opened

    //-----------------------------------------------------------------------------
    /// @dspec{954}         The SW component "vfc" shall calculate and return scalar value
    ///                     of the dot product of two given quaternions.
    /// @dsphinx{TQuaternion operations - dot(), FUNC_SW_VFC_QUAT_OPS_DOT_PRODUCT, closed, REQ_SW_VFC_QUATERNION}
    /// returns the dot     product of two quaternions.
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param f_a_quat     a quaternion reference
    /// @param f_b_quat     a quaternion reference
    /// @return             value of dot product
    //-----------------------------------------------------------------------------
    template <class ValueType>
    ValueType   dot (const TQuaternion<ValueType>& f_a_quat, const TQuaternion<ValueType>& f_b_quat);

    //-----------------------------------------------------------------------------
    /// @dspec{955}         The SW component "vfc" shall calculate and return the conjugated
    ///                     quaternion from a given quaternion.
    /// @dsphinx{TQuaternion operations - conjugate(), FUNC_SW_VFC_QUAT_OPS_CONJUGATE, closed, REQ_SW_VFC_QUATERNION}
    /// returns the conjugate (q*) of given quaternion.
    /// @par Algorithm:
    /// @f[\hat{q}^*=\begin{pmatrix}-qx\\-qy\\-qz\\qw\end{pmatrix}@f]
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param f_quat       a quaternion reference
    /// @return             conjugate of specified quaternion
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TQuaternion<ValueType>        conjugate    (const TQuaternion<ValueType>& f_quat);

    //-----------------------------------------------------------------------------
    /// @dspec{956}         The SW component "vfc" shall calculate and return the inverse
    ///                     quaternion of a given quaternion.
    /// @dsphinx{TQuaternion operations - inverse(), FUNC_SW_VFC_QUAT_OPS_INVERSE, closed, REQ_SW_VFC_QUATERNION, REQ_SW_VFC_SECURITY_TESTS}
    /// returns the inverse (q-1) of given unit-quaternion.
    /// @pre    specified quaternion must not have zero length
    /// @par    Algorithm: negation of rotation axis
    /// @post   returns a unit quaternion
    /// @f[\hat{q}^{-1}=\hat{q}^*=\begin{pmatrix}-qx\\-qy\\-qz\\qw\end{pmatrix}\qquad ;\left \Vert \hat{q} \right \Vert = 1@f]
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param f_quat       a quaternion reference
    /// @return             inverse of specified quaternion
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TQuaternion<ValueType>        inverse        (const TQuaternion<ValueType>& f_quat);

    //-----------------------------------------------------------------------------
    /// @dspec{957}         The SW component "vfc" shall set a given quaternion to the
    ///                     quaternion representing identity.
    /// @dsphinx{TQuaternion operations - identity(), FUNC_SW_VFC_QUAT_OPS_IDENTITY, closed, REQ_SW_VFC_QUATERNION}
    /// sets specified quaternion to a identity quaternion q(0,0,0,1).
    /// @par    Algorithm:
    /// @f[\hat{q}_I=\begin{pmatrix}0\\0\\0\\1\end{pmatrix}@f]
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param f_quat       a quaternion reference
    //-----------------------------------------------------------------------------
    template <class ValueType>
    void            identity    (TQuaternion<ValueType>& f_quat);

    //-----------------------------------------------------------------------------
    /// @dspec{958}         The SW component "vfc" shall calculate and return the L2 norm
    ///                     of a given quaternion.
    /// @dsphinx{TQuaternion operations - length(), FUNC_SW_VFC_QUAT_OPS_LENGTH, closed, REQ_SW_VFC_QUATERNION}
    /// returns the length (L2 norm) of specified quaternion.
    /// @par    Algorithm:
    /// @f[l=\sqrt{q \bullet  q}@f]
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param f_quat       a quaternion reference
    /// @return             L2 norm of specified quaternion
    //-----------------------------------------------------------------------------
    template <class ValueType>
    ValueType    length        (const TQuaternion<ValueType>& f_quat);


    //-----------------------------------------------------------------------------
    /// @dspec{1677}        The SW component "vfc" shall normalize a given quaternion and
    ///                     return the normalized quaternion.
    /// @dsphinx{TQuaternion operations - normalized(), FUNC_SW_VFC_QUAT_OPS_NORMALIZED, closed, REQ_SW_VFC_QUATERNION}
    /// returns a normalized copy of specified quaternion.
    /// @note Due to numeric effects, the length of the resulting quaternion may be up to 4ulp (2eps) away from 1.0.
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param f_quat       a quaternion reference
    /// @return             the normalized quaternion
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TQuaternion<ValueType>        normalized    (const TQuaternion<ValueType>& f_quat);

    //-----------------------------------------------------------------------------
    /// @dspec{959}         The SW component "vfc" shall normalize a given quaternion,
    ///                     store the normalized quaternion in the given quaternion and
    ///                     return the L2 norm of the quaternion before the normalization.
    /// @dsphinx{TQuaternion operations - normalize(), FUNC_SW_VFC_QUAT_OPS_NORMALIZE, closed, REQ_SW_VFC_QUATERNION}
    /// normalizes the specified quaternion and returns the length before normalization.
    /// @note Due to numeric effects, the length of the resulting quaternion may be up to 4ulp (2eps) away from 1.0.
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param f_quat       a quaternion reference
    /// @return             the length of the specified quaternion before normalization
    //-----------------------------------------------------------------------------
    template <class ValueType>
    ValueType    normalize    (TQuaternion<ValueType>& f_quat);


    //-----------------------------------------------------------------------------
    /// @dspec{1678}        The SW component "vfc" shall set the entries of a given quaternion
    ///                     to represent the rotation around a given axis and a given rotation angle.
    /// @dsphinx{TQuaternion operations - fromAxisAngleRotation(), FUNC_SW_VFC_QUAT_OPS_FROM_AXIS_ANGLE_ROTATION_WITH_COORDINATES, closed, REQ_SW_VFC_QUATERNION}
    /// sets quaternion to specified axis-angle rotation, the axis vector doesn't
    /// have to be normalized.
    /// @pre the value type of the specified quaternion has to be a floating point type
    /// @par Algorithm:
    /// @f[\hat{q}=\begin{pmatrix}x\ \sin (\frac{\phi}{2})\\y\ \sin (\frac{\phi}{2})\\z\ \sin (\frac{\phi}{2})\\\cos (\frac{\phi}{2})\end{pmatrix}@f]
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param[out] f_quat  a quaternion reference
    /// @param f_xComp      x value
    /// @param f_yComp      y value
    /// @param f_zComp      z value
    /// @param f_phi        angle value
    //-----------------------------------------------------------------------------
    template <class ValueType>
    void    fromAxisAngleRotation    (TQuaternion<ValueType>& f_quat, const ValueType& f_xComp, const ValueType& f_yComp, const ValueType& f_zComp, const TRadian<ValueType>& f_phi);


    //-----------------------------------------------------------------------------
    /// @dspecref{1678}
    /// @dsphinx{TQuaternion operations - fromAxisAngleRotation(), FUNC_SW_VFC_QUAT_OPS_FROM_AXIS_ANGLE_ROTATION_WITH_AXIS, closed, REQ_SW_VFC_QUATERNION}
    /// sets quaternion to specified axis-angle rotation, the axis can be of any
    /// type if it offers a subscript operator [].
    /// @pre                the value type of the specified quaternion has to be a floating point type
    /// @sa                 fromAxisAngleRotation()
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @tparam AxisType    axis-angle type
    /// @param[out] f_quat  a quaternion reference
    /// @param f_axis       axis value
    /// @param f_phi        angle value
    //-----------------------------------------------------------------------------
    template <class ValueType, class AxisType>
    void    fromAxisAngleRotation    (TQuaternion<ValueType>& f_quat, const AxisType& f_axis, const TRadian<ValueType>& f_phi);

    //-----------------------------------------------------------------------------
    /// @dspec{960}     The SW component "vfc" shall set the entries of a given quaternion
    ///                 to represent the rotation around a specified axis and a given rotation angle.
    /// @dsphinx{TQuaternion operations - fromXAxisRotation(), FUNC_SW_VFC_QUAT_OPS_FROM_X_AXIS_ROTATION, closed, REQ_SW_VFC_QUATERNION}
    /// sets quaternion to a rotation around x-axis with specified angle.
    /// @pre                the value type of the specified quaternion has to be a floating point type
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param[out] f_quat  a quaternion reference
    /// @param f_angleX     rotation angle
    //-----------------------------------------------------------------------------
    template <class ValueType>
    void    fromXAxisRotation       (TQuaternion<ValueType>& f_quat, const TRadian<ValueType>& f_angleX);


    //-----------------------------------------------------------------------------
    /// @dspecref{960}
    /// sets quaternion to a rotation around y-axis with specified angle.
    /// @dsphinx{TQuaternion operations - fromYAxisRotation(), FUNC_SW_VFC_QUAT_OPS_FROM_Y_AXIS_ROTATION, closed, REQ_SW_VFC_QUATERNION}
    /// @pre                the value type of the specified quaternion has to be a floating point type
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param[out] f_quat  a quaternion reference
    /// @param f_angleY     rotation angle
    //-----------------------------------------------------------------------------
    template <class ValueType>
    void    fromYAxisRotation        (TQuaternion<ValueType>& f_quat, const TRadian<ValueType>& f_angleY);

    //-----------------------------------------------------------------------------
    /// @dspecref{960}
    /// sets quaternion to a rotation around z-axis with specified angle.
    /// @dsphinx{TQuaternion operations - fromZAxisRotation(), FUNC_SW_VFC_QUAT_OPS_FROM_Z_AXIS_ROTATION, closed, REQ_SW_VFC_QUATERNION}
    /// @pre the value type of the specified quaternion has to be a floating point type
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param[out] f_quat  a quaternion reference
    /// @param f_angleZ     rotation angle
    //-----------------------------------------------------------------------------
    template <class ValueType>
    void    fromZAxisRotation        (TQuaternion<ValueType>& f_quat, const TRadian<ValueType>& f_angleZ);


    //-----------------------------------------------------------------------------
    /// Spherical linear interpolation (slerp).
    /// @dspec{961}     The SW component "vfc" shall interpolate between a given start
    ///                 quaternion and a given end quaternion using a given scalar interpolation
    ///                 parameter and return the interpolated quaternion.
    /// @dsphinx{TQuaternion operations - slerp(), FUNC_SW_VFC_QUAT_OPS_SLERP, closed, REQ_SW_VFC_QUATERNION}
    /// @par Description:
    /// Spherical linear interpolation is an operation that, given two unit
    /// quaternions q and r, and a parameter @f$t\ \in \left [ 0,1 \right ]@f$,
    /// computes an interpolated quaternion.\n
    /// For values of t the slerp function computes unique interpolated quaternions
    /// that together constitute the shortest arc on four-dimensional unit sphere from
    /// q(t=0) to r(t=1). The arc is located on the circle that is formed from the
    /// intersection between the plane given by q,r and the origin, and the
    /// four-dimensional unit sphere.\n
    /// The computed rotation quaternion rotates around a fixed axis with constant
    /// speed.
    /// @par Implemented formula:
    /// @f[slerp(q,r,t) = \frac{\sin (\phi\ (1-t))}{\sin (\phi)}q+\frac{\sin (\phi \ t)}{\sin (\phi)}r@f]
    /// @f[\text{with} \qquad \cos (\phi) = q \bullet r @f]
    /// @pre
    /// - the value type of the specified quaternion has to be a floating point type
    /// - q and r have to be unit length (+- 2 epsilon)
    /// - @f$t\ \in \left [ 0,1 \right ]@f$
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param f_q_quat     start quaternion (t=0)
    /// @param f_r_quat     end quaternion (t=1)
    /// @param f_t          interpolation parameter t E[0,1]
    /// @return             the interpolated quaternion
    //-----------------------------------------------------------------------------
    template <class  ValueType>
    TQuaternion<ValueType>   slerp(  const TQuaternion<ValueType>&   f_q_quat,
                                const TQuaternion<ValueType>&   f_r_quat,
                                const ValueType                 f_t
    );

    //-----------------------------------------------------------------------------
    /// Specialization of slerp to switch between 64 and 32 bit calculation
    /// @dspecref{961}
    /// @dsphinx{TQuaternion operations - slerp(), FUNC_SW_VFC_QUAT_OPS_SLERP_SWITCHED_RESOLUTION, closed, REQ_SW_VFC_QUATERNION, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @tparam acos_func   acos function taking a data of type ValueType and returning a TRadian<ValueType>
    /// @tparam sin_func    sin function taking a TRadian<ValueType> and returning a data of type ValueType
    /// @param f_q_quat     start quaternion (t=0)
    /// @param f_r_quat     end quaternion (t=1)
    /// @param f_t          interpolation parameter t E[0,1]
    /// @return             the interpolated quaternion
    //-----------------------------------------------------------------------------
    template <class  ValueType, TRadian<ValueType>(acos_func)(const ValueType&), ValueType(sin_func)(const TRadian<ValueType>&)>
    TQuaternion<ValueType>   slerp(  const TQuaternion<ValueType>&   f_q_quat,
                                const TQuaternion<ValueType>&   f_r_quat,
                                const ValueType                 f_t
    );

    //-----------------------------------------------------------------------------
    /// Specialization of fromAxisAngleRotation to switch between 64 and 32 bit calculation
    /// @dspecref{1678}
    /// @dsphinx{TQuaternion operations - fromAxisAngleRotation(), FUNC_SW_VFC_QUAT_OPS_FROM_AXIS_ANGLE_ROTATION_SWITCHED_RESOLUTION, closed, REQ_SW_VFC_QUATERNION}
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @tparam cos_func    cos function taking a TRadian<ValueType> and returning a data of type ValueType
    /// @tparam sin_func    sin function taking a TRadian<ValueType> and returning a data of type ValueType
    /// @param[out] f_quat  a quaternion reference
    /// @param f_xComp      x value
    /// @param f_yComp      y value
    /// @param f_zComp      z value
    /// @param f_phi        angle value
    //-----------------------------------------------------------------------------
    template <class ValueType, ValueType(cos_func)(const TRadian<ValueType>&), ValueType(sin_func)(const TRadian<ValueType>&)>
    void    fromAxisAngleRotation(TQuaternion<ValueType>& f_quat, const ValueType& f_xComp, const ValueType& f_yComp, const ValueType& f_zComp,
                                  const TRadian<ValueType>& f_phi);

#ifdef VFC_ENABLE_QM_MATH
    // Non qualified functions for ASIL moved to separate namespace
    namespace only_qm
    {
        //-----------------------------------------------------------------------------
        /// fromAxisAngleRotation for 64 bit calculation
        /// @dspecref{1678}
        /// @dsphinx{TQuaternion operations - fromAxisAngleRotation() QM Math, FUNC_SW_VFC_QUAT_OPS_FROM_AXIS_ANGLE_ROTATION_WITH_COORDINATES_QM, closed, REQ_SW_VFC_QUATERNION}
        /// @tparam ValueType   The type of the data that a Quaternion holds
        /// @param[out] f_quat  a quaternion reference
        /// @param f_xComp      x value
        /// @param f_yComp      y value
        /// @param f_zComp      z value
        /// @param f_phi        angle value
        //-----------------------------------------------------------------------------
        template <class ValueType>
        void    fromAxisAngleRotation(TQuaternion<ValueType>& f_quat, const ValueType& f_xComp, const ValueType& f_yComp, const ValueType& f_zComp, const TRadian<ValueType>& f_phi);

        //-----------------------------------------------------------------------------
        /// fromAxisAngleRotation for 64 bit calculation
        /// @dspecref{1678}
        /// @dsphinx{TQuaternion operations - fromAxisAngleRotation() QM Math, FUNC_SW_VFC_QUAT_OPS_FROM_AXIS_ANGLE_ROTATION_WITH_AXIS_QM, closed, REQ_SW_VFC_QUATERNION}
        /// @tparam ValueType   The type of the data that a Quaternion holds
        /// @tparam AxisType    axis-angle type
        /// @param[out] f_quat  a quaternion reference
        /// @param f_axis       axis value
        /// @param f_phi        angle value
        //-----------------------------------------------------------------------------
        template <class ValueType, class AxisType>
        void    fromAxisAngleRotation(TQuaternion<ValueType>& f_quat, const AxisType& f_axis, const TRadian<ValueType>& f_phi);

        //-----------------------------------------------------------------------------
        /// fromXAxisRotation for 64 bit calculation
        /// @dspecref{960}
        /// @dsphinx{TQuaternion operations - fromXAxisRotation() QM Math, FUNC_SW_VFC_QUAT_OPS_FROM_X_AXIS_ROTATION_QM, closed, REQ_SW_VFC_QUATERNION}
        /// @tparam ValueType   The type of the data that a Quaternion holds
        /// @param[out] f_quat  a quaternion reference
        /// @param f_angleX     rotation angle
        //-----------------------------------------------------------------------------
        template <class ValueType>
        void    fromXAxisRotation(TQuaternion<ValueType>& f_quat, const TRadian<ValueType>& f_angleX);

        //-----------------------------------------------------------------------------
        /// fromYAxisRotation for 64 bit calculation
        /// @dspecref{960}
        /// @dsphinx{TQuaternion operations - fromYAxisRotation() QM Math, FUNC_SW_VFC_QUAT_OPS_FROM_Y_AXIS_ROTATION_QM, closed, REQ_SW_VFC_QUATERNION}
        /// @tparam ValueType   The type of the data that a Quaternion holds
        /// @param[out] f_quat  a quaternion reference
        /// @param f_angleY     rotation angle
        //-----------------------------------------------------------------------------
        template <class ValueType>
        void    fromYAxisRotation(TQuaternion<ValueType>& f_quat, const TRadian<ValueType>& f_angleY);

        //-----------------------------------------------------------------------------
        /// fromZAxisRotation for 64 bit calculation
        /// @dspecref{960}
        /// @dsphinx{TQuaternion operations - fromZAxisRotation() QM Math, FUNC_SW_VFC_QUAT_OPS_FROM_Z_AXIS_ROTATION_QM, closed, REQ_SW_VFC_QUATERNION}
        /// @tparam ValueType   The type of the data that a Quaternion holds
        /// @param[out] f_quat  a quaternion reference
        /// @param f_angleZ     rotation angle
        //-----------------------------------------------------------------------------
        template <class ValueType>
        void    fromZAxisRotation(TQuaternion<ValueType>& f_quat, const TRadian<ValueType>& f_angleZ);

        //-----------------------------------------------------------------------------
        /// slerp for 64 bit calculation
        /// @dspecref{961}
        /// @dsphinx{TQuaternion operations - slerp() QM Math, FUNC_SW_VFC_QUAT_OPS_SLERP_QM, closed, REQ_SW_VFC_QUATERNION}
        /// @tparam ValueType   The type of the data that a Quaternion holds
        /// @param f_q_quat     start quaternion (t=0)
        /// @param f_r_quat     end quaternion (t=1)
        /// @param f_t          interpolation parameter t E[0,1]
        /// @return             the interpolated quaternion
        //-----------------------------------------------------------------------------
        template <class  ValueType>
        TQuaternion<ValueType>   slerp   (   const TQuaternion<ValueType>&   f_q_quat,
                                        const TQuaternion<ValueType>&   f_r_quat,
                                        const ValueType                 f_t
                                    );

        //-----------------------------------------------------------------------------
        /// squad for 64 bit calculation
        /// @dspecref{1679}
        /// @dsphinx{TQuaternion operations - squad() QM Math, FUNC_SW_VFC_QUAT_OPS_SQUAD_QM, closed, REQ_SW_VFC_QUATERNION}
        /// @tparam ValueType   The type of the data that a Quaternion holds
        /// @param f_p_quat     start quaternion (t=0)
        /// @param f_a_quat     inner quadrangle point
        /// @param f_b_quat     inner quadrangle point
        /// @param f_q_quat     end quaternion (t=1)
        /// @param f_t          interpolation parameter t E[0,1]
        /// @return             the interpolated quaternion
        //-----------------------------------------------------------------------------
        template <class ValueType>
        TQuaternion<ValueType>   squad(const TQuaternion<ValueType>&   f_p_quat,
            const TQuaternion<ValueType>&   f_a_quat,
            const TQuaternion<ValueType>&   f_b_quat,
            const TQuaternion<ValueType>&   f_q_quat,
            const ValueType                 f_t
        );
    }
#endif

    //-----------------------------------------------------------------------------
    /// spherical cubic (quadrangle)  interpolation (squad).
    /// @dspec{1679}     The SW component "vfc" shall interpolate between a given start
    ///                  quaternion and a given end quaternion using two given inner quadrangle
    ///                  points a and b and using a given scalar interpolation parameter and
    ///                  return the interpolated quaternion.
    /// @dsphinx{TQuaternion operations - squad(), FUNC_SW_VFC_QUAT_OPS_SQUAD, closed, REQ_SW_VFC_QUATERNION}
    /// @par Description:
    /// The function squad does a cubic interpolation between data points p and q
    /// by an amount @f$t\ \in \left [ 0,1 \right ]@f$.\n
    /// To achieve C2 continuity between curve segments, a cubic interpolation must
    /// be done. In quaternion space this is somewhat complicated. The method used
    /// is to compose a cubic interpolation as a set of three linear interpolations.\n
    /// First between the data points and two other (carefully chosen) points, and
    /// then between the remaining points by an amount k specified by the logistic
    /// equation @f$k = 2t(1-t)@f$.\n
    /// If the auxiliary points are chosen properly, then C2 continuity can be ensured.
    /// @par
    /// @f[squad ( p, a, b, q, t) = slerp(\ slerp( p, q, t),\ slerp( a, b, t),\ 2t(1-t))@f]
    /// @par
    /// The points a and b are called inner quadrangle points, and have to be chosen
    /// carefully so that continuity is guaranteed across segments.
    /// Given a quadrangle of quaternions,  where @f$q_i@f$ and @f$q_{i+1}@f$ are our
    /// data points, we can guarantee C2 continuity by choosing @f$s_i@f$ and @f$s_{i+1}@f$
    /// as follows:
    /// @par
    /// @f[\text{for} \qquad squad(q_i,s_i,s_{i+1},q_{i+1})@f]
    /// @f[s_i = q_i * \exp \left (-\frac {\log (q_i^{-1}\bullet q_{i+1})+\log (q_i^{-1}\bullet q_{i-1})}{4}\right )@f]
    /// @pre
    /// - the value type of the specified quaternion has to be a floating point type
    /// - p,a,b,q have to be unit length
    /// - @f$t\ \in \left [ 0,1 \right ]@f$
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param f_p_quat     start quaternion (t=0)
    /// @param f_a_quat     inner quadrangle point
    /// @param f_b_quat     inner quadrangle point
    /// @param f_q_quat     end quaternion (t=1)
    /// @param f_t          interpolation parameter t E[0,1]
    /// @return             the interpolated quaternion
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TQuaternion<ValueType>   squad  (   const TQuaternion<ValueType>&   f_p_quat,
                                        const TQuaternion<ValueType>&   f_a_quat,
                                        const TQuaternion<ValueType>&   f_b_quat,
                                        const TQuaternion<ValueType>&   f_q_quat,
                                        const ValueType                 f_t
                                    );

    // binary

    //-----------------------------------------------------------------------------
    /// binary mul operator.
    /// @dspec{962}         The SW component "vfc" shall multiply two given quaternions using
    ///                     the quaternion product and return the resulting quaternion.
    /// @dsphinx{TQuaternion - multiplication operator, FUNC_SW_VFC_QUAT_OPS_MULTIPLICATION_OPERATOR, closed, REQ_SW_VFC_QUATERNION}
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param f_op1        a quaternion
    /// @param f_op2        a quaternion
    /// @return             a quaternion
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TQuaternion<ValueType>   operator*    (const TQuaternion<ValueType>& f_op1, const TQuaternion<ValueType>& f_op2);

    //-----------------------------------------------------------------------------
    /// binary plus operator.
    /// @dspec{963}         The SW component "vfc" shall add two given quaternions componentwise
    ///                     and return the resulting quaternion.
    /// @dsphinx{TQuaternion - addition operator, FUNC_SW_VFC_QUAT_OPS_ADDITION_OPERATOR, closed, REQ_SW_VFC_QUATERNION}
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param f_op1        a quaternion
    /// @param f_op2        a quaternion
    /// @return             a quaternion
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TQuaternion<ValueType>   operator+    (const TQuaternion<ValueType>& f_op1, const TQuaternion<ValueType>& f_op2);

    //-----------------------------------------------------------------------------
    /// binary minus operator.
    /// @dspec{964}         The SW component "vfc" shall subtract from the first given quaternion
    ///                     the second given quaternion componentwise and return the resulting quaternion.
    /// @dsphinx{TQuaternion - subtraction operator, FUNC_SW_VFC_QUAT_OPS_SUBTRACTION_OPERATOR, closed, REQ_SW_VFC_QUATERNION}
    /// @author             zvh2hi
    /// @sa                 TQuaternion
    /// @tparam ValueType   The type of the data that a Quaternion holds
    /// @param f_op1        a quaternion
    /// @param f_op2        a quaternion
    /// @return             a quaternion
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TQuaternion<ValueType>   operator-    (const TQuaternion<ValueType>& f_op1, const TQuaternion<ValueType>& f_op2);


}    // namespace vfc closed

#include "vfc/geo/vfc_quat_ops.inl"

#endif //VFC_QUAT_OPS_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_quat_ops.hpp  $
//  Revision 1.4 2007/07/23 09:46:51MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
//  - doxygen grouping (mantis1744)
//  Revision 1.3 2006/11/16 14:41:12CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - replaced tabs with 4 spaces (mantis1294)
//  Revision 1.2 2006/10/13 10:00:24CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - changed header/footer template
//  - added documentation
//  Revision 1.1 2006/07/07 10:07:03CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/geo/geo.pj
//=============================================================================
