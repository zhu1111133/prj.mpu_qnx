/// @copyright Copyright (C) 2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file vfc/core/vfc_fused_float_operations.inl
/// @brief Implementation of the Fused Multiply Add (FMA) functions.

#ifndef RB_VFC_FUSED_FLOAT_OPERATIONS_INL_INCLUDED
#define RB_VFC_FUSED_FLOAT_OPERATIONS_INL_INCLUDED

#if RB_BUILD_SCA()

    #include "vfc/core/config/fused_float_operations/vfc_fused_float_operations_software_implementation.inl"

// Implementation of FMA instructions for ArmV7 architecture with gcc and armclang compilers
#elif (defined(__ARM_ARCH_7__) || \
       defined(__ARM_ARCH_7A__) || \
       defined(__ARM_ARCH_7R__) || \
       defined(__ARM_ARCH_7M__) || \
       defined(__ARM_ARCH_7S__)) && defined(__ARM_FEATURE_FMA)

    #include "vfc/core/config/fused_float_operations/vfc_fused_float_operations_armv7_gcc_armclang.inl"

// Implementation of FMA instructions for ArmV7 architecture with Green Hills compiler
#elif defined(__ARM__) && defined(__ghs__)

    #include "vfc/core/config/fused_float_operations/vfc_fused_float_operations_armv7_ghs.inl"

// Implementation of FMA instructions for ArmV8 architecture with Green Hills compiler
#elif defined(__ARM64__) && defined(__ghs__)

    #include "vfc/core/config/fused_float_operations/vfc_fused_float_operations_armv8_ghs.inl"

// Implementation of FMA instructions for ArmV8 architecture with gcc and armclang compilers
#elif defined(__aarch64__) && !defined(__ARM64__) && defined(__ARM_FEATURE_FMA)

    #include "vfc/core/config/fused_float_operations/vfc_fused_float_operations_armv8_gcc_armclang.inl"

// Implementation of FMA instructions for aurix tricore architecture with Green Hills compiler
#elif defined(__Tricore) && defined(__ghs__) && !(defined(__NoFloat__) || defined(__SoftwareFloat__))

    #include "vfc/core/config/fused_float_operations/vfc_fused_float_operations_tricore.inl"

// Implementation of FMA instructions for Intel and AMD CPUs with gcc, clang and MSVC compilers
#elif (defined(__x86_64__) && (defined(__FMA__) || defined(__FMA4__))) || \
      (defined(_M_X64) && (defined(__AVX2__) || defined(__FMA__) || defined(__FMA4__)))


    #include "vfc/core/config/fused_float_operations/vfc_fused_float_operations_x86_64.inl"

#else

    #define VFC_USES_FUSED_FLOAT_OPERATIONS() false

#endif

#ifndef VFC_USES_FUSED_FLOAT_OPERATIONS
    #define VFC_USES_FUSED_FLOAT_OPERATIONS() true
#endif

#endif // RB_VFC_FUSED_FLOAT_OPERATIONS_INL_INCLUDED
