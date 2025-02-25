//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2006 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname: vfc/geo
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
//        Name: zvh2hi
//  Department: CR/AEM
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_conics_util.inl $
///     $Revision: 1.14 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2015/11/06 10:07:37MEZ $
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

#ifndef VFC_CONICS_UTIL_INL_INCLUDED
#define VFC_CONICS_UTIL_INL_INCLUDED

#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

template <class ValueType, vfc::TRadian<ValueType>(atan2_func)(const ValueType&, const ValueType&)>
inline
bool vfc::calcEllipseFromGeneralConic
(
    const ValueType& coeffA, const ValueType& coeffB, const ValueType& coeffC, const ValueType& coeffD, const ValueType& coeffE, const ValueType& coeffF,
    ValueType& xc, ValueType& yc,
    ValueType& a,
    ValueType& b,
    TRadian<ValueType>& theta
)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value, "invalid arithmetic type used for calcEllipseFromGeneralConic");
    const ValueType LOne  = static_cast<ValueType>(1.0F);
    const ValueType LTwo  = static_cast<ValueType>(2.0F);
    const ValueType LFour = static_cast<ValueType>(4.0F);

    const ValueType coeffD2 =  coeffA*coeffC - coeffB*coeffB/LFour;

    if (notPositive(coeffD2))
    {
        return false;
    }

    ValueType det = coeffA*(coeffC*coeffF - coeffE*coeffE/LFour) - coeffB*(coeffB*coeffF- coeffD*coeffE/LTwo)/LFour + coeffD*(coeffB*coeffE/LTwo-coeffC*coeffD)/LFour;

    if (isZero(det))
    {
        return false;
    }

    // abs shall be used, as it is branchless. Better coverage, better optimisation.
    det = vfc::abs(det);

    xc = (coeffE*coeffB - LTwo*coeffC*coeffD)/(LFour*coeffD2);
    yc = (coeffD*coeffB - LTwo*coeffA*coeffE)/(LFour*coeffD2);

    const ValueType trace = coeffA + coeffC;
    const ValueType disc2 = trace*trace - LFour*coeffD2;

    const ValueType disc = vfc::sqrt(disc2);

    if (trace<=disc)
    {
        return false;
    }

    const ValueType cmaj = (trace+disc)*coeffD2/(LTwo*det);
    const ValueType cmin = (trace-disc)*coeffD2/(LTwo*det);

    // cmin<=0 <=> trace<=disc
    // cmaj<=0 <=> trace<=-disc
    // As disc>0 cmin<=0 implies cmaj<=0 so '|| !isPositive(cmaj)' is useless

    a = LOne / vfc::sqrt(cmin);
    b = LOne / vfc::sqrt(cmaj);

    //Find the angle that diagonalizes the upper 2x2 sub-matrix
    const ValueType den = coeffC - coeffA;

    // and return the negative of this angle
    theta  = static_cast<ValueType>(-0.5) * atan2_func(coeffB, den);

    return true;
}

template <class ValueType>
inline
bool vfc::calcEllipseFromGeneralConic
(
    const ValueType& coeffA, const ValueType& coeffB, const ValueType& coeffC, const ValueType& coeffD, const ValueType& coeffE, const ValueType& coeffF,
    ValueType& xc, ValueType& yc,
    ValueType& a,
    ValueType& b,
    TRadian<ValueType>& theta
)
{
    return vfc::calcEllipseFromGeneralConic<ValueType, &vfc::atan2>(coeffA, coeffB, coeffC, coeffD, coeffE, coeffF, xc, yc, a, b, theta);
}

template <class ValueType, ValueType(cos_func)(const vfc::TRadian<ValueType>&), ValueType(sin_func)(const vfc::TRadian<ValueType>&)>
inline
void vfc::calcGeneralConicFromEllipse
(
    const ValueType& xc, const ValueType& yc,
    const ValueType& a, const ValueType& b,
    const TRadian<ValueType>& theta,
    ValueType& coeffA, ValueType& coeffB, ValueType& coeffC, ValueType& coeffD, ValueType& coeffE, ValueType& coeffF
)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value, "invalid arithmetic type used for calcGeneralConicFromEllipse");
    const ValueType a2 = a*a;
    const ValueType b2 = b*b;

    const ValueType ct = static_cast<ValueType>(cos_func(-theta));
    const ValueType st = static_cast<ValueType>(sin_func(-theta));

    const ValueType c2 = ct*ct;
    const ValueType s2 = st*st;
    const ValueType cs = ct*st;

    coeffA = (a2*s2 + b2*c2);
    coeffB = (typedTwo<ValueType>()*(a2-b2)*cs);
    coeffC = (a2*c2 + b2*s2);
    coeffD = (-typedTwo<ValueType>()*(a2*s2 + b2*c2)*xc - typedTwo<ValueType>()*(a2-b2)*cs*yc);
    coeffE = (-typedTwo<ValueType>()*(a2-b2)*cs*xc - typedTwo<ValueType>()*(a2*c2 + b2*s2)*yc);
    coeffF = ((a2*s2 +b2*c2)*xc*xc + typedTwo<ValueType>()*(a2-b2)*cs*xc*yc + (a2*c2 + b2*s2)*yc*yc - a2*b2);
}

