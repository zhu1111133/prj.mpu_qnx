/// @copyright Copyright (C) 2006-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.


#ifndef VFC_LINALG_OPS2D_MN_INL_INCLUDED
#define VFC_LINALG_OPS2D_MN_INL_INCLUDED

#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

template <vfc::int32_t SubMatrixRowValue, vfc::int32_t SubMatrixColValue,
    class ValueType, class MatrixType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DSubMatrixOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType,
        vfc::linalg::TStaticRectangle<RowValue, ColValue> >,
        vfc::linalg::TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >,
    vfc::linalg::TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >
vfc::linalg::submatrix(const vfc::linalg::TMatrixBase<ValueType, MatrixType,
    vfc::linalg::TStaticRectangle<RowValue, ColValue> >& f_src_r,
    vfc::int32_t f_row0, vfc::int32_t f_col0)
{
    return intern::TExp2D<ValueType,
        intern::TExp2DSubMatrixOp<ValueType,
            TMatrixConstRef<ValueType, MatrixType,
                TStaticRectangle<RowValue, ColValue> >,
            TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >,
        TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >(
            intern::TExp2DSubMatrixOp<ValueType,
                TMatrixConstRef<ValueType, MatrixType,
                    TStaticRectangle<RowValue, ColValue> >,
                TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >(f_src_r, f_row0, f_col0));

}

template <vfc::int32_t SubMatrixRowValue, vfc::int32_t SubMatrixColValue,
    class ValueType, class OperatorType, vfc::int32_t RowValue, vfc::int32_t ColValue>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DSubMatrixOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, OperatorType,
        vfc::linalg::TStaticRectangle<RowValue, ColValue> >,
        vfc::linalg::TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >,
    vfc::linalg::TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >
vfc::linalg::submatrix(const vfc::linalg::intern::TExp2D<ValueType, OperatorType,
    vfc::linalg::TStaticRectangle<RowValue, ColValue> >& f_src_r,
    vfc::int32_t f_row0, vfc::int32_t f_col0)
{
    return intern::TExp2D<ValueType,
        intern::TExp2DSubMatrixOp<ValueType,
            intern::TExp2D<ValueType, OperatorType,
                TStaticRectangle<RowValue, ColValue> >,
            TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >,
        TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >(
            intern::TExp2DSubMatrixOp<ValueType,
                intern::TExp2D<ValueType, OperatorType,
                    TStaticRectangle<RowValue, ColValue> >,
                TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >(f_src_r, f_row0, f_col0));

}

/// base template for all matrices
template <typename ValueType, vfc::int32_t DimN, vfc::int32_t DimB>
vfc::linalg::TMatrixMN<ValueType, DimN, DimN>
vfc::linalg::multABAt(const vfc::linalg::TMatrixMN<ValueType, DimN, DimB>& f_matA,
                      const vfc::linalg::TMatrixMN<ValueType, DimB, DimB>& f_matB)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for multABAt");
    return TMatrixMN<ValueType, DimN, DimN>(f_matA*f_matB*transpose(f_matA));
}

/// specialization for float32_t and DimValue == 2
template<>
inline
vfc::linalg::TMatrixMN<vfc::float32_t, 2, 2>
vfc::linalg::multABAt(const vfc::linalg::TMatrixMN<vfc::float32_t, 2, 2>& f_matA,
                      const vfc::linalg::TMatrixMN<vfc::float32_t, 2, 2>& f_matB)
{
    using Matrix = TMatrixMN<vfc::float32_t, 2, 2>;
    using Row_t = intern::TMemBlock<vfc::float32_t, 2>;

    Matrix result;

    // we assume that we have 4 float registers, so we load all rows at once
    Row_t l_row1{ &f_matA(0,0) };
    Row_t l_row2{ &f_matA(1,0) };

    for( Matrix::size_type row{0}; row < 2; ++row )
    {
        // Load A[row]
        const Row_t& l_row{ 0==row ? l_row1 : l_row2 };

        // TMP = A[row] x B
        //     = [A x B][row]
        const vfc::float32_t tmp0{ l_row[0] * f_matB(0,0) + l_row[1] * f_matB(1,0) };
        const vfc::float32_t tmp1{ l_row[0] * f_matB(0,1) + l_row[1] * f_matB(1,1) };

        // Load A[0] = A_T[,0] (A transposed)
        // sum0 = TMP x A_T[,0]
        //      = [A x B][row] x A_T[,0]
        //      = [A x B x A_T][row, 0]
        const vfc::float32_t sum0{ tmp0 * l_row1[0] + tmp1 * l_row1[1] };

        // Load A[1] = A_T[,1]
        // sum1 = [A x B x A_T][row, 1]
        const vfc::float32_t sum1{ tmp0 * l_row2[0] + tmp1 * l_row2[1] };

        result(row,0) = sum0;
        result(row,1) = sum1;
    }
    return result;
}

