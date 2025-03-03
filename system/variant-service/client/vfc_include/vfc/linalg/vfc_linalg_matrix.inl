/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef VFC_LINALG_MATRIX_INL_INCLUDED
#define VFC_LINALG_MATRIX_INL_INCLUDED

#include "vfc/core/vfc_math.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT
#include "vfc/linalg/vfc_linalg_algorithm2d.hpp"
#include <functional>

template <class ValueType, class StorageType>
inline
vfc::linalg::TMatrix<ValueType, StorageType>::TMatrix( // PRQA S 4207 # Technical debt L2 id=00c1d4bbf159866d4c16-e2f6a02695a082db
    const vfc::linalg::TMatrix<ValueType, StorageType>& f_param_r)
    : TMatrix<ValueType, StorageType>()
{
    operator=(f_param_r);
}


template <class ValueType, class StorageType>
template<class OperatorType, class ShapeType>
inline
vfc::linalg::TMatrix<ValueType, StorageType>::TMatrix( // PRQA S 4054 # Technical debt L4 id=00c1dccfbf6e30644498-1b8fa607aa5d7529
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, ShapeType>& f_param_r)
{
    operator=(f_param_r);
}

// qacpp-2203-R1: Implicit conversion intended.
template <class ValueType, class StorageType>
template<vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
vfc::linalg::TMatrix<ValueType, StorageType>::TMatrix( // PRQA S 2203 # R1 // PRQA S 4054 # Technical debt L4 id=00c1b26e98d2f0754927-1b8fa607aa5d7529
    const vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>& f_param_r)
{
    operator=(f_param_r);
}

template <class ValueType, class StorageType>
inline
void vfc::linalg::TMatrix<ValueType, StorageType>::resize(
    size_type f_nbRows, size_type f_nbCols)
{
    VFC_REQUIRE2(0 <= f_nbRows, "Number of rows should not be negative.");
    VFC_REQUIRE2(0 <= f_nbCols, "Number of columns should not be negative.");
    m_data.resize((f_nbRows * f_nbCols), ValueType()); // PRQA S 3000 # Technical debt L2 id=00dd268f741262624aa4-e47db85e8189a877
    m_nbRows = f_nbRows;
    m_nbColumns = f_nbCols;
}

template <class ValueType, class StorageType>
inline
void vfc::linalg::TMatrix<ValueType, StorageType>::resize(
    size_type f_nbRows, size_type f_nbCols, const value_type& f_val)
{
    VFC_REQUIRE2(0 <= f_nbRows, "Number of rows should not be negative.");
    VFC_REQUIRE2(0 <= f_nbCols, "Number of columns should not be negative.");
    m_data.resize((f_nbRows * f_nbCols), f_val); // PRQA S 3000 # Technical debt L2 id=00dd03e73e908ef946a4-d25590c28403d608
    m_nbRows = f_nbRows;
    m_nbColumns = f_nbCols;
}



template <class ValueType, class StorageType>
inline
vfc::linalg::TMatrix<ValueType, StorageType>&
vfc::linalg::TMatrix<ValueType, StorageType>::operator=(
    const vfc::linalg::TMatrix<ValueType, StorageType>& f_rhs_r)
{
    //ensure self assignment
    if (this != &f_rhs_r)
    {
        resize(f_rhs_r.getNbRows(), f_rhs_r.getNbColumns());
        intern::copy_matrix_mn(f_rhs_r, *this, m_nbRows, m_nbColumns);
    }
    return *this;
}

template <class ValueType, class StorageType>
template<vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
vfc::linalg::TMatrix<ValueType, StorageType>&
vfc::linalg::TMatrix<ValueType, StorageType>::operator=(
    const vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>& f_rhs_r)
{
    resize(f_rhs_r.getNbRows(), f_rhs_r.getNbColumns());
    intern::copy_matrix_mn(f_rhs_r, *this, m_nbRows, m_nbColumns);
    return *this;
}


template <class ValueType, class StorageType>
template <class OperatorType, class ShapeType>
inline
vfc::linalg::TMatrix<ValueType, StorageType>&
vfc::linalg::TMatrix<ValueType, StorageType>::operator=(
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, ShapeType>& f_rhs_r)
{
    resize(f_rhs_r.getNbRows(), f_rhs_r.getNbColumns());
    intern::copy_matrix_mn(f_rhs_r, *this, m_nbRows, m_nbColumns);
    return *this;
}


