/// @copyright Copyright (C) 2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file vfc/core/config/fused_float_operations/vfc_fused_float_operations_armv7_gcc_armclang.inl
/// @brief Implementation of Fused Multiply Add (FMA) functions for the armv7 architecture
/// with the gcc and armclang compilers.

#ifndef RB_VFC_FUSED_FLOAT_OPERATIONS_ARMV7_GCC_ARMCLANG_INL_INCLUDED
#define RB_VFC_FUSED_FLOAT_OPERATIONS_ARMV7_GCC_ARMCLANG_INL_INCLUDED

namespace vfc
{    // namespace vfc opened

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_a_plus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        vfc::attributes::SoftwareQualification::Asil_B();

        asm (
            "vfma.f32 %[result], %[input1], %[input2]"
            : [result] "+w" (f_a)
            : [input1] "w" (f_b), [input2] "w" (f_c)
        );
        return f_a;
    }

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_a_minus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        vfc::attributes::SoftwareQualification::Asil_B();

        asm (
            "vfms.f32 %[result], %[input1], %[input2]"
            : [result] "+w" (f_a)
            : [input1] "w" (f_b), [input2] "w" (f_c)
        );
        return f_a;
    }

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_minus_a_minus_bc(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        vfc::attributes::SoftwareQualification::Asil_B();

        asm (
            "vfnma.f32 %[result], %[input1], %[input2]"
            : [result] "+w" (f_a)
            : [input1] "w" (f_b), [input2] "w" (f_c)
        );
        return f_a;
    }

    VFC_DECL_FORCEINLINE
    vfc::float32_t fused_bc_minus_a(vfc::float32_t f_a, const vfc::float32_t f_b, const vfc::float32_t f_c)
    {
        vfc::attributes::SoftwareQualification::Asil_B();

        asm (
            "vfnms.f32 %[result], %[input1], %[input2]"
            : [result] "+w" (f_a)
            : [input1] "w" (f_b), [input2] "w" (f_c)
        );
        return f_a;
    }

}    // namespace vfc closed

#endif // RB_VFC_FUSED_FLOAT_OPERATIONS_ARMV7_GCC_ARMCLANG_INL_INCLUDED
