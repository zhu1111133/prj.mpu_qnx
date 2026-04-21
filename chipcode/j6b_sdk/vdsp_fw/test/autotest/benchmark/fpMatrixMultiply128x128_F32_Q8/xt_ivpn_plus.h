/*
 * Copyright (c) 2021 by Cadence Design Systems, Inc.  ALL RIGHTS RESERVED.
 * These coded instructions, statements, and computer programs are the
 * copyrighted works and confidential proprietary information of
 * Cadence Design Systems Inc.  They may be adapted and modified by bona fide
 * purchasers for internal use, but neither the original nor any adapted
 * or modified version may be disclosed or distributed to third parties
 * in any manner, medium, or form, in whole or in part, without the prior
 * written consent of Cadence Design Systems Inc.  This software and its
 * derivatives are to be executed solely on products incorporating a Cadence
 * Design Systems processor.
 */

#ifndef __XT_IVPN_PLUS_H__
#define __XT_IVPN_PLUS_H__

#include <xtensa/tie/xt_ivpn.h>
#include <xtensa/config/core-isa.h>

#define XCHAL_IVP2N_SIMD_WIDTH   (2 * XCHAL_IVPN_SIMD_WIDTH)
#define XCHAL_IVPN_2_SIMD_WIDTH  (XCHAL_IVPN_SIMD_WIDTH >> 1)

// use fast recips
#ifdef IVP_RECIPQLIN_2XF32
#undef IVP_RECIPN_2XF32
#undef XT_RECIP_S
#undef IVP_RECIPN_2XF32T

#define IVP_RECIPN_2XF32   IVP_RECIPQLIN_2XF32
#define XT_RECIP_S         RECIPQLI_S
#define IVP_RECIPN_2XF32T  IVP_RECIPQLIN_2XF32T

#endif

#endif  //__XT_IVPN_PLUS_H__