template <class ValueType>
inline
void vfc::calcGeneralConicFromEllipse
(
    const ValueType& xc, const ValueType& yc,
    const ValueType& a, const ValueType& b,
    const TRadian<ValueType>& theta,
    ValueType& coeffA, ValueType& coeffB, ValueType& coeffC, ValueType& coeffD, ValueType& coeffE, ValueType& coeffF
)
{
    vfc::calcGeneralConicFromEllipse<ValueType, &vfc::cos, &vfc::sin>(xc, yc, a, b, theta, coeffA, coeffB, coeffC, coeffD, coeffE, coeffF);
}

/*!    algorithm taken from a gamedev.net forum article
    from dave eberly (author of Geometric Tools for CG):

    The mathematical construction is based on finding the two extreme
    points of the ellipse given a direction vector D.
    If Q(x,y) = 0 is the quadratic equation that implicitly defines
    the ellipse, then gradient(Q)(x,y) = (dQ/dx, dQ/dy) is perpendicular
    to the ellipse at the point (x,y).
    You want to find the two ellipse points for which gradient(Q) is
    parallel to D. Define perp(x,y) = (y,-x). The parallel condition is
    equivalent to Dot(perp(D),gradient(Q)) = 0.
    This is a linear equation in x and y. The condition Q = 0 is a
    quadratic equation in x and y.
    Combining the two yields a quadratic equation in one variable,
    and from the geometry it must have two distinct real-valued
    solutions. Solve for these, and then replace in Q = 0 to solve for
    the other variables.

    In the case of D = (1,0) or (0,1) the solution
    simplifies as follows ;)
*/
template <class ValueType, ValueType(cos_func)(const vfc::TRadian<ValueType>&), ValueType(sin_func)(const vfc::TRadian<ValueType>&)>
inline
void vfc::calcAABBFromEllipse
(    const ValueType&           cx,
     const ValueType&           cy,
     const ValueType&           a,
     const ValueType&           b,
     const TRadian<ValueType>&  theta_rad,
     ValueType&                 minx,
     ValueType&                 miny,
     ValueType&                 maxx,
     ValueType&                 maxy
)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value, "invalid arithmetic type used for calcAABBFromEllipse");
    const ValueType c = static_cast<ValueType>(cos_func(theta_rad));
    const ValueType s = static_cast<ValueType>(sin_func(theta_rad));
    const ValueType c2 = c*c;
    const ValueType s2 = s*s;

    const ValueType a2 = a*a;
    const ValueType b2 = b*b;

    const ValueType coeffC = c2 * a2 + s2 * b2;
    const ValueType coeffA = s2 * a2 + c2 * b2;

    // it's always safe to calculate the square root here,
    // so we don't have to check

    const ValueType rx = vfc::sqrt(coeffC);
    const ValueType ry = vfc::sqrt(coeffA);

    minx = cx-rx;
    miny = cy-ry;
    maxx = cx+rx;
    maxy = cy+ry;
}

template <class ValueType>
inline
void vfc::calcAABBFromEllipse
(   const ValueType&           cx,
    const ValueType&           cy,
    const ValueType&           a,
    const ValueType&           b,
    const TRadian<ValueType>&  theta_rad,
    ValueType&                 minx,
    ValueType&                 miny,
    ValueType&                 maxx,
    ValueType&                 maxy
)
{
    vfc::calcAABBFromEllipse<ValueType, &vfc::cos, &vfc::sin>(cx, cy, a, b, theta_rad, minx, miny, maxx, maxy);
}

template <class ValueType>
inline
bool vfc::calcAABBFromGeneralConicEllipse
(
    const ValueType& coeffA, const ValueType& coeffB, const ValueType& coeffC, const ValueType& coeffD, const ValueType& coeffE, const ValueType& coeffF,
     ValueType&     minx, ValueType&  miny, ValueType& maxx, ValueType& maxy
)
{
    ValueType xc{};
    ValueType yc{};
    ValueType a{};
    ValueType b{};
    TRadian<ValueType> theta;
    if (!calcEllipseFromGeneralConic(coeffA,coeffB,coeffC,coeffD,coeffE,coeffF,xc,yc,a,b,theta))
    {
        return false;
    }
    calcAABBFromEllipse(xc,yc,a,b,theta,minx,miny,maxx,maxy);
    return true;
}

