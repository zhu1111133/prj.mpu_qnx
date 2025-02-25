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
///     $Source: vfc_quat_ops.inl $
///     $Revision: 1.7 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2016/03/30 15:34:30MESZ $
///     $Locker:  $
///     $Name:  $
///     $State: in_work $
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

#ifndef VFC_QUAT_OPS_INl_INCLUDED
#define VFC_QUAT_OPS_INl_INCLUDED

#include "vfc/core/vfc_type_traits.hpp"     // used for TIsFloating<>
#include "vfc/core/vfc_static_assert.hpp"   // used for VFC_STATIC_ASSERT
#include "vfc/core/vfc_assert.hpp"          // used for VFC_REQUIRE(), VFC_REQUIRE2()
#include "vfc/core/vfc_math.hpp"            // used for isEqual(), sqrt(),


template <class ValueType>
inline
ValueType   vfc::dot (const TQuaternion<ValueType>& f_a_quat, const TQuaternion<ValueType>& f_b_quat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for dot(TQuaternion,TQuaternion)");
    return      f_a_quat.x()*f_b_quat.x()
            +   f_a_quat.y()*f_b_quat.y()
            +   f_a_quat.z()*f_b_quat.z()
            +   f_a_quat.w()*f_b_quat.w();
}


template <class ValueType>
inline
vfc::TQuaternion<ValueType>        vfc::conjugate    (const TQuaternion<ValueType>& f_quat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for conjugate(TQuaternion)");
    return TQuaternion<ValueType>(-f_quat.x(),-f_quat.y(),-f_quat.z(),f_quat.w());
}


template <class ValueType>
inline
vfc::TQuaternion<ValueType>        vfc::inverse        (const TQuaternion<ValueType>& f_quat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for inverse(TQuaternion)");
    TQuaternion<ValueType> l_quat = f_quat;
    const ValueType len = length(l_quat);
    VFC_REQUIRE2(false==isZero(len), "quaternion must not have (numerically) zero length");

    if (false==isEqual(typedOne<ValueType>(), length(l_quat)))
    {
        l_quat.operator/=(len); // normalize using already calculated length
    }
    return conjugate(l_quat);
}


template <class ValueType>
inline
void            vfc::identity    (TQuaternion<ValueType>& f_quat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for identity(TQuaternion)");
    f_quat.set( static_cast<ValueType>(0),
                static_cast<ValueType>(0),
                static_cast<ValueType>(0),
                static_cast<ValueType>(1));
}

template <class ValueType>
inline
ValueType    vfc::length        (const TQuaternion<ValueType>& f_quat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for length(TQuaternion)");
    const ValueType sqrSum  =   dot(f_quat,f_quat);

    return static_cast<ValueType>(sqrt(sqrSum));
}

template <class ValueType>
inline
vfc::TQuaternion<ValueType>        vfc::normalized    (const TQuaternion<ValueType>& f_quat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for normalized(TQuaternion)");
    return f_quat/length(f_quat);
}


template <class ValueType>
inline
ValueType    vfc::normalize    (TQuaternion<ValueType>& f_quat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for normalize(TQuaternion)");
    const ValueType len = length(f_quat);
    f_quat/=len;
    return len;
}

template <class ValueType, class AxisType>
inline
void    vfc::fromAxisAngleRotation    (TQuaternion<ValueType>& f_quat, const AxisType& f_axis, const TRadian<ValueType>& f_phi)
{
    fromAxisAngleRotation   (   f_quat,
                                static_cast<ValueType>(f_axis[0]),
                                static_cast<ValueType>(f_axis[1]),
                                static_cast<ValueType>(f_axis[2]),
                                f_phi
                            );
}

template <class ValueType>
inline
void    vfc::fromXAxisRotation    (TQuaternion<ValueType>& f_quat, const TRadian<ValueType>& f_angleX)
{
    fromAxisAngleRotation   (   f_quat,
                                static_cast<ValueType>(1),
                                static_cast<ValueType>(0),
                                static_cast<ValueType>(0),
                                f_angleX
                            );
}

template <class ValueType>
inline
void    vfc::fromYAxisRotation    (TQuaternion<ValueType>& f_quat, const TRadian<ValueType>& f_angleY)
{
    fromAxisAngleRotation   (   f_quat,
                                static_cast<ValueType>(0),
                                static_cast<ValueType>(1),
                                static_cast<ValueType>(0),
                                f_angleY
                            );
}

