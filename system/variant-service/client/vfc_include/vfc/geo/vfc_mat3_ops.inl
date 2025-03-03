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
*     $Source: vfc_mat3_ops.inl $
*     $Revision: 1.7 $
*     $Author: Muehlmann Karsten (CC/EYN2) (muk2lr) $
*     $Date: 2007/03/16 11:35:07MEZ $
*     $Locker:  $
*     $Name: 0032 RC1 Hello KW07  $
*     $State: In_Development $
*/
/*******************************************************************/

#ifndef VFC_MAT3_OPS_INL_INCLUDED
#define VFC_MAT3_OPS_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

template <class ValueType>
inline
ValueType    vfc::det    (const TMatrix3<ValueType>& f_mat) // PRQA S 2755 # Technical debt L6 id=01be6a9779676448487d-f8e9fbc86b03bf4f
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for det(TMatrix3)");
    return      (    f_mat(2,0) * ( f_mat(0,1)*f_mat(1,2)-f_mat(1,1)*f_mat(0,2)) )
            -   (    f_mat(2,1) * ( f_mat(0,0)*f_mat(1,2)-f_mat(1,0)*f_mat(0,2)) )
            +   (    f_mat(2,2) * ( f_mat(0,0)*f_mat(1,1)-f_mat(1,0)*f_mat(0,1)) );
}

template <class ValueType>
inline
ValueType    vfc::trace    (const TMatrix3<ValueType>& f_mat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for trace(TMatrix3)");
    return    ( f_mat(0,0) + f_mat(1,1) + f_mat(2,2) );
}

template <class ValueType>
inline
vfc::TMatrix3<ValueType>    vfc::inverse (const TMatrix3<ValueType>& f_mat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for inverse(TMatrix3)");
    // only support inverse for floating types
    VFC_STATIC_ASSERT(vfc::TIsFloating<ValueType>::value);

    const    ValueType   d    = det(f_mat);

    VFC_REQUIRE2(!isZero(d), "TMatrix3<ValueType> is singular");

    const    ValueType    oneOverDet = static_cast<ValueType>(1)/d;

    return TMatrix3<ValueType>  (   oneOverDet * ( f_mat(1,1)*f_mat(2,2) - f_mat(2,1)*f_mat(1,2) ),
                                    oneOverDet * ( f_mat(2,1)*f_mat(0,2) - f_mat(2,2)*f_mat(0,1) ),
                                    oneOverDet * ( f_mat(0,1)*f_mat(1,2) - f_mat(1,1)*f_mat(0,2) ),
                                    oneOverDet * ( f_mat(2,0)*f_mat(1,2) - f_mat(1,0)*f_mat(2,2) ),
                                    oneOverDet * ( f_mat(0,0)*f_mat(2,2) - f_mat(2,0)*f_mat(0,2) ),
                                    oneOverDet * ( f_mat(1,0)*f_mat(0,2) - f_mat(0,0)*f_mat(1,2) ),
                                    oneOverDet * ( f_mat(1,0)*f_mat(2,1) - f_mat(2,0)*f_mat(1,1) ),
                                    oneOverDet * ( f_mat(2,0)*f_mat(0,1) - f_mat(0,0)*f_mat(2,1) ),
                                    oneOverDet * ( f_mat(0,0)*f_mat(1,1) - f_mat(1,0)*f_mat(0,1) )
                                );
}

template <class ValueType>
inline
vfc::TMatrix3<ValueType>    vfc::transpose (const TMatrix3<ValueType>& f_mat)
{
    return TMatrix3<ValueType>  (   f_mat(0,0), f_mat(1,0), f_mat(2,0),
                                    f_mat(0,1), f_mat(1,1), f_mat(2,1),
                                    f_mat(0,2), f_mat(1,2), f_mat(2,2)    );

}

template <class ValueType>
inline
void    vfc::identity (TMatrix3<ValueType>& f_mat)
{
    f_mat.set   (   static_cast<ValueType>(1), static_cast<ValueType>(0), static_cast<ValueType>(0),
                    static_cast<ValueType>(0), static_cast<ValueType>(1), static_cast<ValueType>(0),
                    static_cast<ValueType>(0), static_cast<ValueType>(0), static_cast<ValueType>(1)
                );
}

template <class ValueType>
inline
vfc::TMatrix3<ValueType>        vfc::operator-    (const TMatrix3<ValueType>& f_mat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TMatrix3)");
    return TMatrix3<ValueType>  (   -f_mat(0,0), -f_mat(0,1), -f_mat(0,2),
                                    -f_mat(1,0), -f_mat(1,1), -f_mat(1,2),
                                    -f_mat(2,0), -f_mat(2,1), -f_mat(2,2)    );
}

// binary

