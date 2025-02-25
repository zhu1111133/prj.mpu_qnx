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
///     $Source: vfc_linalg_matrix33_ops.inl $
///     $Revision: 1.1 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (jat2hi) $
///     $Date: 2007/05/09 10:21:21MESZ $
///     $Locker:  $
///     $Name: 0032 RC1 Hello KW07  $
///     $State: In_Development $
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

#ifndef VFC_LINALG_MATRIX33_OPS_INL_INCLUDED
#define VFC_LINALG_MATRIX33_OPS_INL_INCLUDED

#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp"   // used for VFC_STATIC_ASSERT()
#include "vfc/core/vfc_math.hpp"            // used for isZero()
#include "vfc/core/vfc_assert.hpp"   // used for VFC_ASSERT2()

template <class ValueType>
inline
ValueType    vfc::linalg::det    (const TMatrix33<ValueType>& f_mat) // PRQA S 2755 # Technical debt L6 id=01bdc6b1a2ad1bbc40d4-8c8bec8f324ccd0b
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for det(TMatrix33)");
    return      (    f_mat(2,0) * ( f_mat(0,1)*f_mat(1,2)-f_mat(1,1)*f_mat(0,2)) )
            -   (    f_mat(2,1) * ( f_mat(0,0)*f_mat(1,2)-f_mat(1,0)*f_mat(0,2)) )
            +   (    f_mat(2,2) * ( f_mat(0,0)*f_mat(1,1)-f_mat(1,0)*f_mat(0,1)) );
}

template <class ValueType>
inline
ValueType    vfc::linalg::trace    (const TMatrix33<ValueType>& f_mat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for trace(TMatrix33)");
    return    ( f_mat(0,0) + f_mat(1,1) + f_mat(2,2) );
}

template <class ValueType>
inline
vfc::linalg::TMatrix33<ValueType>    vfc::linalg::inverse (const TMatrix33<ValueType>& f_mat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for inverse(TMatrix33)");
    // only support inverse for floating types
    VFC_STATIC_ASSERT(vfc::TIsFloating<ValueType>::value);

    const    ValueType   d    = det(f_mat);

    VFC_REQUIRE2(!isZero(d),"TMatrix33<ValueType> is singular");

    const    ValueType    oneOverDet = static_cast<ValueType>(1)/d;

    return TMatrix33<ValueType> (   oneOverDet * ( f_mat(1,1)*f_mat(2,2) - f_mat(2,1)*f_mat(1,2) ),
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


template <class ValueType, typename AnglePrec>
void vfc::linalg::fromXAxisRotation (TMatrix33<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleX)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for fromXAxisRotation");
    static_assert(TIsValidFloatingForFunction<AnglePrec>::value, "invalid arithmetic type used for fromXAxisRotation");

    ValueType    cx = static_cast<ValueType>(vfc::cos(f_angleX));
    ValueType    sx = static_cast<ValueType>(vfc::sin(f_angleX));

    f_mat.set(static_cast<ValueType>(1),
            static_cast<ValueType>(0),
            static_cast<ValueType>(0),
            static_cast<ValueType>(0),
            static_cast<ValueType>(cx),
            static_cast<ValueType>(-sx),
            static_cast<ValueType>(0),
            static_cast<ValueType>(sx),
            static_cast<ValueType>(cx));
}


template <class ValueType, typename AnglePrec>
void    vfc::linalg::fromYAxisRotation    (TMatrix33<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleY)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for fromYAxisRotation");
    static_assert(TIsValidFloatingForFunction<AnglePrec>::value, "invalid arithmetic type used for fromYAxisRotation");

    ValueType    cy = static_cast<ValueType>(vfc::cos(f_angleY));
    ValueType    sy = static_cast<ValueType>(vfc::sin(f_angleY));

    f_mat.set(static_cast<ValueType>(cy),
            static_cast<ValueType>(0),
            static_cast<ValueType>(sy),
            static_cast<ValueType>(0),
            static_cast<ValueType>(1),
            static_cast<ValueType>(0),
            static_cast<ValueType>(-sy),
            static_cast<ValueType>(0),
            static_cast<ValueType>(cy));
}