template <class ValueType>
inline
void    vfc::fromZAxisRotation    (TQuaternion<ValueType>& f_quat, const TRadian<ValueType>& f_angleZ)
{
    fromAxisAngleRotation   (   f_quat,
                                static_cast<ValueType>(0),
                                static_cast<ValueType>(0),
                                static_cast<ValueType>(1),
                                f_angleZ
                            );
}

template <class ValueType, ValueType(cos_func)(const vfc::TRadian<ValueType>&), ValueType(sin_func)(const vfc::TRadian<ValueType>&)>
inline
void    vfc::fromAxisAngleRotation(TQuaternion<ValueType>& f_quat, const ValueType& f_xComp, const ValueType& f_yComp, const ValueType& f_zComp, const TRadian<ValueType>& f_phi)
{
    VFC_STATIC_ASSERT(TIsFloating<ValueType>::value);

    const ValueType norm = static_cast<ValueType>(sqrt(sqr(f_xComp) + sqr(f_yComp) + sqr(f_zComp)));

    // sets quat to identity, if rotation axis degenerates to point at origin
    // don't assert

    if (isZero(norm))
    {
        identity(f_quat);
    }
    else
    {
        const   ValueType          oneOverNorm = static_cast<ValueType>(1) / norm;
        const   TRadian<ValueType> angleHalf = static_cast<ValueType>(0.5)*f_phi;
        const   ValueType          sinAngleHalf = static_cast<ValueType>(sin_func(angleHalf));

        // with unit length axis vector(x,y,z)
        // => quat is unit getLength as well:
        //      sin2*x2 + sin2*y2 + sin2*z2 + cos2
        //  =   (x2+y2+z2)*sin2+cos2                    | with x2+y2+z2 == 1.
        //  =   sin2+cos2
        //  =   1.

        f_quat.set((sinAngleHalf * f_xComp * oneOverNorm),
            (sinAngleHalf * f_yComp * oneOverNorm),
            (sinAngleHalf * f_zComp * oneOverNorm),
            static_cast<ValueType>(cos_func(angleHalf))
        );
    }
}

template <class ValueType>
inline
void    vfc::fromAxisAngleRotation(TQuaternion<ValueType>& f_quat, const ValueType& f_xComp, const ValueType& f_yComp, const ValueType& f_zComp, const TRadian<ValueType>& f_phi)
{
    fromAxisAngleRotation<ValueType, &vfc::cos, &vfc::sin>(f_quat, f_xComp, f_yComp, f_zComp, f_phi);
}

template <class  ValueType,
vfc::TRadian<ValueType>(acos_func)(const ValueType&), ValueType(sin_func)(const vfc::TRadian<ValueType>&)>
inline
vfc::TQuaternion<ValueType>    vfc::slerp    ( const TQuaternion<ValueType>&   f_q_quat,
                                               const TQuaternion<ValueType>&   f_r_quat,
                                               const ValueType                 f_t)
{
    VFC_STATIC_ASSERT (TIsFloating<ValueType>::value);

    // spherical linear interpolation (slerp)

    // function requires two unit length quaternions
    VFC_REQUIRE2(   (       isEqual(static_cast<ValueType>(1), length(f_q_quat), typedTwo<ValueType>()*numeric_limits<ValueType>::epsilon())
                        &&  isEqual(static_cast<ValueType>(1), length(f_r_quat), typedTwo<ValueType>()*numeric_limits<ValueType>::epsilon())),
                    "quaternions have to be unit length"
                );

    // function requires 0<=f_t<=1
    VFC_REQUIRE2(   ( static_cast<ValueType>(0) <= f_t && static_cast<ValueType>(1) >= f_t),
                    "interpolation parameter has to be between [0..1]"
                );

    // calculating _half_ angle phi between two unit length quaternions
    // cos(phi/2) = q0.w*q1.w + q0.x*q1.x + q0.y*q1.y + q0.z * q1.z
    //            = q0 <dot> q1

    ValueType cosPhiHalf = dot(f_q_quat, f_r_quat);

    ValueType negate_2nd_if_needed = static_cast<ValueType>(1);
    if (vfc::isNegative(cosPhiHalf))
    {
        // make sure to interpolate along shorter of both possible paths along sphere
        negate_2nd_if_needed = static_cast<ValueType>(-1);
        cosPhiHalf = -cosPhiHalf;
    }

    if (cosPhiHalf < static_cast<ValueType>(1))
    {
        const TRadian<ValueType>   phiHalf(acos_func(cosPhiHalf));
        const ValueType         sinPhiHalf = sin_func(phiHalf);
        const ValueType oneOverSinPhiHalf = typedOne<ValueType>() / sinPhiHalf;

        const ValueType fac1 = sin_func(vfc::operator*(phiHalf, (typedOne<ValueType>() - f_t))) * oneOverSinPhiHalf;
        const ValueType fac2 = sin_func(vfc::operator*(phiHalf, f_t))  * oneOverSinPhiHalf;

        return    (                     static_cast<ValueType>(fac1)*f_q_quat)
                + (negate_2nd_if_needed*static_cast<ValueType>(fac2)*f_r_quat);
    }
    else
    {
        // if both inputs are quasi identical, don't try to interpolate, arbitrarily return first quaternion.
        return f_q_quat;
    }
}