/// specialization for float32_t and DimValue == 4
template<>
inline
vfc::linalg::TMatrixMN<vfc::float32_t, 4, 4>
vfc::linalg::multABAt(const vfc::linalg::TMatrixMN<vfc::float32_t, 4, 4>& f_matA,
                      const vfc::linalg::TMatrixMN<vfc::float32_t, 4, 4>& f_matB)
{
    using Matrix = TMatrixMN<vfc::float32_t, 4, 4>;
    using matrix422_t = intern::CFloat32Pair[4][2];
    // sanity checks
    static_assert( sizeof(Matrix) == sizeof(matrix422_t), "Size have to be the same." );
    static_assert( alignof(Matrix) == alignof(matrix422_t), "Alignment has to match." );

    const void* const void_lhs{ static_cast<const void*>(&f_matA(0,0)) };
    const matrix422_t& lhs{ *static_cast<const matrix422_t*>(void_lhs) };

    const void* const void_rhs{ static_cast<const void*>(&f_matB(0,0)) };
    const matrix422_t& rhs{ *static_cast<const matrix422_t*>(void_rhs) };

    Matrix result;
    for( Matrix::size_type row{0}; row < 4; ++row)
    {
        const intern::CFloat32Pair r01{ lhs[row][0] };
        const intern::CFloat32Pair r23{ lhs[row][1] };

        intern::CFloat32Pair c01{ rhs[0][0] };
        intern::CFloat32Pair c23{ rhs[0][1] };

        vfc::float32_t tmp0{ r01.f0 * c01.f0 };
        vfc::float32_t tmp1{ r01.f0 * c01.f1 };
        vfc::float32_t tmp2{ r01.f0 * c23.f0 };
        vfc::float32_t tmp3{ r01.f0 * c23.f1 };

        c01 = rhs[1][0];
        c23 = rhs[1][1];
        tmp0 += r01.f1 * c01.f0;
        tmp1 += r01.f1 * c01.f1;
        tmp2 += r01.f1 * c23.f0;
        tmp3 += r01.f1 * c23.f1;

        c01 = rhs[2][0];
        c23 = rhs[2][1];
        tmp0 += r23.f0 * c01.f0;
        tmp1 += r23.f0 * c01.f1;
        tmp2 += r23.f0 * c23.f0;
        tmp3 += r23.f0 * c23.f1;

        c01 = rhs[3][0];
        c23 = rhs[3][1];
        tmp0 += r23.f1 * c01.f0;
        tmp1 += r23.f1 * c01.f1;
        tmp2 += r23.f1 * c23.f0;
        tmp3 += r23.f1 * c23.f1;

        intern::CFloat32Pair r0{ lhs[0][0] };
        intern::CFloat32Pair r1{ lhs[1][0] };
        intern::CFloat32Pair r2{ lhs[2][0] };
        intern::CFloat32Pair r3{ lhs[3][0] };

        vfc::float32_t sum0{ tmp0 * r0.f0 };
        vfc::float32_t sum1{ tmp0 * r1.f0 };
        vfc::float32_t sum2{ tmp0 * r2.f0 };
        vfc::float32_t sum3{ tmp0 * r3.f0 };

        sum0 += tmp1 * r0.f1;
        sum1 += tmp1 * r1.f1;
        sum2 += tmp1 * r2.f1;
        sum3 += tmp1 * r3.f1;

        r0 = lhs[0][1];
        r1 = lhs[1][1];
        r2 = lhs[2][1];
        r3 = lhs[3][1];

        sum0 += tmp2 * r0.f0;
        sum1 += tmp2 * r1.f0;
        sum2 += tmp2 * r2.f0;
        sum3 += tmp2 * r3.f0;

        sum0 += tmp3 * r0.f1;
        sum1 += tmp3 * r1.f1;
        sum2 += tmp3 * r2.f1;
        sum3 += tmp3 * r3.f1;

        result(row, 0) = sum0;
        result(row, 1) = sum1;
        result(row, 2) = sum2;
        result(row, 3) = sum3;
    }
    return result;
}

