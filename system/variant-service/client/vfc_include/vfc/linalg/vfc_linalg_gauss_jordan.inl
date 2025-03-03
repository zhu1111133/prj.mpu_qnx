/// @copyright (C) 2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file vfc/include/vfc/linalg/vfc_linalg_gauss_jordan.inl
/// @brief Provides matrix inversion via Gauss-Jordan algorithm with optional pivoting

#ifndef VFC_LINALG_GAUSS_JORDAN_INL_INCLUDED
#define VFC_LINALG_GAUSS_JORDAN_INL_INCLUDED

#include "vfc/linalg/vfc_linalg.hpp"
#include "vfc/core/vfc_functionattributes.hpp"
#include "vfc/core/vfc_type_traits.hpp"

namespace vfc
{
namespace linalg
{

template <typename Matrix>
auto TPivotingStrategy<Matrix>::findMaxRow(const Matrix& f_mat, vfc::int32_t f_posPivot) -> vfc::int32_t
{
    VFC_REQUIRE(f_posPivot >= 0 && f_posPivot < Matrix::NbRows && f_posPivot < Matrix::NbColumns);
    using ValueType = typename Matrix::value_type;
    // find max element in column starting at f_posPivot row
    ValueType max = f_mat(f_posPivot, f_posPivot);
    vfc::int32_t result{f_posPivot};
    for (vfc::int32_t rowIdx = f_posPivot + 1; rowIdx < Matrix::NbRows; rowIdx++)
    {
        if (vfc::abs(f_mat(rowIdx, f_posPivot)) > vfc::abs(max))
        {
            max = f_mat(rowIdx, f_posPivot);
            result = rowIdx;
        }
    }
    return result;
}

template <typename Matrix>
void TPivotingStrategy<Matrix>::operator()(Matrix& f_matMain, Matrix& f_matAux, vfc::int32_t f_posPivot) const
{
    vfc::attributes::SoftwareQualification::Prototype();

    VFC_REQUIRE(f_posPivot >= 0 && f_posPivot < Matrix::NbRows && f_posPivot < Matrix::NbColumns);

    // find row which contains max (according to amount) element of pivot column
    auto rowIdx = findMaxRow(f_matMain, f_posPivot);

    // swap the pivot row with the found row in the two matrices
    f_matMain.swapRows(f_posPivot, rowIdx);
    f_matAux.swapRows(f_posPivot, rowIdx);
}

template <typename Matrix, typename Pivoting>
auto invertMatGaussJordan(const Matrix& f_mat) -> Matrix
{
    vfc::attributes::SoftwareQualification::Prototype();

    using ValueType = typename Matrix::value_type;
    static_assert(static_cast<vfc::int32_t>(Matrix::NbRows) == static_cast<vfc::int32_t>(Matrix::NbColumns),
        "Matrix must be square");
    static_assert(TIsValidFloating<ValueType>::value, "Matrix elements must be of floating point type");

    Matrix mat(f_mat);
    Matrix inverse;
    inverse.identity();
    auto Size = Matrix::NbRows;
    ValueType ratio;
    for (vfc::int32_t rowIdx = 0; rowIdx < Size; rowIdx++)
    {
        Pivoting{}(mat, inverse, rowIdx);
        for (vfc::int32_t colIdx = 0; colIdx < Size; colIdx++)
        {
            if (colIdx != rowIdx)
            {
                VFC_ASSERT(vfc::abs(mat(rowIdx, rowIdx)) > ValueType{0});
                ratio = mat(colIdx, rowIdx) / mat(rowIdx, rowIdx);
                for (vfc::int32_t k = 0; k < Size; k++)
                {
                    mat(colIdx, k)  -= ratio * mat(rowIdx, k);
                    inverse(colIdx, k) -= ratio * inverse(rowIdx, k);
                }
            }
        }
    }

    for (int32_t rowIdx = 0; rowIdx < Size; rowIdx++)
    {
        for (vfc::int32_t colIdx = 0; colIdx < Size; colIdx++)
        {
            inverse(rowIdx, colIdx) /= mat(rowIdx, rowIdx);
        }
    }

    return inverse;
}
} // namespace linalg
} // namespace vfc

#endif // VFC_LINALG_GAUSS_JORDAN_INL_INCLUDED