template <class  ValueType>
inline
vfc::TQuaternion<ValueType> vfc::slerp  (const TQuaternion<ValueType>&   f_q_quat,
                                         const TQuaternion<ValueType>&   f_r_quat,
                                         const ValueType                 f_t)
{
    return slerp<ValueType, &vfc::acos<vfc::TRadian>, &vfc::sin>(f_q_quat, f_r_quat, f_t);
}

#ifdef VFC_ENABLE_QM_MATH
template <class ValueType>
inline
void    vfc::only_qm::fromAxisAngleRotation(TQuaternion<ValueType>& f_quat, const ValueType& f_xComp, const ValueType& f_yComp, const ValueType& f_zComp, const TRadian<ValueType>& f_phi)
{
    vfc::fromAxisAngleRotation<ValueType, &vfc::only_qm::cos, &vfc::only_qm::sin>(f_quat, f_xComp, f_yComp, f_zComp, f_phi);
}

template <class  ValueType>
inline
    vfc::TQuaternion<ValueType> vfc::only_qm::slerp (const TQuaternion<ValueType>&   f_q_quat,
                                                     const TQuaternion<ValueType>&   f_r_quat,
                                                     const ValueType                 f_t)
{
    return vfc::slerp<ValueType,  &vfc::only_qm::acos, &vfc::only_qm::sin>(f_q_quat, f_r_quat, f_t);
}
#endif

#ifdef VFC_ENABLE_QM_MATH
template <class ValueType, class AxisType>
inline
void    vfc::only_qm::fromAxisAngleRotation(TQuaternion<ValueType>& f_quat, const AxisType& f_axis, const TRadian<ValueType>& f_phi)
{
    vfc::only_qm::fromAxisAngleRotation(f_quat,
        static_cast<ValueType>(f_axis[0]),
        static_cast<ValueType>(f_axis[1]),
        static_cast<ValueType>(f_axis[2]),
        f_phi
    );
}

template <class ValueType>
inline
void    vfc::only_qm::fromXAxisRotation(TQuaternion<ValueType>& f_quat, const TRadian<ValueType>& f_angleX)
{
    vfc::only_qm::fromAxisAngleRotation(f_quat,
        static_cast<ValueType>(1),
        static_cast<ValueType>(0),
        static_cast<ValueType>(0),
        f_angleX
    );
}

template <class ValueType>
inline
void    vfc::only_qm::fromYAxisRotation(TQuaternion<ValueType>& f_quat, const TRadian<ValueType>& f_angleY)
{
    vfc::only_qm::fromAxisAngleRotation(f_quat,
        static_cast<ValueType>(0),
        static_cast<ValueType>(1),
        static_cast<ValueType>(0),
        f_angleY
    );
}

template <class ValueType>
inline
void    vfc::only_qm::fromZAxisRotation(TQuaternion<ValueType>& f_quat, const TRadian<ValueType>& f_angleZ)
{
    vfc::only_qm::fromAxisAngleRotation(f_quat,
        static_cast<ValueType>(0),
        static_cast<ValueType>(0),
        static_cast<ValueType>(1),
        f_angleZ
    );
}

template <class ValueType>
inline
vfc::TQuaternion<ValueType>    vfc::only_qm::squad
(   const TQuaternion<ValueType>& f_p_quat,
    const TQuaternion<ValueType>& f_a_quat,
    const TQuaternion<ValueType>& f_b_quat,
    const TQuaternion<ValueType>& f_q_quat,
    const ValueType f_t)
{
    const ValueType k = typedTwo<ValueType>() * f_t * (typedOne<ValueType>() - f_t);

    TQuaternion<ValueType>  slerpPQ = vfc::only_qm::slerp(f_p_quat, f_q_quat, f_t);
    TQuaternion<ValueType>  slerpAB = vfc::only_qm::slerp(f_a_quat, f_b_quat, f_t);

    return vfc::only_qm::slerp(slerpPQ, slerpAB, k);
}
#endif

