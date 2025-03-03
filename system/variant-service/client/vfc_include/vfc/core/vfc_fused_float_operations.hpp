/// @copyright Copyright (C) 2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file vfc/core/vfc_fused_float_operations.hpp
/// @brief Fused Multiply Add (FMA) functions.

#ifndef RB_VFC_FUSED_FLOAT_OPERATIONS_HPP_INCLUDED
#define RB_VFC_FUSED_FLOAT_OPERATIONS_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"    // used for fundamental types
#include "vfc/core/vfc_functionattributes.hpp"

namespace vfc
{    // namespace vfc opened

//=============================================================================
//  DOXYGEN DEFGROUP vfc_group_core_algorithms_fma BEGIN
//-----------------------------------------------------------------------------
/// @defgroup vfc_group_core_algorithms_fma FMA
/// @ingroup vfc_group_core_algorithms
/// @brief FMA (Fused Multiply Add) functions.
/// Currently implemented for: \n
/// - Aurix Tricore with ghs \n
/// - ARMv7 with gcc, armclang, ghs \n
/// - ARMv8 with gcc, armclang, ghs \n
/// - x86_64 with gcc, clang, MSVC \n
/// To use the function the support for hardware implementation shall be turned on with the compiler flags.
/// @{
//=============================================================================

    //-------------------------------------------------------------------------
    /// Calls the Fused Multiply Add function in single precision: \p f_a + \p f_b * \p f_c .
    /// The corresponding hardware instruction is used.
    /// @dspec{3011}     The SW component "vfc" shall return the result of the Fused Multiply Add
    ///                  `a + b*c` for the given input 32 bit floating point values a, b, c.
    ///                  The result shall be the same as if the intermediate values where computed with
    ///                  infinite precision before rounding to the result representation.
    ///                  If the hardware implementation is not available the compilation shall be prevented.
    /// @dsphinx{Fused Float Operations - fused_a_plus_bc(), FUNC_SW_VFC_FUSED_FLOAT_FUSED_A_PLUS_BC, closed, REQ_SW_VFC_MATH}
    /// @param f_a the addend.
    /// @param f_b the multiplier.
    /// @param f_c the multiplicand.
    /// @return[float32_t] \p f_a + \p f_b * \p f_c .
    /// @note The hardware implementation may differ to the IEEE 754 standard. The exact behaviour shall be
    /// checked before using this function.
    /// @note If more than one NaN values are provided as input, the sign of the return NaN
    /// is hardware specific, the logic of a program shall not rely on it.
    /// @sa fused_a_minus_bc(), fused_minus_a_minus_bc(), fused_bc_minus_a()
    //-------------------------------------------------------------------------
    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_a_plus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c);

    //-------------------------------------------------------------------------
    /// Calls the Fused Multiply Subtract function in single precision: \p f_a - \p f_b * \p f_c .
    /// The corresponding hardware instruction is used.
    /// @dspec{3012}     The SW component "vfc" shall return the result of the Fused Multiply Subtract
    ///                  `a - b*c` for the given input 32 bit floating point values a, b, c.
    ///                  The result shall be the same as if the intermediate values where computed with
    ///                  infinite precision before rounding to the result representation.
    ///                  If the hardware implementation is not available the compilation shall be prevented.
    /// @dsphinx{Fused Float Operations - fused_a_minus_bc(), FUNC_SW_VFC_FUSED_FLOAT_FUSED_A_MINUS_BC, closed, REQ_SW_VFC_MATH}
    /// @param f_a the minuend.
    /// @param f_b the multiplier.
    /// @param f_c the multiplicand.
    /// @return[float32_t] \p f_a - \p f_b * \p f_c .
    /// @note The hardware implementation may differ to the IEEE 754 standard. The exact behaviour shall be
    /// checked before using this function.
    /// @note If more than one NaN values are provided as input, the sign of the return NaN
    /// is hardware specific, the logic of a program shall not rely on it.
    /// @sa fused_a_plus_bc(), fused_minus_a_minus_bc(), fused_bc_minus_a()
    //-------------------------------------------------------------------------
    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_a_minus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c);

    //-------------------------------------------------------------------------
    /// Calls the Fused Negated Multiply Add function in single precision: - \p f_a - \p f_b * \p f_c .
    /// The corresponding hardware instruction is used.
    /// @dspec{3013}     The SW component "vfc" shall return the result of the Fused Negated Multiply Add
    ///                  `-a - b*c` for the given input 32 bit floating point values a, b, c.
    ///                  The result shall be the same as if the intermediate values where computed with
    ///                  infinite precision before rounding to the result representation.
    ///                  If the hardware implementation is not available the compilation shall be prevented.
    /// @dsphinx{Fused Float Operations - fused_minus_a_minus_bc(), FUNC_SW_VFC_FUSED_FLOAT_FUSED_MINUS_A_MINUS_BC, closed, REQ_SW_VFC_MATH}
    /// @param f_a the minuend (to be negated).
    /// @param f_b the multiplier.
    /// @param f_c the multiplicand.
    /// @return[float32_t] - \p f_a - \p f_b * \p f_c .
    /// @note The hardware implementation may differ to the IEEE 754 standard. The exact behaviour shall be
    /// checked before using this function.
    /// @note If more than one NaN values are provided as input, the sign of the return NaN
    /// is hardware specific, the logic of a program shall not rely on it.
    /// @sa fused_a_plus_bc(), fused_a_minus_bc(), fused_bc_minus_a()
    //-------------------------------------------------------------------------
    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_minus_a_minus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c);

    //-------------------------------------------------------------------------
    /// Calls the Fused Negated Multiply Subtract function in single precision: \p f_b * \p f_c - \p f_a .
    /// The corresponding hardware instruction is used.
    /// @dspec{3014}     The SW component "vfc" shall return the result of the Fused Negated Multiply Subtract
    ///                  `b*c - a` for the given input 32 bit floating point values a, b, c.
    ///                  The result shall be the same as if the intermediate values where computed with
    ///                  infinite precision before rounding to the result representation.
    ///                  If the hardware implementation is not available the compilation shall be prevented.
    /// @dsphinx{Fused Float Operations - fused_bc_minus_a(), FUNC_SW_VFC_FUSED_FLOAT_FUSED_BC_MINUS_A, closed, REQ_SW_VFC_MATH}
    /// @param f_a the subtrahend.
    /// @param f_b the multiplier.
    /// @param f_c the multiplicand.
    /// @return[float32_t] \p f_b * \p f_c - \p f_a .
    /// @note The hardware implementation may differ to the IEEE 754 standard. The exact behaviour shall be
    /// checked before using this function.
    /// @note If more than one NaN values are provided as input, the sign of the return NaN
    /// is hardware specific, the logic of a program shall not rely on it.
    /// @sa fused_a_plus_bc(), fused_a_minus_bc(), fused_minus_a_minus_bc()
    //-------------------------------------------------------------------------
    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_bc_minus_a(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c);

//=============================================================================
//  DOXYGEN DEFGROUP vfc_group_core_algorithms_fma END
//-------------------------------------------------------------------------
/// @}
//=============================================================================

}    // namespace vfc closed

#include "vfc/core/vfc_fused_float_operations.inl"

#endif // RB_VFC_FUSED_FLOAT_OPERATIONS_HPP_INCLUDED