/// specialization for float32_t and DimValue == 3
template<>
inline
vfc::linalg::TMatrixMN<vfc::float32_t, 3, 3>
vfc::linalg::multABAt(const vfc::linalg::TMatrixMN<vfc::float32_t, 3, 3>& f_matA,
                      const vfc::linalg::TMatrixMN<vfc::float32_t, 3, 3>& f_matB)
{
    using Matrix = TMatrixMN<vfc::float32_t, 3, 3>;
    Matrix result;
    for( Matrix::size_type row{0}; row < 3; ++row)
    {
        const vfc::float32_t r0 = f_matA(row, 0);
        const vfc::float32_t r1 = f_matA(row, 1);
        const vfc::float32_t r2 = f_matA(row, 2);

        vfc::float32_t tmp0 = r0 * f_matB(0, 0);
        vfc::float32_t tmp1 = r0 * f_matB(1, 0);
        vfc::float32_t tmp2 = r0 * f_matB(2, 0);

        tmp0 += r1 * f_matB(0, 1);
        tmp1 += r1 * f_matB(1, 1);
        tmp2 += r1 * f_matB(2, 1);

        tmp0 += r2 * f_matB(0, 2);
        tmp1 += r2 * f_matB(1, 2);
        tmp2 += r2 * f_matB(2, 2);

        vfc::float32_t sum0 = tmp0 * f_matA(0, 0);
        vfc::float32_t sum1 = tmp0 * f_matA(1, 0);
        vfc::float32_t sum2 = tmp0 * f_matA(2, 0);

        sum0 += tmp1 * f_matA(0, 1);
        sum1 += tmp1 * f_matA(1, 1);
        sum2 += tmp1 * f_matA(2, 1);

        sum0 += tmp2 * f_matA(0, 2);
        sum1 += tmp2 * f_matA(1, 2);
        sum2 += tmp2 * f_matA(2, 2);

        result(row, 0) = sum0;
        result(row, 1) = sum1;
        result(row, 2) = sum2;
    }
    return result;
}

