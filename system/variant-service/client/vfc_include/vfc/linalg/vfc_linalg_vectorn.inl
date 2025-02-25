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
///     $Source: vfc_linalg_vectorn.inl $
///     $Revision: 1.3 $
///     $Author: Muehlmann Karsten (CC/EYN2) (MUK2LR) $
///     $Date: 2009/05/28 09:19:02MESZ $
///     $Locker:  $
///     $Name: 0032 RC1  $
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

#ifndef VFC_LINALG_VECTORN_INL_INCLUDED
#define VFC_LINALG_VECTORN_INL_INCLUDED

#include "vfc/linalg/vfc_linalg_algorithm1d.hpp"
#include "vfc/core/vfc_math.hpp"
#include "vfc/core/vfc_assert.hpp"  // used for VFC_ASSERT(), VFC_REQUIRE(), VFC_ENSURE()
#include "vfc/core/vfc_algorithm.hpp"
#include "vfc/core/vfc_types.hpp"   // used for vfc::int32_t
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT
#include <functional>

namespace vfc
{   //namespace vfc opened

    namespace linalg
    {   //namespace linalg opened

        /// Unrolls static vector for evaluation of the vector length
        template <class ValueType, class VectorType, vfc::int32_t RowValue>
        class TUnroll1DLength
        {
            public:
            /// Value Type
            using value_type = ValueType;
            /// Shape Type
            using shape_type = typename VectorType::shape_type;
            /// Size Type
            using size_type = vfc::int32_t;

            /// Evaluates the vector length
            inline
            static
            value_type eval(const VectorType& f_operand_r)
            {
                return f_operand_r[RowValue-1] *
                    f_operand_r[RowValue-1] +
                    TUnroll1DLength<ValueType, VectorType,
                        RowValue - 1>:: eval(f_operand_r);
            }

            /// no copy-assignment operator desired
            TUnroll1DLength& operator=(const TUnroll1DLength<ValueType, VectorType, RowValue>&) = delete;

            /// no copy-c'tor desired
            TUnroll1DLength(const TUnroll1DLength<ValueType, VectorType, RowValue>&) = delete;

            ~TUnroll1DLength() = default;
        };

        /// TUnroll1DLength specialization
        template <class ValueType, class VectorType>
        class TUnroll1DLength<ValueType, VectorType, 1>
        {
        public:
            /// Value Type
            using value_type = ValueType;
            /// Shape Type
            using shape_type = typename VectorType::shape_type;
            /// Size Type
            using size_type = vfc::int32_t;

            inline
            static value_type eval(const VectorType& f_operand_r)
            {
                return f_operand_r[0] * f_operand_r[0];
            }
        };

    }   //namespace linalg closed

}   //namespace vfc closed

template <class ValueType, vfc::int32_t RowValue>
inline
vfc::linalg::TVectorN<ValueType, RowValue>::TVectorN(size_type VFC_USE_VAR_ONLY_IN_ASSERTION(f_nbRows),
                                                     ValueType f_default)
    : TVectorBase<ValueType, TVectorN<ValueType, RowValue>, TStaticRectangle<RowValue, 1> >()
    , m_data{f_default}
{
    VFC_REQUIRE(RowValue == f_nbRows);
}


template <class ValueType, vfc::int32_t RowValue>
template<class OperatorType>
inline
vfc::linalg::TVectorN<ValueType, RowValue>::TVectorN( // PRQA S 4054 # Technical debt L4 id=00c1358ac2e3b0e4452b-6bbc466d689d0c7c
    const intern::TExp1D<ValueType,OperatorType,
        TStaticRectangle<RowValue, 1 > >& f_param_r)
{
    operator=(f_param_r);
}

template <class ValueType, vfc::int32_t RowValue>
inline vfc::linalg::TVectorN<ValueType, RowValue>::TVectorN(const vfc::TCArray<ValueType, RowValue> &f_array)
    : TVectorBase<ValueType, TVectorN<ValueType, RowValue>, TStaticRectangle<RowValue, 1>>()
    , m_data{}
{
    vfc::contiguous_copy_n(f_array.begin(), m_data.begin(), static_cast<vfc::uint32_t>(RowValue));
}

