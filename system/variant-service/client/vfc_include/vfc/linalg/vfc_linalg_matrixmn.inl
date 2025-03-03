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
///     $Source: vfc_linalg_matrixmn.inl $
///     $Revision: 1.4 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2014/08/18 16:24:16MESZ $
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

#ifndef VFC_LINALG_MATRIXMN_INL_INCLUDED
#define VFC_LINALG_MATRIXMN_INL_INCLUDED

#include "vfc/core/vfc_math.hpp"
#include "vfc/linalg/vfc_linalg_algorithm2d.hpp"
#include "vfc/linalg/vfc_linalg_shapepromotion.hpp"
#include "vfc/core/vfc_assert.hpp"  // used for VFC_ASSERT(), VFC_REQUIRE(), VFC_ENSURE()
#include "vfc/core/vfc_types.hpp"   // used for vfc::int32_t
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT
#include "vfc/core/vfc_algorithm.hpp" //
#include <functional>

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::TMatrixMN(
    const TMatrixMN<ValueType, RowValue, ColValue>& f_param_r)
    : TMatrixBase<ValueType, TMatrixMN<ValueType, RowValue, ColValue>, TStaticRectangle<RowValue, ColValue> >()
    , m_data{f_param_r.m_data}
{
}


template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::TMatrixMN(
    ValueType f_value_r)
    : TMatrixBase<ValueType, TMatrixMN<ValueType, RowValue, ColValue>, TStaticRectangle<RowValue, ColValue> >()
    , m_data{f_value_r}
{
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::TMatrixMN(
    vfc::int32_t VFC_USE_VAR_ONLY_IN_ASSERTION(f_rows), vfc::int32_t VFC_USE_VAR_ONLY_IN_ASSERTION(f_cols),
        ValueType f_value_r)
    : TMatrixBase<ValueType, TMatrixMN<ValueType, RowValue, ColValue>, TStaticRectangle<RowValue, ColValue> >()
    , m_data{f_value_r}
{
    VFC_ASSERT( (NbRows == f_rows) && (NbColumns == f_cols) );
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
template<class OperatorType>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::TMatrixMN( // PRQA S 4054 # Technical debt L4 id=00c1db63a1b9323e41b4-930d64abe1742d34
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType,
        TStaticRectangle<RowValue, ColValue> >& f_param_r)
{
    operator=(f_param_r);
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::TMatrixMN(const vfc::TCArray2d<ValueType, RowValue, ColValue> &f_array)
    : TMatrixBase<ValueType, TMatrixMN<ValueType, RowValue, ColValue>, TStaticRectangle<RowValue, ColValue> >()
    , m_data{}
{
    for (vfc::uint32_t i{0}; i < RowValue; ++i)
    {
        const auto row = static_cast<size_type>(i);
        // copying from 2d array to contigious memory
        // qacpp-3705-R1: Providing memory management.
        vfc::contiguous_copy_n(f_array[row].begin(), m_data.begin() + (i * ColValue) , static_cast<vfc::uint32_t>(ColValue));// PRQA S 3705 # R1
    }
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::fromArray(const vfc::TCArray2d<ValueType, RowValue, ColValue>& f_array)
{
    return vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>(f_array);
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>&
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::operator=( // PRQA S 2074 # Technical debt L2 id=00c14ac740ff4b194c4d-aac5568b97c97293 // PRQA S 4073 # Technical debt L2 id=00c143e90b948f11413c-1de2ffe2b6b573f3
    const TMatrixMN<ValueType, RowValue, ColValue>& f_rhs_r)
{
    m_data = f_rhs_r.m_data;
    return *this;
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
template <class OperatorType>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>&
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::operator=( // PRQA S 2074 # Technical debt L2 id=00c166844480ed9a4ff5-aac5568b97c97293
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType,
        TStaticRectangle<RowValue, ColValue> >& f_rhs_r)
{
    intern::copy_matrix_fixed_mn<RowValue, ColValue>(f_rhs_r, *this);
    return *this;
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
void vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::assign(
    const vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>& f_rhs_r)
{
    m_data = f_rhs_r.m_data;
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
template <class OperatorType>
inline
void vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::assign(
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType,
        vfc::linalg::TStaticRectangle<RowValue, ColValue> >& f_rhs_r)
{
    TMatrixMN<ValueType, RowValue, ColValue> temp(f_rhs_r);
    intern::copy_matrix_fixed_mn<RowValue,ColValue>(temp, *this);
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
void vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::assign_to(
    TMatrixMN<ValueType, RowValue, ColValue>& f_rhs_r) const
{
    f_rhs_r.m_data = m_data;
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
template <class OperationFunctor>
inline
void vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::opassign(
    const vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>& f_rhs_r,
    const OperationFunctor& f_functor_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrixMN::opassign");
    TMatrixMN<ValueType, RowValue, ColValue> temp(f_rhs_r);
    intern::do_operation_matrix_fixed_mn<RowValue, ColValue>(*this, temp, *this,
        f_functor_r);
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
template <class OperatorType, class OperationFunctor>
inline
void vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::opassign(
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType,
        TStaticRectangle<RowValue, ColValue> >& f_rhs_r,
    const OperationFunctor& f_functor_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrixMN::opassign");
    TMatrixMN<ValueType, RowValue, ColValue> temp(f_rhs_r);
    intern::do_operation_matrix_fixed_mn<RowValue, ColValue>(*this, temp, *this,
        f_functor_r);
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
template <class OperationFunctor>
inline
void vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::unaryOpassign(
    const ValueType& f_rhs_r,
    const OperationFunctor& f_functor_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrixMN::unaryOpassign");
    intern::do_operation_matrix_fixed_mn<RowValue, ColValue>(*this,
        intern::TScalarWrapper<ValueType>(f_rhs_r), *this,
        f_functor_r);
}


template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
void vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::identity()
{
    intern::copy_matrix_fixed_mn<RowValue, ColValue>(
        intern::TIdentityFunctor<ValueType>(), *this);
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
void vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::zero()
{
    m_data.Fill(static_cast<ValueType>(0));
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
template<class InitType>
inline
void vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::set(InitType f_value)
{
    m_data.Fill(f_value);
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>&
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::operator+= (
    const TMatrixMN<ValueType, RowValue, ColValue>& f_rhs_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrixMN::operator+=");
    intern::do_operation_matrix_fixed_mn<RowValue, ColValue>(*this, f_rhs_r, *this,
        stlalias::plus<ValueType>());
    return *this;
}


template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
template<class OperatorType>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>&
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::operator+= (
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType,
        TStaticRectangle<RowValue, ColValue> >& f_rhs_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrixMN::operator+=");
    intern::do_operation_matrix_fixed_mn<RowValue, ColValue>(*this, f_rhs_r, *this,
        stlalias::plus<ValueType>());

    return *this;
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>&
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::operator-= (
    const TMatrixMN<ValueType, RowValue, ColValue>& f_rhs_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrixMN::operator-=");
    intern::do_operation_matrix_fixed_mn<RowValue, ColValue>(*this, f_rhs_r, *this,
        stlalias::minus<ValueType>());
    return *this;
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
template<class OperatorType>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>&
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::operator-= (
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType,
        TStaticRectangle<RowValue, ColValue> >& f_rhs_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrixMN::operator-=");
    intern::do_operation_matrix_fixed_mn<RowValue, ColValue>(*this, f_rhs_r, *this,
        stlalias::minus<ValueType>());
    return *this;
}


template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>&
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::operator*= (
    const ValueType& f_value_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrixMN::operator*=");
    intern::do_operation_matrix_fixed_mn<RowValue, ColValue>(*this,
        intern::TScalarWrapper<ValueType>(f_value_r), *this,
        stlalias::multiplies<ValueType>());
    return *this;
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>&
vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::operator/= (
    const ValueType& f_value_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrixMN::operator/=");
    VFC_REQUIRE( !vfc::isZero(f_value_r) );
    intern::do_operation_matrix_fixed_mn<RowValue, ColValue>(*this,
        intern::TScalarWrapper<ValueType>(f_value_r), *this,
        stlalias::divides<ValueType>());
    return *this;
}

template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
void vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::swapRows(vfc::int32_t f_rowIdx1, vfc::int32_t f_rowIdx2)
{
    VFC_REQUIRE(f_rowIdx1 >= 0 && f_rowIdx1 < NbRows);
    VFC_REQUIRE(f_rowIdx2 >= 0 && f_rowIdx2 < NbRows);
    if(f_rowIdx1 != f_rowIdx2)
    {
        for (vfc::int32_t colIdx = 0; colIdx < NbColumns; colIdx++)
        {
            vfc::swap(operator()(f_rowIdx1, colIdx), operator()(f_rowIdx2, colIdx));
        }
    }
}

#endif //VFC_LINALG_MATRIXMN_INL_INCLUDED