/// specialization for float32_t and DimValue == 6
template<>
inline
vfc::linalg::TMatrixMN<vfc::float32_t, 6, 6>
vfc::linalg::multABAt(const vfc::linalg::TMatrixMN<vfc::float32_t, 6, 6>& f_matA,
                      const vfc::linalg::TMatrixMN<vfc::float32_t, 6, 6>& f_matB)
{
    using Matrix = TMatrixMN<vfc::float32_t, 6, 6>;
    using matrix632_t = intern::CFloat32Pair[6][3];
    // sanity checks
    static_assert( sizeof(Matrix) == sizeof(matrix632_t), "Size have to be the same." );
    static_assert( alignof(Matrix) == alignof(matrix632_t), "Alignment has to match." );

    const void* const void_lhs   =  static_cast<const void*>(&f_matA(0,0));
    const matrix632_t& lhs = *static_cast<const matrix632_t*>(void_lhs);

    const void* const void_rhs   =  static_cast<const void*>(&f_matB(0,0));
    const matrix632_t& rhs = *static_cast<const matrix632_t*>(void_rhs);

    Matrix result;

    for( Matrix::size_type row{0}; row < 6; ++row)
    {
        const intern::CFloat32Pair r01 = lhs[row][0];
        const intern::CFloat32Pair r23 = lhs[row][1];
        const intern::CFloat32Pair r45 = lhs[row][2];

        intern::CFloat32Pair c01 = rhs[0][0];
        vfc::float32_t tmp0 = r01.f0 * c01.f0;
        vfc::float32_t tmp1 = r01.f0 * c01.f1;

        c01 = rhs[1][0];
        tmp0 += r01.f1 * c01.f0;
        tmp1 += r01.f1 * c01.f1;

        c01 = rhs[2][0];
        tmp0 += r23.f0 * c01.f0;
        tmp1 += r23.f0 * c01.f1;

        c01 = rhs[3][0];
        tmp0 += r23.f1 * c01.f0;
        tmp1 += r23.f1 * c01.f1;

        c01 = rhs[4][0];
        tmp0 += r45.f0 * c01.f0;
        tmp1 += r45.f0 * c01.f1;

        c01 = rhs[5][0];
        tmp0 += r45.f1 * c01.f0;
        tmp1 += r45.f1 * c01.f1;

        intern::CFloat32Pair c23 = rhs[0][1];
        vfc::float32_t tmp2 = r01.f0 * c23.f0;
        vfc::float32_t tmp3 = r01.f0 * c23.f1;

        c23 = rhs[1][1];
        tmp2 += r01.f1 * c23.f0;
        tmp3 += r01.f1 * c23.f1;

        c23 = rhs[2][1];
        tmp2 += r23.f0 * c23.f0;
        tmp3 += r23.f0 * c23.f1;

        c23 = rhs[3][1];
        tmp2 += r23.f1 * c23.f0;
        tmp3 += r23.f1 * c23.f1;

        c23 = rhs[4][1];
        tmp2 += r45.f0 * c23.f0;
        tmp3 += r45.f0 * c23.f1;

        c23 = rhs[5][1];
        tmp2 += r45.f1 * c23.f0;
        tmp3 += r45.f1 * c23.f1;

        intern::CFloat32Pair c45 = rhs[0][2];
        vfc::float32_t tmp4 = r01.f0 * c45.f0;
        vfc::float32_t tmp5 = r01.f0 * c45.f1;

        c45 = rhs[1][2];
        tmp4 += r01.f1 * c45.f0;
        tmp5 += r01.f1 * c45.f1;

        c45 = rhs[2][2];
        tmp4 += r23.f0 * c45.f0;
        tmp5 += r23.f0 * c45.f1;

        c45 = rhs[3][2];
        tmp4 += r23.f1 * c45.f0;
        tmp5 += r23.f1 * c45.f1;

        c45 = rhs[4][2];
        tmp4 += r45.f0 * c45.f0;
        tmp5 += r45.f0 * c45.f1;

        c45 = rhs[5][2];
        tmp4 += r45.f1 * c45.f0;
        tmp5 += r45.f1 * c45.f1;

        intern::CFloat32Pair r0 = lhs[0][0];
        intern::CFloat32Pair r1 = lhs[1][0];
        intern::CFloat32Pair r2 = lhs[2][0];
        vfc::float32_t sum0 = tmp0 * r0.f0;
        vfc::float32_t sum1 = tmp0 * r1.f0;
        vfc::float32_t sum2 = tmp0 * r2.f0;
        sum0 += tmp1 * r0.f1;
        sum1 += tmp1 * r1.f1;
        sum2 += tmp1 * r2.f1;

        r0 = lhs[0][1];
        r1 = lhs[1][1];
        r2 = lhs[2][1];
        sum0 += tmp2 * r0.f0;
        sum1 += tmp2 * r1.f0;
        sum2 += tmp2 * r2.f0;
        sum0 += tmp3 * r0.f1;
        sum1 += tmp3 * r1.f1;
        sum2 += tmp3 * r2.f1;

        r0 = lhs[0][2];
        r1 = lhs[1][2];
        r2 = lhs[2][2];
        sum0 += tmp4 * r0.f0;
        sum1 += tmp4 * r1.f0;
        sum2 += tmp4 * r2.f0;
        sum0 += tmp5 * r0.f1;
        sum1 += tmp5 * r1.f1;
        sum2 += tmp5 * r2.f1;

        intern::CFloat32Pair r3 = lhs[3][0];
        result(row, 0) = sum0;
        intern::CFloat32Pair r4 = lhs[4][0];
        intern::CFloat32Pair r5 = lhs[5][0];
        result(row, 1) = sum1;
        result(row, 2) = sum2;

        vfc::float32_t sum3 = tmp0 * r3.f0;
        vfc::float32_t sum4 = tmp0 * r4.f0;
        vfc::float32_t sum5 = tmp0 * r5.f0;
        sum3 += tmp1 * r3.f1;
        sum4 += tmp1 * r4.f1;
        sum5 += tmp1 * r5.f1;

        r3 = lhs[3][1];
        r4 = lhs[4][1];
        r5 = lhs[5][1];
        sum3 += tmp2 * r3.f0;
        sum4 += tmp2 * r4.f0;
        sum5 += tmp2 * r5.f0;
        sum3 += tmp3 * r3.f1;
        sum4 += tmp3 * r4.f1;
        sum5 += tmp3 * r5.f1;

        r3 = lhs[3][2];
        r4 = lhs[4][2];
        r5 = lhs[5][2];
        sum3 += tmp4 * r3.f0;
        sum4 += tmp4 * r4.f0;
        sum5 += tmp4 * r5.f0;
        sum3 += tmp5 * r3.f1;
        sum4 += tmp5 * r4.f1;
        sum5 += tmp5 * r5.f1;

        result(row, 3) = sum3;
        result(row, 4) = sum4;
        result(row, 5) = sum5;
    }
    return result;
}