template <class ValueType, class StorageType>
inline
void vfc::linalg::TMatrix<ValueType, StorageType>::assign(
    const vfc::linalg::TMatrix<ValueType, StorageType>& f_rhs_r)
{
    operator=(f_rhs_r);
}

template <class ValueType, class StorageType>
template <vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
void vfc::linalg::TMatrix<ValueType, StorageType>::assign(
    const vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>& f_rhs_r)
{
    TMatrix<ValueType, StorageType>temp(f_rhs_r);
    resize(temp.getNbRows(), temp.getNbColumns());
    intern::copy_matrix_mn(temp, *this, m_nbRows, m_nbColumns);
}

template <class ValueType, class StorageType>
template <class OperatorType, class ShapeType>
inline
void vfc::linalg::TMatrix<ValueType, StorageType>::assign(
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType,
        ShapeType>& f_rhs_r)
{
    TMatrix<ValueType, StorageType>temp(f_rhs_r);
    resize(temp.getNbRows(), temp.getNbColumns());
    intern::copy_matrix_mn(temp, *this, m_nbRows, m_nbColumns);
}

template <class ValueType, class StorageType>
inline
void vfc::linalg::TMatrix<ValueType, StorageType>::assign_to(
    vfc::linalg::TMatrix<ValueType, StorageType>& f_rhs_r) const
{
    f_rhs_r.resize(m_nbRows, m_nbColumns);
    intern::copy_matrix_mn(*this, f_rhs_r, m_nbRows, m_nbColumns);
}

template <class ValueType, class StorageType>
template <class OperationFunctor>
inline
void vfc::linalg::TMatrix<ValueType, StorageType>::opassign(
    const vfc::linalg::TMatrix<ValueType, StorageType>& f_rhs_r,
    const OperationFunctor& f_functor_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix::opassign");
    TMatrix<ValueType, StorageType>temp(f_rhs_r);
    resize(temp.getNbRows(), temp.getNbColumns());
    intern::do_operation_matrix_mn(*this, temp, *this, f_functor_r,
        m_nbRows, m_nbColumns);
}

template <class ValueType, class StorageType>
template <vfc::int32_t RowValue, vfc::int32_t ColValue, class OperationFunctor>
inline
void vfc::linalg::TMatrix<ValueType, StorageType>::opassign(
    const vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>& f_rhs_r,
    const OperationFunctor& f_functor_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix::opassign");
    TMatrix<ValueType, StorageType>temp(f_rhs_r);
    resize(temp.getNbRows(), temp.getNbColumns());
    intern::do_operation_matrix_mn(*this, temp, *this, f_functor_r,
        m_nbRows, m_nbColumns);
}

template <class ValueType, class StorageType>
template <class OperatorType, class ShapeType, class OperationFunctor>
inline
void vfc::linalg::TMatrix<ValueType, StorageType>::opassign(
    const intern::TExp2D<ValueType, OperatorType, ShapeType>& f_rhs_r,
    const OperationFunctor& f_functor_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix::opassign");
    TMatrix<ValueType, StorageType>temp(f_rhs_r);
    resize(temp.getNbRows(), temp.getNbColumns());
    intern::do_operation_matrix_mn(*this, temp, *this, f_functor_r,
        m_nbRows, m_nbColumns);
}

template <class ValueType, class StorageType>
template <class OperationFunctor>
inline
void vfc::linalg::TMatrix<ValueType, StorageType>::unaryOpassign(
    const ValueType& f_rhs_r,
    const OperationFunctor& f_functor_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix::unaryOpassign");
    intern::do_operation_matrix_mn(*this, intern::TScalarWrapper<ValueType>(f_rhs_r),
        *this, f_functor_r, m_nbRows, m_nbColumns);
}

template <class ValueType, class StorageType>
inline
void vfc::linalg::TMatrix<ValueType, StorageType>::identity()
{
    intern::copy_matrix_mn(intern::TIdentityFunctor<ValueType>(), *this,
        m_nbRows, m_nbColumns);
}

