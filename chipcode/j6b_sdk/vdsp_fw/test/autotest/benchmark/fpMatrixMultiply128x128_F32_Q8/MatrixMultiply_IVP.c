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

/***********************************************************
* File: MatrixMultiply_IVP.c
* Description:
* auto-vectorized matrix multiplication functions
***********************************************************/


#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include "xt_ivpn_plus.h"
#include "defines.h"

/* ***********************************************************************
 * FUNCTION: Mat_Mul_112x112_IVP()
 * DESCRIPTION: manual-vectorized matrix multiply function (if VFPU is available)
 * INPUTS:
 *          float* __restrict In1
 *          float* __restrict In2
 *
 * OUTPUTS:
 *          float* __restrict out :
 ************************************************************************/
#if (XCHAL_HAVE_VISION_SP_VFPU==1)

void Mat_Mul_128x128_IVP_mod(float* Out, float* In1, float* In2)
{
  int row, col;
  float * __restrict fptrACur;
  float * __restrict fptrANxt;
  xb_vecN_2xf32 * __restrict pfvecB;
  xb_vecN_2xf32 * __restrict pfvecC;
  xb_vecN_2xf32 fvecTempACur, fvecTempANxt;
  xb_vecN_2xf32 fvecRowB0, fvecRowB1, fvecRowB2, fvecRowB3;

  xb_vecN_2xf32 fvecTempSumCur0, fvecTempSumCur1, fvecTempSumCur2, fvecTempSumCur3;
  xb_vecN_2xf32 fvecTempSumNxt0, fvecTempSumNxt1, fvecTempSumNxt2, fvecTempSumNxt3;

  pfvecC = (xb_vecN_2xf32 *) Out;

  fptrACur = (float *) In1;
  fptrANxt = (float *) In1 + STRIDE;

  for (col = 0; col < ROW / 2; col++)
  {
    fvecTempSumCur0 = fvecTempSumCur1 = fvecTempSumCur2 = fvecTempSumCur3 = 0.0f;
    fvecTempSumNxt0 = fvecTempSumNxt1 = fvecTempSumNxt2 = fvecTempSumNxt3 = 0.0f;
    pfvecB          = (xb_vecN_2xf32 *) In2;

    for (row = 0; row < COL; row++)
    {
      IVP_LSRN_2XF32_IP(fvecTempACur, fptrACur, 4);  //offset in bytes
      IVP_LSRN_2XF32_IP(fvecTempANxt, fptrANxt, 4);

      IVP_LVN_2XF32_XP(fvecRowB0, pfvecB, XCHAL_IVP2N_SIMD_WIDTH);
      IVP_MULAN_2XF32(fvecTempSumCur0, fvecTempACur, fvecRowB0);
      IVP_MULAN_2XF32(fvecTempSumNxt0, fvecTempANxt, fvecRowB0);

      IVP_LVN_2XF32_XP(fvecRowB1, pfvecB, XCHAL_IVP2N_SIMD_WIDTH);
      IVP_MULAN_2XF32(fvecTempSumCur1, fvecTempACur, fvecRowB1);
      IVP_MULAN_2XF32(fvecTempSumNxt1, fvecTempANxt, fvecRowB1);

      IVP_LVN_2XF32_XP(fvecRowB2, pfvecB, XCHAL_IVP2N_SIMD_WIDTH);
      IVP_MULAN_2XF32(fvecTempSumCur2, fvecTempACur, fvecRowB2);
      IVP_MULAN_2XF32(fvecTempSumNxt2, fvecTempANxt, fvecRowB2);

      IVP_LVN_2XF32_XP(fvecRowB3, pfvecB, XCHAL_IVP2N_SIMD_WIDTH);
      IVP_MULAN_2XF32(fvecTempSumCur3, fvecTempACur, fvecRowB3);
      IVP_MULAN_2XF32(fvecTempSumNxt3, fvecTempANxt, fvecRowB3);
    }

    fptrACur += STRIDE;
    fptrANxt += STRIDE;

    IVP_SVN_2XF32_XP(fvecTempSumCur0, pfvecC, XCHAL_IVP2N_SIMD_WIDTH);
    IVP_SVN_2XF32_XP(fvecTempSumCur1, pfvecC, XCHAL_IVP2N_SIMD_WIDTH);
    IVP_SVN_2XF32_XP(fvecTempSumCur2, pfvecC, XCHAL_IVP2N_SIMD_WIDTH);
    IVP_SVN_2XF32_XP(fvecTempSumCur3, pfvecC, XCHAL_IVP2N_SIMD_WIDTH);

    IVP_SVN_2XF32_XP(fvecTempSumNxt0, pfvecC, XCHAL_IVP2N_SIMD_WIDTH);
    IVP_SVN_2XF32_XP(fvecTempSumNxt1, pfvecC, XCHAL_IVP2N_SIMD_WIDTH);
    IVP_SVN_2XF32_XP(fvecTempSumNxt2, pfvecC, XCHAL_IVP2N_SIMD_WIDTH);
    IVP_SVN_2XF32_XP(fvecTempSumNxt3, pfvecC, XCHAL_IVP2N_SIMD_WIDTH);
  }
  return;
}
#endif //(XCHAL_HAVE_VISION_SP_VFPU==1)