template <class ValueType, typename AnglePrec>
void    vfc::linalg::fromZAxisRotation    (TMatrix33<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleZ)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for fromZAxisRotation");
    static_assert(TIsValidFloatingForFunction<AnglePrec>::value, "invalid arithmetic type used for fromZAxisRotation");

    ValueType    cz = static_cast<ValueType>(vfc::cos(f_angleZ));
    ValueType    sz = static_cast<ValueType>(vfc::sin(f_angleZ));

    f_mat.set( static_cast<ValueType>(cz),
            static_cast<ValueType>(-sz),
            static_cast<ValueType>(0),
            static_cast<ValueType>(sz),
            static_cast<ValueType>(cz),
            static_cast<ValueType>(0),
            static_cast<ValueType>(0),
            static_cast<ValueType>(0),
            static_cast<ValueType>(1));
}

template <class ValueType, typename AnglePrec>
void    vfc::linalg::fromZYXAxisRotation    (TMatrix33<ValueType>& f_mat,
                                             const TRadian<AnglePrec>& f_angleX,
                                             const TRadian<AnglePrec>& f_angleY,
                                             const TRadian<AnglePrec>& f_angleZ)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for fromZYXAxisRotation");
    static_assert(TIsValidFloatingForFunction<AnglePrec>::value, "invalid arithmetic type used for fromZYXAxisRotation");

    // choose higher precision for computing when angles are given in higher precision
    using Calc_t = typename TIf<(false==vfc::TIsFloating<ValueType>::value) || (sizeof(AnglePrec)>sizeof(ValueType)), AnglePrec, ValueType>::type;

    Calc_t cx = static_cast<Calc_t>(vfc::cos(f_angleX));
    Calc_t sx = static_cast<Calc_t>(vfc::sin(f_angleX));

    Calc_t cy = static_cast<Calc_t>(vfc::cos(f_angleY));
    Calc_t sy = static_cast<Calc_t>(vfc::sin(f_angleY));

    Calc_t cz = static_cast<Calc_t>(vfc::cos(f_angleZ));
    Calc_t sz = static_cast<Calc_t>(vfc::sin(f_angleZ));

    f_mat.set(static_cast<ValueType>(cy * cz),
            static_cast<ValueType>(sx * sy * cz - cx * sz),
            static_cast<ValueType>(cx * sy * cz + sx * sz),
            static_cast<ValueType>(cy * sz),
            static_cast<ValueType>(sx * sy * sz + cx * cz),
            static_cast<ValueType>(cx * sy * sz - sx * cz),
            static_cast<ValueType>(- sy),
            static_cast<ValueType>(sx * cy),
            static_cast<ValueType>(cx * cy));
}

#ifdef VFC_ENABLE_QM_MATH
template <class ValueType, typename AnglePrec>
void vfc::linalg::only_qm::fromXAxisRotation(TMatrix33<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleX)
{
    ValueType    cx = static_cast<ValueType>(vfc::only_qm::cos(f_angleX)); // PRQA S 3016 # Technical debt L2 id=00c13d359477f75d4382-536722aafbbb03b7
    ValueType    sx = static_cast<ValueType>(vfc::only_qm::sin(f_angleX)); // PRQA S 3016 # Technical debt L2 id=00c17416a845be724430-25298ab6c6dd551d

    f_mat.set(static_cast<ValueType>(1),
        static_cast<ValueType>(0),
        static_cast<ValueType>(0),
        static_cast<ValueType>(0),
        static_cast<ValueType>(cx),
        static_cast<ValueType>(-sx),
        static_cast<ValueType>(0),
        static_cast<ValueType>(sx),
        static_cast<ValueType>(cx));
}


template <class ValueType, typename AnglePrec>
void    vfc::linalg::only_qm::fromYAxisRotation(TMatrix33<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleY)
{
    using namespace vfc::only_qm; // PRQA S 2520 # Technical debt L2 id=00c1d5a063ffa57b4e3a-6c12fe11c8c84f8e

    ValueType    cy = static_cast<ValueType>(vfc::only_qm::cos(f_angleY)); // PRQA S 3016 # Technical debt L2 id=00c152f38c8b4f5a4515-686bf885d7698edc
    ValueType    sy = static_cast<ValueType>(vfc::only_qm::sin(f_angleY)); // PRQA S 3016 # Technical debt L2 id=00c10fa2dcbc96ea43d4-ef219cff4664705c

    f_mat.set(static_cast<ValueType>(cy),
        static_cast<ValueType>(0),
        static_cast<ValueType>(sy),
        static_cast<ValueType>(0),
        static_cast<ValueType>(1),
        static_cast<ValueType>(0),
        static_cast<ValueType>(-sy),
        static_cast<ValueType>(0),
        static_cast<ValueType>(cy));
}