template <class ValueType>
inline
vfc::TQuaternion<ValueType>    vfc::squad
(   const TQuaternion<ValueType>& f_p_quat,
    const TQuaternion<ValueType>& f_a_quat,
    const TQuaternion<ValueType>& f_b_quat,
    const TQuaternion<ValueType>& f_q_quat,
    const ValueType f_t)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value, "invalid arithmetic type used for squad(TQuaternion)");

    const ValueType k = typedTwo<ValueType>() * f_t * (typedOne<ValueType>()-f_t);

    TQuaternion<ValueType>  slerpPQ = vfc::slerp( f_p_quat, f_q_quat, f_t);
    TQuaternion<ValueType>  slerpAB = vfc::slerp( f_a_quat, f_b_quat, f_t);

    return vfc::slerp( slerpPQ, slerpAB, k);
}

//=============================================================================
//    vfc::operator*()
//-----------------------------------------------------------------------------
/// @author zvh2hi
/// @relatesalso TQuaternion
/// @par Requirements:
/// - vfc_quat_ops.hpp
//=============================================================================

template <class ValueType>
inline
vfc::TQuaternion<ValueType>        vfc::operator*    (const TQuaternion<ValueType>& f_op1, const TQuaternion<ValueType>& f_op2) // PRQA S 4222 # Technical debt L2 id=01be3775e3c7ae8c4711-2b9ce387747811e5
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TQuaternion, TQuaternion)");

    return  TQuaternion<ValueType>( f_op1.y()*f_op2.z() + f_op1.x()*f_op2.w() + f_op1.w()*f_op2.x() - f_op1.z()*f_op2.y() ,
                                    f_op1.z()*f_op2.x() + f_op1.y()*f_op2.w() + f_op1.w()*f_op2.y() - f_op1.x()*f_op2.z() ,
                                    f_op1.x()*f_op2.y() + f_op1.z()*f_op2.w() + f_op1.w()*f_op2.z() - f_op1.y()*f_op2.x() ,
                                    f_op1.w()*f_op2.w() - f_op1.x()*f_op2.x() - f_op1.y()*f_op2.y() - f_op1.z()*f_op2.z());

}

//=============================================================================
//    vfc::operator+()
//-----------------------------------------------------------------------------
/// @author zvh2hi
/// @relatesalso TQuaternion
/// @par Requirements:
/// - vfc_quat_ops.hpp
//=============================================================================

template <class ValueType>
inline
vfc::TQuaternion<ValueType>        vfc::operator+    (const TQuaternion<ValueType>& f_op1, const TQuaternion<ValueType>& f_op2) // PRQA S 4222 # Technical debt L2 id=01be517c6e52a67f4d05-56272778770cfb31
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator+(TQuaternion, TQuaternion)");

    return  TQuaternion<ValueType>  (   f_op1.x() + f_op2.x(),
                                        f_op1.y() + f_op2.y(),
                                        f_op1.z() + f_op2.z(),
                                        f_op1.w() + f_op2.w()
                                    );
}

//=============================================================================
//    vfc::operator-()
//-----------------------------------------------------------------------------
/// @author zvh2hi
/// @relatesalso TQuaternion
/// @par Requirements:
/// - vfc_quat_ops.hpp
//=============================================================================

template <class ValueType>
inline
vfc::TQuaternion<ValueType>        vfc::operator-    (const TQuaternion<ValueType>& f_op1, const TQuaternion<ValueType>& f_op2) // PRQA S 4222 # Technical debt L2 id=01be9e5de56adb124d4e-98f1830652e2ecd2
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TQuaternion, TQuaternion)");

    return  TQuaternion<ValueType>  (   f_op1.x() - f_op2.x(),
                                        f_op1.y() - f_op2.y(),
                                        f_op1.z() - f_op2.z(),
                                        f_op1.w() - f_op2.w()
                                    );
}

#endif //VFC_QUAT_OPS_INl_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_quat_ops.inl  $
//  Revision 1.7 2016/03/30 15:34:30MESZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - slerp returns NaN sometimes (mantis0005147)
//  Revision 1.6 2007/07/23 09:46:40MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
//  - moved documentation to header (mantis1744)
//  Revision 1.5 2007/03/29 15:33:23CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - replaced ::std with global namespace (mantis1534)
//  Revision 1.4 2007/01/23 15:09:49CET dkn2kor
//  - removed extra bracket (mantis1390)
//  Revision 1.3 2006/11/16 19:11:19IST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - replaced tabs with 4 spaces (mantis1294)
//  Revision 1.2 2006/10/13 10:00:25CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - changed header/footer template
//  - added documentation
//  Revision 1.1 2006/07/07 10:07:03CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/geo/geo.pj
//=============================================================================
