/// @copyright Copyright (C) 2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file vfc/include/vfc/linalg/vfc_linalg_gauss_jordan.hpp
/// @brief Provides matrix inversion via Gauss-Jordan algorithm with optional pivoting

#ifndef VFC_LINALG_GAUSS_JORDAN_HPP_INCLUDED
#define VFC_LINALG_GAUSS_JORDAN_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"

namespace vfc
{
namespace linalg
{
//=========================================================================
//  DOXYGEN ADDTOGROUP vfc_group_linalg BEGIN
//-------------------------------------------------------------------------
/// @addtogroup vfc_group_linalg
/// @{
//-------------------------------------------------------------------------
/// @defgroup vfc_group_linalg_matrix_inversion
/// Functions related to linalg matrix inversion
//---------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
/// @class TPivotingStrategy
/// @brief  Pivoting strategy / functor for invertMatGaussJordan below
/// @details Given a pivot position on the main diagonal of a main matrix, the functor
/// shall ensure that the matrix value at the pivot position represents the (according to amount)
/// largest value over the pivot column, from the pivot row on downward. This shall be achieved by
/// swapping the pivot row with a row downward the pivot row, if necessary. The row swapping shall
/// also be applied to a second auxilliary matrix of the same type and dimension, if necessary.
/// @ref https://en.wikipedia.org/wiki/Pivot_element
/// @tparam Matrix A square matrix of type vfc::linalg::TMatrixMN containing floating
///                point values
//-------------------------------------------------------------------------------------------------
template <typename Matrix>
class TPivotingStrategy
{
public:
    //-------------------------------------------------------------------------------------------------
    /// @brief The functor method
    /// @param f_matMain: The main matrix on which the pivoting is applied
    /// @param f_matAux: The auxilliary matrix on which the row swapping is applied. This is usually
    ///                  the inverse matrix to be computed
    /// @param f_posPivot: The pivot position on the matrix diagonal (row and column at the same time)
    //-------------------------------------------------------------------------------------------------
    void operator()(Matrix& f_matMain, Matrix& f_matAux, vfc::int32_t f_posPivot) const;
private:
    //-------------------------------------------------------------------------------------------------
    /// @brief Find the matrix row which contains the (according to amount) largest value over the
    /// pivot column, from the pivot row on downward.
    ///
    /// @param f_mat: The matrix to search
    /// @param f_posPivot: The pivot position on the matrix diagonal (row and column at the same time)
    /// @return the matrix row which contains the (according to amount) largest value over the
    /// pivot column, from the pivot row on downward.
    //-------------------------------------------------------------------------------------------------
    static auto findMaxRow(const Matrix& f_mat, vfc::int32_t f_posPivot) -> vfc::int32_t;
};

//-------------------------------------------------------------------------------------------------
/// @brief Dummy pivoting strategy / functor for invertMatGaussJordan below.
///        For applications where no pivoting is necessary (to save CPU cycles)
//-------------------------------------------------------------------------------------------------
template <typename Matrix>
struct TPivotingStrategyDummy
{
    //-------------------------------------------------------------------------------------------------
    /// @brief Functor method (NOP)
    //-------------------------------------------------------------------------------------------------
    void operator()(Matrix&, Matrix&, vfc::int32_t) const {};
};

//-------------------------------------------------------------------------------------------------
/// @dsphinx{linalg - invertMatGaussJordan(), FUNC_SW_VFC_LINALG_INVERT_MAT_GAUSS_JORDAN, closed, REQ_SW_VFC_MATRIX_INVERSION}
/// @brief Computes the inverse of a square matrix using the Gauss-Jordan algorithm with optional
///        pivoting
///
/// @tparam Matrix A square matrix of type vfc::linalg::TMatrixMN containing floating point values
/// @tparam Pivoting A pivoting strategy, see above
///
/// @param f_mat: The matrix to invert. Must be invertible
//-------------------------------------------------------------------------------------------------
template <typename Matrix, typename Pivoting = TPivotingStrategy<Matrix>>
auto invertMatGaussJordan(const Matrix& f_mat) -> Matrix;

//=========================================================================
//  DOXYGEN ADDTOGROUP vfc_group_linalg END
//-------------------------------------------------------------------------
/// @}
//-------------------------------------------------------------------------
} // namespace linalg
} // namespace vfc

#include "vfc_linalg_gauss_jordan.inl"

#endif // VFC_LINALG_GAUSS_JORDAN_HPP_INCLUDED