template <class ValueType, vfc::int32_t RowValue>
inline
vfc::linalg::TVectorN<ValueType, RowValue>
vfc::linalg::TVectorN<ValueType, RowValue>::fromArray(const vfc::TCArray<ValueType, RowValue>& f_array)
{
    return vfc::linalg::TVectorN<ValueType, RowValue>(f_array);
}

template <class ValueType, vfc::int32_t RowValue>
template <class OperatorType>
inline
vfc::linalg::TVectorN<ValueType, RowValue>&
vfc::linalg::TVectorN<ValueType, RowValue>::operator=( // PRQA S 2074 # Technical debt L2 id=00c10653c78cae6146e7-70893243976bb3ba
    const intern::TExp1D<ValueType, OperatorType,
        TStaticRectangle< RowValue, 1> >& f_rhs_r)
{
    intern::copy_vector_fixed_n<NbRows>(f_rhs_r, *this);
    return *this;
}

template <class ValueType, vfc::int32_t RowValue>
inline
vfc::linalg::TVectorN<ValueType, RowValue>&
vfc::linalg::TVectorN<ValueType, RowValue>::operator=( // PRQA S 2074 # Technical debt L2 id=00c1819eda98c19840f7-70893243976bb3ba // PRQA S 4073 # Technical debt L2 id=00c153f75ea1f17e4979-bf238a57a019bafb
    const TVectorN<ValueType, RowValue>& f_rhs_r)
{
    m_data = f_rhs_r.m_data;
    return *this;
}

template <class ValueType, vfc::int32_t RowValue>
inline
void vfc::linalg::TVectorN<ValueType, RowValue>::assign(
    const vfc::linalg::TVectorN<ValueType, RowValue>& f_rhs_r)
{
    m_data = f_rhs_r.m_data;
}

template <class ValueType, vfc::int32_t RowValue>
template <class OperatorType>
inline
void vfc::linalg::TVectorN<ValueType, RowValue>::assign(
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_rhs_r)
{
    TVectorN<ValueType, RowValue> temp(f_rhs_r);
    intern::copy_vector_fixed_n<NbRows>(temp, *this);
}

template <class ValueType, vfc::int32_t RowValue>
inline
void vfc::linalg::TVectorN<ValueType, RowValue>::assign_to(
    vfc::linalg::TVectorN<typename vfc::linalg::TVectorN<ValueType, RowValue>::value_type,
                          RowValue >& f_rhs_r) const
{
    f_rhs_r.m_data = m_data;
}

template <class ValueType, vfc::int32_t RowValue>
template <class OperationFunctor>
inline
void vfc::linalg::TVectorN<ValueType, RowValue>::opassign(
    const TVectorN<ValueType, RowValue >& f_rhs_r,
    const OperationFunctor& f_func_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVectorN::opassign");
    // Temporary variable is needed for aliasing in expression
    TVectorN<ValueType, RowValue> temp(f_rhs_r);
    intern::do_operation_vector_fixed_n<RowValue>(*this, temp, *this, f_func_r);
}


template <class ValueType, vfc::int32_t RowValue>
template <class OperatorType, class OperationFunctor>
inline
void vfc::linalg::TVectorN<ValueType, RowValue>::opassign(
    const intern::TExp1D<ValueType, OperatorType,
        TStaticRectangle<RowValue, 1> >& f_rhs_r,
    const OperationFunctor& f_func_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVectorN::opassign");
    // Temporary variable is needed for aliasing in expression
    TVectorN<ValueType, RowValue> temp(f_rhs_r);
    intern::do_operation_vector_fixed_n<RowValue>(*this, temp, *this, f_func_r);
}

template <class ValueType, vfc::int32_t RowValue>
template <class OperationFunctor>
inline
void vfc::linalg::TVectorN<ValueType, RowValue>::unaryOpassign(
    const ValueType& f_rhs_r,
    const OperationFunctor& f_func_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVectorN::unaryOpassign");
    intern::do_operation_vector_fixed_n<RowValue>(*this,
        intern::TScalarWrapper<ValueType>(f_rhs_r), *this,
        f_func_r);
}

