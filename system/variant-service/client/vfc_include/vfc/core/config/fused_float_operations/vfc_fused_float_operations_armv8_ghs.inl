/// @copyright Copyright (C) 2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file vfc/core/config/fused_float_operations/vfc_fused_float_operations_armv8_ghs.inl
/// @brief Implementation of Fused Multiply Add (FMA) functions for the armv8 architecture
/// with the Green Hills compiler.

#ifndef RB_VFC_FUSED_FLOAT_OPERATIONS_ARMV8_GHS_INL_INCLUDED
#define RB_VFC_FUSED_FLOAT_OPERATIONS_ARMV8_GHS_INL_INCLUDED

namespace vfc
{    // namespace vfc opened

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_a_plus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        vfc::attributes::SoftwareQualification::Asil_B();

        vfc::float32_t result;
        asm (
            "fmadd %[result], %[b], %[c], %[a]"
            : [result] "=f" (result)
            : [a] "0"(f_a), [b] "f" (f_b), [c] "f" (f_c)
        );
        return result;
    }

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_a_minus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        vfc::attributes::SoftwareQualification::Asil_B();

        vfc::float32_t result;
        asm (
            "fmsub %[result], %[b], %[c], %[a]"
            : [result] "=f" (result)
            : [a] "0"(f_a), [b] "f" (f_b), [c] "f" (f_c)
        );
        return result;
    }

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_minus_a_minus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        vfc::attributes::SoftwareQualification::Asil_B();

        vfc::float32_t result;
        asm (
            "fnmadd %[result], %[b], %[c], %[a]"
            : [result] "=f" (result)
            : [a] "0"(f_a), [b] "f" (f_b), [c] "f" (f_c)
        );
        return result;
    }

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_bc_minus_a(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        vfc::attributes::SoftwareQualification::Asil_B();

        vfc::float32_t result;
        asm (
            "fnmsub %[result], %[b], %[c], %[a]"
            : [result] "=f" (result)
            : [a] "0"(f_a), [b] "f" (f_b), [c] "f" (f_c)
        );
        return result;
    }

}    // namespace vfc closed

#endif // RB_VFC_FUSED_FLOAT_OPERATIONS_ARMV8_GHS_INL_INCLUDED
