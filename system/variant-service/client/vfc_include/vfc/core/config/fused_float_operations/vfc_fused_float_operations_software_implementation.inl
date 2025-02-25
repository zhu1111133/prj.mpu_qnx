/// @copyright Copyright (C) 2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file vfc/core/config/fused_float_operations/vfc_fused_float_operations_software_implementation.inl
/// @brief Software implementation of Fused Multiply Add (FMA) functions.

#ifndef RB_VFC_FUSED_FLOAT_OPERATIONS_SOFTWARE_IMPLEMENTATION_INL_INCLUDED
#define RB_VFC_FUSED_FLOAT_OPERATIONS_SOFTWARE_IMPLEMENTATION_INL_INCLUDED

#include "vfc/core/vfc_metaprog.hpp"

namespace vfc
{    // namespace vfc opened

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_a_plus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        static_assert(RB_BUILD_SCA(), "This fallback solution is only allowed for the SCA build.");
        return f_a + f_b * f_c;
    }

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_a_minus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        static_assert(RB_BUILD_SCA(), "This fallback solution is only allowed for the SCA build.");
        return f_a - f_b * f_c;
    }

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_minus_a_minus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        static_assert(RB_BUILD_SCA(), "This fallback solution is only allowed for the SCA build.");
        return - f_a - f_b * f_c;
    }

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_bc_minus_a(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        static_assert(RB_BUILD_SCA(), "This fallback solution is only allowed for the SCA build.");
        return f_b * f_c - f_a;
    }

}    // namespace vfc closed

#endif // RB_VFC_FUSED_FLOAT_OPERATIONS_SOFTWARE_IMPLEMENTATION_INL_INCLUDED