template <class ValueType>
inline
vfc::TMatrix3<ValueType>        vfc::operator*    (const TMatrix3<ValueType>& f_op1, const TMatrix3<ValueType>& f_op2) // PRQA S 4222 # Technical debt L2 id=01be87ddf68ab74c4095-c473ba7d798edbc5 // PRQA S 2755 # Technical debt L6 id=01be5f29289f119c4c82-69c86907be5ac771
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TMatrix3,TMatrix3)");
    return TMatrix3<ValueType>  (   f_op1(0,0)*f_op2(0,0) + f_op1(0,1)*f_op2(1,0) + f_op1(0,2)*f_op2(2,0),
                                    f_op1(0,0)*f_op2(0,1) + f_op1(0,1)*f_op2(1,1) + f_op1(0,2)*f_op2(2,1),
                                    f_op1(0,0)*f_op2(0,2) + f_op1(0,1)*f_op2(1,2) + f_op1(0,2)*f_op2(2,2),

                                    f_op1(1,0)*f_op2(0,0) + f_op1(1,1)*f_op2(1,0) + f_op1(1,2)*f_op2(2,0),
                                    f_op1(1,0)*f_op2(0,1) + f_op1(1,1)*f_op2(1,1) + f_op1(1,2)*f_op2(2,1),
                                    f_op1(1,0)*f_op2(0,2) + f_op1(1,1)*f_op2(1,2) + f_op1(1,2)*f_op2(2,2),

                                    f_op1(2,0)*f_op2(0,0) + f_op1(2,1)*f_op2(1,0) + f_op1(2,2)*f_op2(2,0),
                                    f_op1(2,0)*f_op2(0,1) + f_op1(2,1)*f_op2(1,1) + f_op1(2,2)*f_op2(2,1),
                                    f_op1(2,0)*f_op2(0,2) + f_op1(2,1)*f_op2(1,2) + f_op1(2,2)*f_op2(2,2));
}

template <class ValueType>
inline
vfc::TMatrix3<ValueType>        vfc::operator+    (const TMatrix3<ValueType>& f_op1, const TMatrix3<ValueType>& f_op2) // PRQA S 4222 # Technical debt L2 id=01be842e7bcb69a74962-0dee97f6f49c793c
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator+(TMatrix3,TMatrix3)");
    return TMatrix3<ValueType>  (   f_op1(0,0) + f_op2(0,0), f_op1(0,1) + f_op2(0,1), f_op1(0,2) + f_op2(0,2),
                                    f_op1(1,0) + f_op2(1,0), f_op1(1,1) + f_op2(1,1), f_op1(1,2) + f_op2(1,2),
                                    f_op1(2,0) + f_op2(2,0), f_op1(2,1) + f_op2(2,1), f_op1(2,2) + f_op2(2,2));
}

template <class ValueType>
inline
vfc::TMatrix3<ValueType>        vfc::operator-    (const TMatrix3<ValueType>& f_op1, const TMatrix3<ValueType>& f_op2) // PRQA S 4222 # Technical debt L2 id=01be44f75e9c54244bef-d5502a7425a1a8c4
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TMatrix3,TMatrix3)");
    return TMatrix3<ValueType>  (   f_op1(0,0) - f_op2(0,0), f_op1(0,1) - f_op2(0,1), f_op1(0,2) - f_op2(0,2),
                                    f_op1(1,0) - f_op2(1,0), f_op1(1,1) - f_op2(1,1), f_op1(1,2) - f_op2(1,2),
                                    f_op1(2,0) - f_op2(2,0), f_op1(2,1) - f_op2(2,1), f_op1(2,2) - f_op2(2,2));
}

template <class ValueType, typename AnglePrec>
void    vfc::fromXAxisRotation    (TMatrix3<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleX)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for fromXAxisRotation");
    // choose higher precision for computing when angles are given in higher precision
    using Calc_t = typename TIf<(sizeof(AnglePrec)>sizeof(ValueType)), AnglePrec, ValueType>::type;

    Calc_t    cx = static_cast<Calc_t>(vfc::cos(f_angleX)); // PRQA S 3016 # Technical debt L2 id=00c1dfeebb64cb614e34-aed5ea7fcaafecf6
    Calc_t    sx = static_cast<Calc_t>(vfc::sin(f_angleX)); // PRQA S 3016 # Technical debt L2 id=00c15da675a38f2a4c12-c444fc72c5106be6

    f_mat.set(static_cast<ValueType>(1),static_cast<ValueType>(0),static_cast<ValueType>(0),
              static_cast<ValueType>(0), cx, -sx,
              static_cast<ValueType>(0), sx, cx);
}


