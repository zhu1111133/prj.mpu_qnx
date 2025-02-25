/// @copyright (C) 2020 Robert Bosch GmbH.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// ---------------------------------------------------------------------------
/// @file rb_vfc_compat_types.h
/// @brief VFC compatibility types header for C
/// ---------------------------------------------------------------------------
/// List of authors
/// @author: Peter Hrenka (CC-DA/EAS1)
/// ------------------------------------------------------------------

#ifndef RB_VFC_COMPAT_TYPES_H_INCLUDED
#define RB_VFC_COMPAT_TYPES_H_INCLUDED

//=========================================================================
// DOXYGEN ADDTOGROUP vfc_group_c_compat
//-------------------------------------------------------------------------
//! @brief Typedef's based on the 1999 C Standard header <stdint.h>
//! @par Reference:
//!
//! The header rb_vfc_compat_types.h provides the typedef's useful for writing
//! portable code that requires certain integer widths.
//! Use it in preference to <stdint.h> for enhanced portability
//!
//! Following typedefs are provided by vfc:
//!
//! - vfc_int8_t
//! - vfc_uint8_t
//! - vfc_int16_t
//! - vfc_uint16_t
//! - vfc_int32_t
//! - vfc_uint32_t
//! - vfc_int64_t (optional)
//! - vfc_uint64_t (optional)
//! - vfc_float32_t
//! - vfc_float64_t
//!
//! The typedef vfc_int@#_t, with @# replaced by the width, designates a signed
//! integer type of exactly @# bits.\n
//! Similarly, the typedef vfc_uint@#_t designates and unsigned integer type of
//! exactly @# bits.
//!
//! As the VFC requires a C++11 environment we also require this
//! for this compatibility header.
//!
//=========================================================================

///////////////////////////////////////
// start with integral types 8..32bit
///////////////////////////////////////

#include <stdint.h>
#include <limits.h>

typedef int8_t  vfc_int8_t;
typedef int16_t vfc_int16_t;
typedef int32_t vfc_int32_t;

typedef uint8_t  vfc_uint8_t;
typedef uint16_t vfc_uint16_t;
typedef uint32_t vfc_uint32_t;

/// C style static asserts:
/// array types must have a positive size, so if something fails here
/// one of the bounds is broken
typedef vfc_int8_t assert_sizeof_int8_eq_1_t  [(1==sizeof(vfc_int8_t)  )?1:-1];
typedef vfc_int8_t assert_sizeof_uint8_eq_1_t [(1==sizeof(vfc_uint8_t) )?1:-1];
typedef vfc_int8_t assert_sizeof_int16_eq_2_t [(2==sizeof(vfc_int16_t) )?1:-1];
typedef vfc_int8_t assert_sizeof_uint16_eq_2_t[(2==sizeof(vfc_uint16_t))?1:-1];
typedef vfc_int8_t assert_sizeof_int32_eq_4_t [(4==sizeof(vfc_int32_t) )?1:-1];
typedef vfc_int8_t assert_sizeof_uint32_eq_4_t[(4==sizeof(vfc_uint32_t))?1:-1];

///////////////////////////////////////
// now 64bit
///////////////////////////////////////

typedef int64_t  vfc_int64_t;
typedef uint64_t vfc_uint64_t;

#if !defined(UINT64_MAX) || (UINT64_MAX != 18446744073709551615U)
    static_assert(false, "uint64 support not possible");
#endif
typedef vfc_int8_t assert_sizeof_int64_eq_8_t [(8==sizeof(vfc_int64_t ))?1:-1];
typedef vfc_int8_t assert_sizeof_uint64_eq_8_t[(8==sizeof(vfc_uint64_t))?1:-1];


///////////////////////////////////////
// floating point - assuming IEEE
///////////////////////////////////////

//! single-precision (32bit) floating point type.
//! @ingroup vfc_group_core_types
typedef    float    vfc_float32_t;

//! double-precision (64bit) floating point type.
//! @ingroup vfc_group_core_types
typedef    double   vfc_float64_t;

typedef vfc_int8_t assert_sizeof_float32_ge_4_t[(4<=sizeof(vfc_float32_t))?1:-1];
typedef vfc_int8_t assert_sizeof_float64_ge_8_t[(8<=sizeof(vfc_float64_t))?1:-1];

#endif //RB_VFC_COMPAT_TYPES_H_INCLUDED

//=============================================================================