template <class ValueType, typename AnglePrec>
void    vfc::linalg::only_qm::fromZAxisRotation(TMatrix33<ValueType>& f_mat, const TRadian<AnglePrec>& f_angleZ)
{
    ValueType    cz = static_cast<ValueType>(vfc::only_qm::cos(f_angleZ)); // PRQA S 3016 # Technical debt L2 id=00c11480639991ea46c6-2589a688016ccd4a
    ValueType    sz = static_cast<ValueType>(vfc::only_qm::sin(f_angleZ)); // PRQA S 3016 # Technical debt L2 id=00c108e89538d8834af6-f4cb66d8f62e0972

    f_mat.set(static_cast<ValueType>(cz),
        static_cast<ValueType>(-sz),
        static_cast<ValueType>(0),
        static_cast<ValueType>(sz),
        static_cast<ValueType>(cz),
        static_cast<ValueType>(0),
        static_cast<ValueType>(0),
        static_cast<ValueType>(0),
        static_cast<ValueType>(1));
}

template <class ValueType, typename AnglePrec>
void    vfc::linalg::only_qm::fromZYXAxisRotation(TMatrix33<ValueType>& f_mat,
    const TRadian<AnglePrec>& f_angleX,
    const TRadian<AnglePrec>& f_angleY,
    const TRadian<AnglePrec>& f_angleZ)
{
    // choose higher precision for computing when angles are given in higher precision
    using Calc_t = typename TIf<(false == vfc::TIsFloating<ValueType>::value) || (sizeof(AnglePrec)>sizeof(ValueType)), AnglePrec, ValueType>::type;

    Calc_t cx = static_cast<Calc_t>(vfc::only_qm::cos(f_angleX));
    Calc_t sx = static_cast<Calc_t>(vfc::only_qm::sin(f_angleX));

    Calc_t cy = static_cast<Calc_t>(vfc::only_qm::cos(f_angleY));
    Calc_t sy = static_cast<Calc_t>(vfc::only_qm::sin(f_angleY));

    Calc_t cz = static_cast<Calc_t>(vfc::only_qm::cos(f_angleZ));
    Calc_t sz = static_cast<Calc_t>(vfc::only_qm::sin(f_angleZ));

    f_mat.set(static_cast<ValueType>(cy * cz), // PRQA S 3016 # Technical debt L2 id=00c184f5385591184ae4-12d9bb7d92b667b8
        static_cast<ValueType>(sx * sy * cz - cx * sz), // PRQA S 3016 # Technical debt L2 id=00c15f2330311e384743-32435ada1d55c006
        static_cast<ValueType>(cx * sy * cz + sx * sz), // PRQA S 3016 # Technical debt L2 id=00c112c1f53434224a97-ee8158d771a40cc7
        static_cast<ValueType>(cy * sz), // PRQA S 3016 # Technical debt L2 id=00c142054c95a0d54fa5-4a03be8dc34e9f6b
        static_cast<ValueType>(sx * sy * sz + cx * cz), // PRQA S 3016 # Technical debt L2 id=00c19233a3dd6c134209-fc3a3b83802fe8af
        static_cast<ValueType>(cx * sy * sz - sx * cz), // PRQA S 3016 # Technical debt L2 id=00c1cd5ceb63d4ac4b79-feaa75a2465e1791
        static_cast<ValueType>(-sy), // PRQA S 3016 # Technical debt L2 id=00c12433de141560472d-dc27ea6cc62134a6
        static_cast<ValueType>(sx * cy), // PRQA S 3016 # Technical debt L2 id=00c1247319c969034f99-e145142264069db9
        static_cast<ValueType>(cx * cy)); // PRQA S 3016 # Technical debt L2 id=00c1a643205bcfdc40ce-87eeddfa8c0287ef
}
#endif

#endif //VFC_LINALG_MATRIX33_OPS_INL_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_matrix33_ops.inl  $
//  Revision 1.1 2007/05/09 10:21:21MESZ Jaeger Thomas (CC-DA/ENV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================