template <class ValueType, typename AnglePrec>
void    vfc::fromYAxisRotation    (TMatrix3<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleY)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for fromYAxisRotation");
    // choose higher precision for computing when angles are given in higher precision
    using Calc_t = typename TIf<(sizeof(AnglePrec)>sizeof(ValueType)), AnglePrec, ValueType>::type;

    Calc_t    cy = static_cast<Calc_t>(vfc::cos(f_angleY)); // PRQA S 3016 # Technical debt L2 id=00c1a808e6932a654ca9-6621cebb8899532b
    Calc_t    sy = static_cast<Calc_t>(vfc::sin(f_angleY)); // PRQA S 3016 # Technical debt L2 id=00c1cc09c219530141b6-6d3c34e2aba8116e

    f_mat.set(cy, static_cast<ValueType>(0), sy,
              static_cast<ValueType>(0), static_cast<ValueType>(1), static_cast<ValueType>(0),
              -sy, static_cast<ValueType>(0), cy);
}

template <class ValueType, typename AnglePrec>
void    vfc::fromZAxisRotation    (TMatrix3<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleZ)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for fromZAxisRotation");
    // choose higher precision for computing when angles are given in higher precision
    using Calc_t = typename TIf<(sizeof(AnglePrec)>sizeof(ValueType)), AnglePrec, ValueType>::type;

    Calc_t    cz = static_cast<Calc_t>(vfc::cos(f_angleZ)); // PRQA S 3016 # Technical debt L2 id=00c1759d3e26ba1546b6-f02bf8a09f8332be
    Calc_t    sz = static_cast<Calc_t>(vfc::sin(f_angleZ)); // PRQA S 3016 # Technical debt L2 id=00c1dc51527abb6048e0-bfd6e639217c57cf

    f_mat.set( cz,-sz, static_cast<ValueType>(0),
               sz, cz, static_cast<ValueType>(0),
               static_cast<ValueType>(0), static_cast<ValueType>(0), static_cast<ValueType>(1));
}

template <class ValueType, typename AnglePrec,
    AnglePrec(cos_func)(const vfc::TRadian<AnglePrec>&), AnglePrec(sin_func)(const vfc::TRadian<AnglePrec>&)>
void    vfc::fromZYXAxisRotation(TMatrix3<ValueType>&       f_mat,
                                 const TRadian<AnglePrec>&  f_angleX,
                                 const TRadian<AnglePrec>&  f_angleY,
                                 const TRadian<AnglePrec>&  f_angleZ)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for fromZYXAxisRotation");
    // choose higher precision for computing when angles are given in higher precision
    using Calc_t = typename TIf<(false==vfc::TIsFloating<ValueType>::value) || (sizeof(AnglePrec)>sizeof(ValueType)), AnglePrec, ValueType>::type;

    Calc_t  cx = static_cast<Calc_t>(cos_func(f_angleX));
    Calc_t  sx = static_cast<Calc_t>(sin_func(f_angleX));

    Calc_t  cy = static_cast<Calc_t>(cos_func(f_angleY));
    Calc_t  sy = static_cast<Calc_t>(sin_func(f_angleY));

    Calc_t  cz = static_cast<Calc_t>(cos_func(f_angleZ));
    Calc_t  sz = static_cast<Calc_t>(sin_func(f_angleZ));

    Calc_t  m00 = cy * cz;
    Calc_t  m01 = sx * sy * cz - cx * sz;
    Calc_t  m02 = cx * sy * cz + sx * sz;
    Calc_t  m10 = cy * sz;
    Calc_t  m11 = sx * sy * sz + cx * cz;
    Calc_t  m12 = cx * sy * sz - sx * cz;
    Calc_t  m20 = - sy;
    Calc_t  m21 = sx * cy;
    Calc_t  m22 = cx * cy;

    // cast results to target type
    f_mat.set(static_cast<ValueType>(m00), // PRQA S 3016 # Technical debt L2 id=01be2ad1a8e795f04958-9c7a9fb6fd265fb6
              static_cast<ValueType>(m01), // PRQA S 3016 # Technical debt L2 id=01be4e6e0f860acb4378-ba2f2582ca3bb9d1
              static_cast<ValueType>(m02), // PRQA S 3016 # Technical debt L2 id=01bead4a5f1c72d24605-4d3ee7ed4c68978a
              static_cast<ValueType>(m10), // PRQA S 3016 # Technical debt L2 id=01be2dacbb33715d4039-3deff9ba9834eb61
              static_cast<ValueType>(m11), // PRQA S 3016 # Technical debt L2 id=01be10fb59f2ac174eff-a640cab3970001b8
              static_cast<ValueType>(m12), // PRQA S 3016 # Technical debt L2 id=01be88e9b8f885ca495f-0019182f8043aa44
              static_cast<ValueType>(m20), // PRQA S 3016 # Technical debt L2 id=01be98a2edc6e4c5486b-34105e82aa39ea6e
              static_cast<ValueType>(m21), // PRQA S 3016 # Technical debt L2 id=01be4481fc8a591b4c6a-de76ea570b3952dc
              static_cast<ValueType>(m22)); // PRQA S 3016 # Technical debt L2 id=01bea0a82846947c4474-4608e4046f7d099b
}