#ifdef VFC_ENABLE_QM_MATH
template <class ValueType>
inline
bool vfc::only_qm::calcEllipseFromGeneralConic
(
    const ValueType& coeffA, const ValueType& coeffB, const ValueType& coeffC, const ValueType& coeffD, const ValueType& coeffE, const ValueType& coeffF,
    ValueType& xc, ValueType& yc,
    ValueType& a,
    ValueType& b,
    TRadian<ValueType>& theta
)
{
    return vfc::calcEllipseFromGeneralConic<ValueType, &vfc::only_qm::atan2>(coeffA, coeffB, coeffC, coeffD, coeffE, coeffF, xc, yc, a, b, theta);
}

template <class ValueType>
inline
void vfc::only_qm::calcGeneralConicFromEllipse
(
    const ValueType& xc, const ValueType& yc,
    const ValueType& a, const ValueType& b,
    const TRadian<ValueType>& theta,
    ValueType& coeffA, ValueType& coeffB, ValueType& coeffC, ValueType& coeffD, ValueType& coeffE, ValueType& coeffF
)
{
    vfc::calcGeneralConicFromEllipse<ValueType, &vfc::only_qm::cos, &vfc::only_qm::sin>(xc, yc, a, b, theta, coeffA, coeffB, coeffC, coeffD, coeffE, coeffF);
}

template <class ValueType>
inline
void vfc::only_qm::calcAABBFromEllipse
(
    const ValueType&           cx,
    const ValueType&           cy,
    const ValueType&           a,
    const ValueType&           b,
    const TRadian<ValueType>&  theta_rad,
    ValueType&                 minx,
    ValueType&                 miny,
    ValueType&                 maxx,
    ValueType&                 maxy
)
{
    vfc::calcAABBFromEllipse<ValueType, &vfc::only_qm::cos, &vfc::only_qm::sin>(cx, cy, a, b, theta_rad, minx, miny, maxx, maxy);
}

template <class ValueType>
inline
bool vfc::only_qm::calcAABBFromGeneralConicEllipse
(
    const ValueType& coeffA, const ValueType& coeffB, const ValueType& coeffC, const ValueType& coeffD, const ValueType& coeffE, const ValueType& coeffF,
    ValueType&     minx, ValueType&  miny, ValueType& maxx, ValueType& maxy
)
{
    ValueType xc;
    ValueType yc;
    ValueType a;
    ValueType b;
    TRadian<ValueType> theta;
    if (!vfc::only_qm::calcEllipseFromGeneralConic(coeffA, coeffB, coeffC, coeffD, coeffE, coeffF, xc, yc, a, b, theta))
    {
        return false;
    }
    vfc::only_qm::calcAABBFromEllipse(xc, yc, a, b, theta, minx, miny, maxx, maxy);
    return true;
}
#endif
#endif //VFC_CONICS_UTIL_INL_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_conics_util.inl  $
//  Revision 1.14 2015/11/06 10:07:37MEZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  -  proposal for vfc_conics_util improvements (mantis0004859)
//  Revision 1.13 2007/03/29 15:30:28MESZ Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - replaced ::std with global namespace (mantis1534)
//  Revision 1.12 2006/11/16 14:41:07CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - replaced tabs with 4 spaces (mantis1294)
//  Revision 1.11 2006/02/14 09:43:30CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -changed generic code for avoiding compiler warnings
//  Revision 1.10 2006/02/14 09:32:46CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -added static_cast<>() for avoiding compiler warnings
//  Revision 1.9 2005/11/24 10:27:35CET Muehlmann Karsten (AE-DA/ESA3) * (MUK2LR)
//  more checks if ellipse parameters are requested from non-ellipse conic
//  Revision 1.8 2005/11/07 16:35:44CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -changed projectname to vfc/geo
//  Revision 1.7 2005/11/04 16:58:05CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -changed cosf(), sinf(), to cos(), sin()
//  -calculate AABB from General Conic in two steps ... (need more time for a better solution)
//  Revision 1.6 2005/11/04 15:52:01CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -changed remaining sqrtf() to sqrf()
//  Revision 1.5 2005/11/02 19:14:23CET Muehlmann Karsten (AE-DA/ESA3) * (MUK2LR)
//  non-float32 versions of sqrt and atan2
//  forgotten types added
//  Revision 1.4 2005/11/02 18:22:38CET Muehlmann Karsten (AE-DA/ESA3) * (MUK2LR)
//  corrected typo
//  Revision 1.2 2005/11/02 15:00:45CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -added ckecks for ellipse constraints
//=============================================================================
