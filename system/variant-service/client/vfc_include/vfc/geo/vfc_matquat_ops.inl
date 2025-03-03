//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2006-2021 by Robert Bosch GmbH. All rights reserved.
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
///     $Source: vfc_matquat_ops.inl $
///     $Revision: 1.5 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2014/12/02 14:58:42MEZ $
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

#ifndef VFC_MATQUAT_OPS_INL_INCLUDED
#define VFC_MATQUAT_OPS_INL_INCLUDED

#include "vfc/core/vfc_types.hpp"           // needed for int32_t
#include "vfc/core/vfc_assert.hpp"          // needed for VFC_ASSERT(), VFC_REQUIRE()
#include "vfc/core/vfc_type_traits.hpp"     // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp"   // needed for VFC_STATIC_ASSERT()
#include "vfc/core/vfc_math.hpp"            // needed for isEqual(), sqrt(), isPositive()
#include "vfc/geo/vfc_mat3_ops.hpp"         // needed for trace()



template <class ValueType>
inline
vfc::TQuaternion<ValueType>  vfc::toQuaternion (const TMatrix3<ValueType>& f_mat3)
{
    static_assert(TIsValidFloating<ValueType>::value, "invalid arithmetic type used for toQuaternion(const TMatrix3&)");

    const   ValueType   oneT = typedOne<ValueType>();
    const   ValueType   twoT = typedTwo<ValueType>();

    VFC_REQUIRE ( isEqual(oneT, det(f_mat3), static_cast<ValueType>(0.0001)));

    const   ValueType   tracem = trace(f_mat3)+oneT;

    ValueType help1 {};
    ValueType help2 {};

    TQuaternion<ValueType> retq;

    if (isPositive(tracem))    //tracem is positive
    {
        help1= static_cast<ValueType>(sqrt(tracem));
        help2= oneT/(twoT*help1);

        retq.set(   (f_mat3(2,1)-f_mat3(1,2)) * help2,
                    (f_mat3(0,2)-f_mat3(2,0)) * help2,
                    (f_mat3(1,0)-f_mat3(0,1)) * help2,
                    help1/twoT);
    }
    else                //tracem is negative
    {
        int32_t    maxel = 0;

        // find max diagonal element
        if (f_mat3(1,1) > f_mat3(maxel,maxel))
        {
            maxel = 1;
        }
        if (f_mat3(2,2) > f_mat3(maxel,maxel))
        {
            maxel = 2;
        }

        switch (maxel)
        {
            //--------------------------------------------------------------------------------------
            case 1:
                help1 = static_cast<ValueType>(sqrt(f_mat3(1,1)-f_mat3(0,0)-f_mat3(2,2)+oneT));
                help2 = oneT/(twoT*help1);

                retq.set(   (f_mat3(0,1)+f_mat3(1,0))*help2,
                            help1/twoT,
                            (f_mat3(1,2)+f_mat3(2,1))*help2,
                            (f_mat3(0,2)-f_mat3(2,0))*help2);
                break;
            //--------------------------------------------------------------------------------------
            case 2:
                help1 = static_cast<ValueType>(sqrt(f_mat3(2,2)-f_mat3(0,0)-f_mat3(1,1)+oneT));    //2*z
                help2 = oneT/(twoT*help1);    // 1/(4*z)

                retq.set(   (f_mat3(0,2)+f_mat3(2,0))*help2,
                            (f_mat3(1,2)+f_mat3(2,1))*help2,
                            help1/twoT,
                            (f_mat3(1,0)-f_mat3(0,1))*help2);
                break;
            //--------------------------------------------------------------------------------------
            default: // will only be invoked for maxel = 0 (because maxel can only be 0, 1 or 2)
                help1 = static_cast<ValueType>(sqrt(f_mat3(0,0)-f_mat3(1,1)-f_mat3(2,2)+oneT));
                help2 = oneT/(twoT*help1);

                retq.set(   help1/twoT,
                            (f_mat3(0,1)+f_mat3(1,0))*help2,
                            (f_mat3(0,2)+f_mat3(2,0))*help2,
                            (f_mat3(2,1)-f_mat3(1,2))*help2);
                break;
        }
    }

    return retq;
}



template <class ValueType>
inline
vfc::TMatrix3<ValueType>     vfc::toMatrix3     (const TQuaternion<ValueType>& f_quat)
{
    static_assert(TIsValidFloating<ValueType>::value, "invalid arithmetic type used for toMatrix4(const TQuaternion&)");

    const   ValueType   twoT = typedTwo<ValueType>();

    VFC_REQUIRE2(   isEqual(typedOne<ValueType>(),length(f_quat)),
                    "quaternion has to be unit length");

    const ValueType qxx = f_quat.x()*f_quat.x();
    const ValueType qyy = f_quat.y()*f_quat.y();
    const ValueType qzz = f_quat.z()*f_quat.z();
    const ValueType qww = f_quat.w()*f_quat.w();

    const ValueType qxy = f_quat.x()*f_quat.y();
    const ValueType qxz = f_quat.x()*f_quat.z();

    const ValueType qyz = f_quat.y()*f_quat.z();

    const ValueType qwx = f_quat.w()*f_quat.x();
    const ValueType qwy = f_quat.w()*f_quat.y();
    const ValueType qwz = f_quat.w()*f_quat.z();

    return TMatrix3<ValueType>  (   qww+qxx-qyy-qzz,    twoT*(qxy-qwz),    twoT*(qxz+qwy),
                                    twoT*(qxy+qwz),    qww-qxx+qyy-qzz,    twoT*(qyz-qwx),
                                    twoT*(qxz-qwy),    twoT*(qyz+qwx),    qww-qxx-qyy+qzz );
}

template <class ValueType>
inline
vfc::TMatrix4<ValueType>     vfc::toMatrix4     (const TQuaternion<ValueType>& f_quat)
{
    static_assert(TIsValidFloating<ValueType>::value, "invalid arithmetic type used for toMatrix4(const TQuaternion&)");

    const ValueType zeroT  = typedZero<ValueType>();
    const ValueType oneT   = typedOne<ValueType>();

    TMatrix3<ValueType> mat3 = toMatrix3(f_quat);

    return TMatrix4<ValueType> (    mat3(0,0),  mat3(0,1),  mat3(0,2),  zeroT,
                                    mat3(1,0),  mat3(1,1),  mat3(1,2),  zeroT,
                                    mat3(2,0),  mat3(2,1),  mat3(2,2),  zeroT,
                                    zeroT,     zeroT,     zeroT,     oneT);
}

#endif //VFC_MATQUAT_OPS_INL_INCLUDED