template <class ValueType, typename AnglePrec>
void    vfc::fromZYXAxisRotation(TMatrix3<ValueType>&       f_mat,
                                 const TRadian<AnglePrec>&  f_angleX,
                                 const TRadian<AnglePrec>&  f_angleY,
                                 const TRadian<AnglePrec>&  f_angleZ)
{
    return vfc::fromZYXAxisRotation<ValueType, AnglePrec, &vfc::cos, &vfc::sin>(f_mat, f_angleX, f_angleY, f_angleZ);
}

#ifdef VFC_ENABLE_QM_MATH
template <class ValueType, typename AnglePrec>
void    vfc::only_qm::fromXAxisRotation(TMatrix3<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleX)
{
    //choose higher precision for computing when angles are given in higher precision
    using Calc_t = typename TIf<(sizeof(AnglePrec) > sizeof(ValueType)), AnglePrec, ValueType>::type;

    Calc_t    cx = static_cast<Calc_t>(vfc::only_qm::cos(f_angleX));
    Calc_t    sx = static_cast<Calc_t>(vfc::only_qm::sin(f_angleX));

    f_mat.set(static_cast<ValueType>(1), static_cast<ValueType>(0), static_cast<ValueType>(0),
        static_cast<ValueType>(0), cx, -sx,
        static_cast<ValueType>(0), sx, cx);
}

template <class ValueType, typename AnglePrec>
void    vfc::only_qm::fromYAxisRotation(TMatrix3<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleY)
{
    // choose higher precision for computing when angles are given in higher precision
    using Calc_t = typename TIf<(sizeof(AnglePrec)>sizeof(ValueType)), AnglePrec, ValueType>::type;

    Calc_t    cy = static_cast<Calc_t>(vfc::only_qm::cos(f_angleY));
    Calc_t    sy = static_cast<Calc_t>(vfc::only_qm::sin(f_angleY));

    f_mat.set(cy, static_cast<ValueType>(0), sy,
        static_cast<ValueType>(0), static_cast<ValueType>(1), static_cast<ValueType>(0),
        -sy, static_cast<ValueType>(0), cy);
}

template <class ValueType, typename AnglePrec>
void    vfc::only_qm::fromZAxisRotation(TMatrix3<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleZ)
{
    // choose higher precision for computing when angles are given in higher precision
    using Calc_t = typename TIf<(sizeof(AnglePrec)>sizeof(ValueType)), AnglePrec, ValueType>::type;

    Calc_t    cz = static_cast<Calc_t>(vfc::only_qm::cos(f_angleZ));
    Calc_t    sz = static_cast<Calc_t>(vfc::only_qm::sin(f_angleZ));

    f_mat.set(cz, -sz, static_cast<ValueType>(0),
        sz, cz, static_cast<ValueType>(0),
        static_cast<ValueType>(0), static_cast<ValueType>(0), static_cast<ValueType>(1));
}

template <class ValueType, typename AnglePrec>
void    vfc::only_qm::fromZYXAxisRotation(TMatrix3<ValueType>&       f_mat,
                                          const TRadian<AnglePrec>&  f_angleX,
                                          const TRadian<AnglePrec>&  f_angleY,
                                          const TRadian<AnglePrec>&  f_angleZ)
{
    return vfc::fromZYXAxisRotation<ValueType, AnglePrec, &vfc::only_qm::cos, &vfc::only_qm::sin>
        (f_mat, f_angleX, f_angleY, f_angleZ);
}
#endif

#endif //VFC_MAT3_OPS_INL_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_mat3_ops.inl  $
Revision 1.7 2007/03/16 11:35:07MEZ Muehlmann Karsten (CC/EYN2) (muk2lr)
replaced exception by precondition (mantis1420)
Revision 1.6 2006/11/16 14:41:15CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.5 2006/07/07 15:23:27CEST Muehlmann Karsten (AE-DA/ESA3) (muk2lr)
allow inverse only for floating point types (mantis1110)
Revision 1.4 2006/02/14 09:06:10CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed function names
Revision 1.3 2005/12/19 15:34:41CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed rotation functions
Revision 1.2 2005/12/15 10:17:52CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-added generation of rotation matrices
Revision 1.1 2005/12/15 10:03:44CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
Initial revision
********************************************************************/