/// specialization for float32_t and DimValue == 8
template<>
inline
vfc::linalg::TMatrixMN<vfc::float32_t, 8, 8>
vfc::linalg::multABAt(const vfc::linalg::TMatrixMN<vfc::float32_t, 8, 8>& f_matA,
                      const vfc::linalg::TMatrixMN<vfc::float32_t, 8, 8>& f_matB)
{
    using Matrix = TMatrixMN<vfc::float32_t, 8, 8>;
    using matrix842_t = intern::CFloat32Pair[8][4];

    // sanity checks
    static_assert( sizeof(Matrix) == sizeof(matrix842_t), "Size have to be the same." );
    static_assert( alignof(Matrix) == alignof(matrix842_t), "Alignment has to match." );

    const void* const void_lhs   =  static_cast<const void*>(&f_matA(0,0));
    const matrix842_t& lhs = *static_cast<const matrix842_t*>(void_lhs);

    const void* const void_rhs   =  static_cast<const void*>(&f_matB(0,0));
    const matrix842_t& rhs = *static_cast<const matrix842_t*>(void_rhs);

    Matrix result;

    for( Matrix::size_type row = 0; row < 8; ++row )
    {
        // Load A[row]
        const intern::CFloat32Pair r01 = lhs[row][0];
        const intern::CFloat32Pair r23 = lhs[row][1];

        intern::CFloat32Pair c01 = rhs[0][0];
        vfc::float32_t tmp0 = r01.f0 * c01.f0;
        vfc::float32_t tmp1 = r01.f0 * c01.f1;

        c01 = rhs[1][0];
        tmp0 += r01.f1 * c01.f0;
        tmp1 += r01.f1 * c01.f1;

        c01 = rhs[2][0];
        tmp0 += r23.f0 * c01.f0;
        tmp1 += r23.f0 * c01.f1;

        c01 = rhs[3][0];
        tmp0 += r23.f1 * c01.f0;
        tmp1 += r23.f1 * c01.f1;

        intern::CFloat32Pair c23 = rhs[0][1];
        vfc::float32_t tmp2 = r01.f0 * c23.f0;
        vfc::float32_t tmp3 = r01.f0 * c23.f1;

        c23 = rhs[1][1];
        tmp2 += r01.f1 * c23.f0;
        tmp3 += r01.f1 * c23.f1;

        c23 = rhs[2][1];
        tmp2 += r23.f0 * c23.f0;
        tmp3 += r23.f0 * c23.f1;

        c23 = rhs[3][1];
        tmp2 += r23.f1 * c23.f0;
        tmp3 += r23.f1 * c23.f1;

        intern::CFloat32Pair c45 = rhs[0][2];
        vfc::float32_t tmp4 = r01.f0 * c45.f0;
        vfc::float32_t tmp5 = r01.f0 * c45.f1;

        c45 = rhs[1][2];
        tmp4 += r01.f1 * c45.f0;
        tmp5 += r01.f1 * c45.f1;

        c45 = rhs[2][2];
        tmp4 += r23.f0 * c45.f0;
        tmp5 += r23.f0 * c45.f1;

        c45 = rhs[3][2];
        tmp4 += r23.f1 * c45.f0;
        tmp5 += r23.f1 * c45.f1;

        intern::CFloat32Pair c67 = rhs[0][3];
        vfc::float32_t tmp6 = r01.f0 * c67.f0;
        vfc::float32_t tmp7 = r01.f0 * c67.f1;

        c67 = rhs[1][3];
        tmp6 += r01.f1 * c67.f0;
        tmp7 += r01.f1 * c67.f1;

        c67 = rhs[2][3];
        tmp6 += r23.f0 * c67.f0;
        tmp7 += r23.f0 * c67.f1;

        c67 = rhs[3][3];
        tmp6 += r23.f1 * c67.f0;
        tmp7 += r23.f1 * c67.f1;

        const intern::CFloat32Pair r45 = lhs[row][2];
        const intern::CFloat32Pair r67 = lhs[row][3];

        c01 = rhs[4][0];
        tmp0 += r45.f0 * c01.f0;
        tmp1 += r45.f0 * c01.f1;

        c01 = rhs[5][0];
        tmp0 += r45.f1 * c01.f0;
        tmp1 += r45.f1 * c01.f1;

        c01 = rhs[6][0];
        tmp0 += r67.f0 * c01.f0;
        tmp1 += r67.f0 * c01.f1;

        c01 = rhs[7][0];
        tmp0 += r67.f1 * c01.f0;
        tmp1 += r67.f1 * c01.f1;

        c23 = rhs[4][1];
        tmp2 += r45.f0 * c23.f0;
        tmp3 += r45.f0 * c23.f1;

        c23 = rhs[5][1];
        tmp2 += r45.f1 * c23.f0;
        tmp3 += r45.f1 * c23.f1;

        c23 = rhs[6][1];
        tmp2 += r67.f0 * c23.f0;
        tmp3 += r67.f0 * c23.f1;

        c23 = rhs[7][1];
        tmp2 += r67.f1 * c23.f0;
        tmp3 += r67.f1 * c23.f1;

        c45 = rhs[4][2];
        tmp4 += r45.f0 * c45.f0;
        tmp5 += r45.f0 * c45.f1;

        c45 = rhs[5][2];
        tmp4 += r45.f1 * c45.f0;
        tmp5 += r45.f1 * c45.f1;

        c45 = rhs[6][2];
        tmp4 += r67.f0 * c45.f0;
        tmp5 += r67.f0 * c45.f1;

        c45 = rhs[7][2];
        tmp4 += r67.f1 * c45.f0;
        tmp5 += r67.f1 * c45.f1;

        c67 = rhs[4][3];
        tmp6 += r45.f0 * c67.f0;
        tmp7 += r45.f0 * c67.f1;

        c67 = rhs[5][3];
        tmp6 += r45.f1 * c67.f0;
        tmp7 += r45.f1 * c67.f1;

        c67 = rhs[6][3];
        tmp6 += r67.f0 * c67.f0;
        tmp7 += r67.f0 * c67.f1;

        c67 = rhs[7][3];
        tmp6 += r67.f1 * c67.f0;
        tmp7 += r67.f1 * c67.f1;

        intern::CFloat32Pair r0 = lhs[0][0];
        intern::CFloat32Pair r1 = lhs[1][0];
        vfc::float32_t sum0 = tmp0 * r0.f0;
        vfc::float32_t sum1 = tmp0 * r1.f0;
        sum0 += tmp1 * r0.f1;
        sum1 += tmp1 * r1.f1;

        r0 = lhs[0][1];
        r1 = lhs[1][1];
        sum0 += tmp2 * r0.f0;
        sum1 += tmp2 * r1.f0;
        sum0 += tmp3 * r0.f1;
        sum1 += tmp3 * r1.f1;

        r0 = lhs[0][2];
        r1 = lhs[1][2];
        sum0 += tmp4 * r0.f0;
        sum1 += tmp4 * r1.f0;
        sum0 += tmp5 * r0.f1;
        sum1 += tmp5 * r1.f1;

        r0 = lhs[0][3];
        r1 = lhs[1][3];
        sum0 += tmp6 * r0.f0;
        sum1 += tmp6 * r1.f0;
        sum0 += tmp7 * r0.f1;
        sum1 += tmp7 * r1.f1;

        intern::CFloat32Pair r2 = lhs[2][0];
        intern::CFloat32Pair r3 = lhs[3][0];
        result(row, 0) = sum0;
        result(row, 1) = sum1;

        vfc::float32_t sum2 = tmp0 * r2.f0;
        vfc::float32_t sum3 = tmp0 * r3.f0;
        sum2 += tmp1 * r2.f1;
        sum3 += tmp1 * r3.f1;

        r2 = lhs[2][1];
        r3 = lhs[3][1];
        sum2 += tmp2 * r2.f0;
        sum3 += tmp2 * r3.f0;
        sum2 += tmp3 * r2.f1;
        sum3 += tmp3 * r3.f1;

        r2 = lhs[2][2];
        r3 = lhs[3][2];
        sum2 += tmp4 * r2.f0;
        sum3 += tmp4 * r3.f0;
        sum2 += tmp5 * r2.f1;
        sum3 += tmp5 * r3.f1;

        r2 = lhs[2][3];
        r3 = lhs[3][3];
        sum2 += tmp6 * r2.f0;
        sum3 += tmp6 * r3.f0;
        sum2 += tmp7 * r2.f1;
        sum3 += tmp7 * r3.f1;

        intern::CFloat32Pair r4 = lhs[4][0];
        intern::CFloat32Pair r5 = lhs[5][0];
        result(row, 2) = sum2;
        result(row, 3) = sum3;

        vfc::float32_t sum4 = tmp0 * r4.f0;
        vfc::float32_t sum5 = tmp0 * r5.f0;
        sum4 += tmp1 * r4.f1;
        sum5 += tmp1 * r5.f1;

        r4 = lhs[4][1];
        r5 = lhs[5][1];
        sum4 += tmp2 * r4.f0;
        sum5 += tmp2 * r5.f0;
        sum4 += tmp3 * r4.f1;
        sum5 += tmp3 * r5.f1;

        r4 = lhs[4][2];
        r5 = lhs[5][2];
        sum4 += tmp4 * r4.f0;
        sum5 += tmp4 * r5.f0;
        sum4 += tmp5 * r4.f1;
        sum5 += tmp5 * r5.f1;

        r4 = lhs[4][3];
        r5 = lhs[5][3];
        sum4 += tmp6 * r4.f0;
        sum5 += tmp6 * r5.f0;
        sum4 += tmp7 * r4.f1;
        sum5 += tmp7 * r5.f1;

        intern::CFloat32Pair r6 = lhs[6][0];
        intern::CFloat32Pair r7 = lhs[7][0];
        result(row, 4) = sum4;
        result(row, 5) = sum5;

        vfc::float32_t sum6 = tmp0 * r6.f0;
        vfc::float32_t sum7 = tmp0 * r7.f0;
        sum6 += tmp1 * r6.f1;
        sum7 += tmp1 * r7.f1;

        r6 = lhs[6][1];
        r7 = lhs[7][1];
        sum6 += tmp2 * r6.f0;
        sum7 += tmp2 * r7.f0;
        sum6 += tmp3 * r6.f1;
        sum7 += tmp3 * r7.f1;

        r6 = lhs[6][2];
        r7 = lhs[7][2];
        sum6 += tmp4 * r6.f0;
        sum7 += tmp4 * r7.f0;
        sum6 += tmp5 * r6.f1;
        sum7 += tmp5 * r7.f1;

        r6 = lhs[6][3];
        r7 = lhs[7][3];
        sum6 += tmp6 * r6.f0;
        sum7 += tmp6 * r7.f0;
        sum6 += tmp7 * r6.f1;
        sum7 += tmp7 * r7.f1;

        result(row, 6) = sum6;
        result(row, 7) = sum7;
    }
    return result;
}

#endif // VFC_LINALG_OPS2D_MN_INL_INCLUDED
