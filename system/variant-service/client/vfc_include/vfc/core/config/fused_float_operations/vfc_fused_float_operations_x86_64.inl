/// @copyright Copyright (C) 2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file vfc/core/config/fused_float_operations/vfc_fused_float_operations_x86_64.inl
/// @brief Implementation of Fused Multiply Add (FMA) functions for the x86_64 architecture.

#ifndef RB_VFC_FUSED_FLOAT_OPERATIONS_X86_64_INL_INCLUDED
#define RB_VFC_FUSED_FLOAT_OPERATIONS_X86_64_INL_INCLUDED

#if defined(__x86_64__)
#include <immintrin.h>
#endif

#if defined(_M_X64)
#include <intrin.h>
#endif


namespace vfc
{    // namespace vfc opened

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_a_plus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        vfc::attributes::SoftwareQualification::Asil_B();

        const auto result = _mm_fmadd_ss(_mm_load_ss(&f_b), _mm_load_ss(&f_c), _mm_load_ss(&f_a));
        vfc::float32_t output;
        _mm_store_ss(&output, result);
        return output;
    }

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_a_minus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        vfc::attributes::SoftwareQualification::Asil_B();

        const auto result = _mm_fnmadd_ss(_mm_load_ss(&f_b), _mm_load_ss(&f_c), _mm_load_ss(&f_a));
        vfc::float32_t output;
        _mm_store_ss(&output, result);
        return output;
    }

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_minus_a_minus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        vfc::attributes::SoftwareQualification::Asil_B();

        const auto result = _mm_fnmsub_ss(_mm_load_ss(&f_b), _mm_load_ss(&f_c), _mm_load_ss(&f_a));
        vfc::float32_t output;
        _mm_store_ss(&output, result);
        return output;
    }

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_bc_minus_a(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        vfc::attributes::SoftwareQualification::Asil_B();

        const auto result = _mm_fmsub_ss(_mm_load_ss(&f_b), _mm_load_ss(&f_c), _mm_load_ss(&f_a));
        vfc::float32_t output;
        _mm_store_ss(&output, result);
        return output;
    }

}    // namespace vfc closed

#endif // RB_VFC_FUSED_FLOAT_OPERATIONS_X86_64_INL_INCLUDED