template <class ValueType, vfc::int32_t RowValue>
inline
vfc::linalg::TVectorN<ValueType, RowValue>&
vfc::linalg::TVectorN<ValueType, RowValue>::operator+=(
    const TVectorN<ValueType,RowValue>& f_rhs_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVectorN::operator+=(TVectorN)");
    intern::do_operation_vector_fixed_n<RowValue>(
        *this, f_rhs_r, *this, stlalias::plus<ValueType>());
    return *this;
}

template <class ValueType, vfc::int32_t RowValue>
template<class OperatorType>
inline
vfc::linalg::TVectorN<ValueType, RowValue>&
vfc::linalg::TVectorN<ValueType, RowValue>::operator+= (
    const intern::TExp1D<ValueType, OperatorType,
    TStaticRectangle<RowValue, 1> >& f_rhs_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVectorN::operator+=(TExp1D)");
    intern::do_operation_vector_fixed_n<RowValue>(
        *this, f_rhs_r, *this, stlalias::plus<ValueType>());
    return *this;
}

template <class ValueType, vfc::int32_t RowValue>
inline
vfc::linalg::TVectorN<ValueType, RowValue>&
vfc::linalg::TVectorN<ValueType, RowValue>::operator-=(
    const TVectorN<ValueType, RowValue>& f_rhs_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVectorN::operator-=(TVectorN)");
    intern::do_operation_vector_fixed_n<RowValue>(
        *this, f_rhs_r, *this, stlalias::minus<ValueType>());
    return *this;
}

template <class ValueType, vfc::int32_t RowValue>
template<class OperatorType>
inline
vfc::linalg::TVectorN<ValueType, RowValue>&
vfc::linalg::TVectorN<ValueType, RowValue>::operator-= (
    const intern::TExp1D<ValueType, OperatorType,
        TStaticRectangle<RowValue, 1> >& f_rhs_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVectorN::operator-=(TExp1D)");
    intern::do_operation_vector_fixed_n<RowValue>(
        *this, f_rhs_r, *this, stlalias::minus<ValueType>());
    return *this;
}

template <class ValueType, vfc::int32_t RowValue>
inline
vfc::linalg::TVectorN<ValueType, RowValue>&
vfc::linalg::TVectorN<ValueType, RowValue>::operator*= (
    const ValueType& f_value_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVectorN::operator*=(ValueType)");
    intern::do_operation_vector_fixed_n<RowValue>(*this,
        intern::TScalarWrapper<ValueType>(f_value_r),
        *this,
        stlalias::multiplies<ValueType>());
    return *this;
}

template <class ValueType, vfc::int32_t RowValue>
inline
vfc::linalg::TVectorN<ValueType, RowValue>&
vfc::linalg::TVectorN<ValueType, RowValue>::operator/= (
    const ValueType& f_value_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVectorN::operator/=(ValueType)");
    VFC_REQUIRE( !vfc::isZero(f_value_r) );
    intern::do_operation_vector_fixed_n<RowValue>(*this,
        intern::TScalarWrapper<ValueType>(f_value_r),
        *this,
        stlalias::divides<ValueType>());
    return *this;
}

template <class ValueType, vfc::int32_t RowValue>
inline
typename vfc::linalg::TVectorN<ValueType, RowValue>::value_type
vfc::linalg::TVectorN<ValueType, RowValue>::getLength() const
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVectorN::getLength");
    return vfc::sqrt(TUnroll1DLength<ValueType, TVectorN<ValueType, RowValue>, // PRQA S 3011 # Technical debt L4 id=00c10f805b91aa2b4b7d-c937629e825550e5
             RowValue >::eval(*this));
}

template <class ValueType, vfc::int32_t RowValue>
inline
void vfc::linalg::TVectorN<ValueType, RowValue>::normalize()
{
    operator/=(getLength());
}

template <class ValueType, vfc::int32_t RowValue>
inline
void vfc::linalg::TVectorN<ValueType, RowValue>::zero()
{
    m_data.Fill(static_cast<ValueType>(0));
}

template <class ValueType, vfc::int32_t RowValue>
template<class InitType>
inline
void vfc::linalg::TVectorN<ValueType, RowValue>::set(const InitType& f_value)
{
    m_data.Fill(f_value);
}

#endif //VFC_LINALG_VECTORN_INL_INCLUDED