template <class ValueType, class StorageType>
inline
void vfc::linalg::TMatrix<ValueType, StorageType>::zero()
{
    intern::copy_matrix_mn(
        intern::TScalarWrapper<ValueType>(static_cast<ValueType>(0)),
        *this, m_nbRows, m_nbColumns);
}

template <class ValueType, class StorageType>
inline
void vfc::linalg::TMatrix<ValueType, StorageType>::set(const ValueType& f_value_r)
{
    intern::copy_matrix_mn(
        intern::TScalarWrapper<ValueType>(f_value_r),
        *this, m_nbRows, m_nbColumns);
}


template <class ValueType, class StorageType>
template<class MatrixType, class ShapeType>
inline
vfc::linalg::TMatrix<ValueType, StorageType>&
vfc::linalg::TMatrix<ValueType, StorageType>::operator+= (
    const vfc::linalg::TMatrixBase<ValueType, MatrixType, ShapeType>& f_rhs_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix::operator+=");
    VFC_REQUIRE( f_rhs_r.getNbRows() == m_nbRows && \
        f_rhs_r.getNbColumns() == m_nbColumns );
    intern::do_operation_matrix_mn(*this, f_rhs_r, *this,
        stlalias::plus<ValueType>(), m_nbRows, m_nbColumns);
    return *this;
}


template <class ValueType, class StorageType>
template<class OperatorType, class ShapeType>
inline
vfc::linalg::TMatrix<ValueType, StorageType>&
vfc::linalg::TMatrix<ValueType, StorageType>::operator+= (
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, ShapeType>& f_rhs_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix::operator+=");
    VFC_REQUIRE( f_rhs_r.getNbRows() == m_nbRows && \
        f_rhs_r.getNbColumns() == m_nbColumns );
    intern::do_operation_matrix_mn(*this, f_rhs_r, *this,
        stlalias::plus<ValueType>(), m_nbRows, m_nbColumns);
    return *this;
}

template <class ValueType, class StorageType>
template<class MatrixType, class ShapeType>
inline
vfc::linalg::TMatrix<ValueType, StorageType>&
vfc::linalg::TMatrix<ValueType, StorageType>::operator-= (
    const vfc::linalg::TMatrixBase<ValueType, MatrixType, ShapeType>& f_rhs_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix::operator-=");
    VFC_REQUIRE( f_rhs_r.getNbRows() == m_nbRows && \
        f_rhs_r.getNbColumns() == m_nbColumns );
    intern::do_operation_matrix_mn(*this, f_rhs_r, *this,
        stlalias::minus<ValueType>(), m_nbRows, m_nbColumns);
    return *this;
}


template <class ValueType, class StorageType>
template<class OperatorType, class ShapeType>
inline
vfc::linalg::TMatrix<ValueType, StorageType>&
vfc::linalg::TMatrix<ValueType, StorageType>::operator-= (
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, ShapeType>& f_rhs_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix::operator-=");
    VFC_REQUIRE( f_rhs_r.getNbRows() == m_nbRows && \
        f_rhs_r.getNbColumns() == m_nbColumns );
    intern::do_operation_matrix_mn(*this, f_rhs_r, *this,
        stlalias::minus<ValueType>(), m_nbRows, m_nbColumns);
    return *this;
}


template <class ValueType, class StorageType>
inline
vfc::linalg::TMatrix<ValueType, StorageType>&
vfc::linalg::TMatrix<ValueType, StorageType>::operator*= (
    const ValueType& f_value_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix::operator*=");
    intern::do_operation_matrix_mn(*this,
        intern::TScalarWrapper<ValueType>(f_value_r), *this,
        stlalias::multiplies<ValueType>(), m_nbRows, m_nbColumns);
    return *this;
}

template <class ValueType, class StorageType>
inline
vfc::linalg::TMatrix<ValueType, StorageType>&
vfc::linalg::TMatrix<ValueType, StorageType>::operator/= (
    const ValueType& f_value_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix::operator/=");
    VFC_REQUIRE( !vfc::isZero(f_value_r) );
    intern::do_operation_matrix_mn(*this,
        intern::TScalarWrapper<ValueType>(f_value_r), *this,
        stlalias::divides<ValueType>(), m_nbRows, m_nbColumns);
    return *this;
}

#endif // VFC_LINALG_MATRIX_INL_INCLUDED
