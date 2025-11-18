/*
 * Copyright (c) 2015 by Cadence Design Systems, Inc.  ALL RIGHTS RESERVED.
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
void Mat_Mul_128x128_IVP(float* Out, float* In1, float* In2)
{
  int row, col, k;
  float * __restrict fptrA;
  xb_vecN_2xf32 * __restrict pfvecB;
  xb_vecN_2xf32 * __restrict pfvecC, * __restrict pfvecC2;
  xb_vecN_2xf32 fvecTempA0,fvecTempB0;
  xb_vecN_2xf32 fvecTempSum0, fvecTempSum1, fvecTempSum2, fvecTempSum3, fvecTempSum4, fvecTempSum5, fvecTempSum6, fvecTempSum7;
  xb_vecN_2xf32 fvecRowB00, fvecRowB01, fvecRowB02, fvecRowB03, fvecRowB04, fvecRowB05, fvecRowB06, fvecRowB07;
  xb_vecN_2xf32 fvecRowB10, fvecRowB11, fvecRowB12, fvecRowB13, fvecRowB14, fvecRowB15, fvecRowB16, fvecRowB17;

  pfvecB = (xb_vecN_2xf32 *) In2;
  pfvecC = (xb_vecN_2xf32 *) Out;

  for (k = 0; k < ROW * STRIDE / 16; k++)
  {
    *pfvecC++ = 0;
  }

  fptrA = (float *) In1;

  for (col = 0; col < COL/2; col++)
  {
    fvecRowB00 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB01 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB02 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB03 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB04 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB05 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB06 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB07 = *((xb_vecN_2xf32 *) (pfvecB++));

    fvecRowB10 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB11 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB12 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB13 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB14 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB15 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB16 = *((xb_vecN_2xf32 *) (pfvecB++));
    fvecRowB17 = *((xb_vecN_2xf32 *) (pfvecB++));

    pfvecC  = (xb_vecN_2xf32 *) Out;
    pfvecC2 = (xb_vecN_2xf32 *) Out;

    for (row = 0; row < ROW; row++)
    {
      IVP_LSRN_2XF32_XP(fvecTempA0,fptrA, 4); //offset in bytes
      IVP_LSRN_2XF32_XP(fvecTempB0,fptrA, (STRIDE*4 - 4));

      IVP_LVN_2XF32_IP(fvecTempSum0, pfvecC, 64);
      IVP_MULAN_2XF32(fvecTempSum0, fvecTempA0, fvecRowB00);
      IVP_MULAN_2XF32(fvecTempSum0, fvecTempB0, fvecRowB10);
      IVP_SVN_2XF32_IP(fvecTempSum0, pfvecC2, 64);

      IVP_LVN_2XF32_IP(fvecTempSum1, pfvecC, 64);
      IVP_MULAN_2XF32(fvecTempSum1, fvecTempA0, fvecRowB01);
      IVP_MULAN_2XF32(fvecTempSum1, fvecTempB0, fvecRowB11);
      IVP_SVN_2XF32_IP(fvecTempSum1, pfvecC2, 64);

      IVP_LVN_2XF32_IP(fvecTempSum2, pfvecC, 64);
      IVP_MULAN_2XF32(fvecTempSum2, fvecTempA0, fvecRowB02);
      IVP_MULAN_2XF32(fvecTempSum2, fvecTempB0, fvecRowB12);
      IVP_SVN_2XF32_IP(fvecTempSum2, pfvecC2, 64);

      IVP_LVN_2XF32_IP(fvecTempSum3, pfvecC, 64);
      IVP_MULAN_2XF32(fvecTempSum3, fvecTempA0, fvecRowB03);
      IVP_MULAN_2XF32(fvecTempSum3, fvecTempB0, fvecRowB13);
      IVP_SVN_2XF32_IP(fvecTempSum3, pfvecC2, 64);

      IVP_LVN_2XF32_IP(fvecTempSum4, pfvecC, 64);
      IVP_MULAN_2XF32(fvecTempSum4, fvecTempA0, fvecRowB04);
      IVP_MULAN_2XF32(fvecTempSum4, fvecTempB0, fvecRowB14);
      IVP_SVN_2XF32_IP(fvecTempSum4, pfvecC2, 64);

      IVP_LVN_2XF32_IP(fvecTempSum5, pfvecC, 64);
      IVP_MULAN_2XF32(fvecTempSum5, fvecTempA0, fvecRowB05);
      IVP_MULAN_2XF32(fvecTempSum5, fvecTempB0, fvecRowB15);
      IVP_SVN_2XF32_IP(fvecTempSum5, pfvecC2, 64);

      IVP_LVN_2XF32_IP(fvecTempSum6, pfvecC, 64);
      IVP_MULAN_2XF32(fvecTempSum6, fvecTempA0, fvecRowB06);
      IVP_MULAN_2XF32(fvecTempSum6, fvecTempB0, fvecRowB16);
      IVP_SVN_2XF32_IP(fvecTempSum6, pfvecC2, 64);

      IVP_LVN_2XF32_IP(fvecTempSum7, pfvecC, 64);
      IVP_MULAN_2XF32(fvecTempSum7, fvecTempA0, fvecRowB07);
      IVP_MULAN_2XF32(fvecTempSum7, fvecTempB0, fvecRowB17);
      IVP_SVN_2XF32_IP(fvecTempSum7, pfvecC2, 64);

    }
#pragma no_reorder

    fptrA -= (ROW * STRIDE);
    fptrA+=2;
  }
  return;
}


void Mat_Mul_128x128_IVP_mod(float* Out, float* In1, float* In2)
{
  int row, col;
  float * __restrict fptrACur;
  float * __restrict fptrANxt;
  xb_vecN_2xf32 * __restrict pfvecB;
  xb_vecN_2xf32 * __restrict pfvecC;
  xb_vecN_2xf32 fvecTempACur,fvecTempANxt;
  xb_vecN_2xf32 fvecRowB0, fvecRowB1, fvecRowB2, fvecRowB3, fvecRowB4, fvecRowB5, fvecRowB6, fvecRowB7;

  xb_vecN_2xf32 fvecTempSumCur0 , fvecTempSumCur1 , fvecTempSumCur2 , fvecTempSumCur3 , fvecTempSumCur4 , fvecTempSumCur5 , fvecTempSumCur6 , fvecTempSumCur7 ;
  xb_vecN_2xf32 fvecTempSumNxt0 , fvecTempSumNxt1 , fvecTempSumNxt2 , fvecTempSumNxt3 , fvecTempSumNxt4 , fvecTempSumNxt5 , fvecTempSumNxt6 , fvecTempSumNxt7 ;

  pfvecC = (xb_vecN_2xf32 *) Out;

  fptrACur = (float *) In1;
  fptrANxt = (float *) In1 + STRIDE;

  for (col = 0; col < ROW/2; col++)
  {
	fvecTempSumCur0 = fvecTempSumCur1 = fvecTempSumCur2 = fvecTempSumCur3 = fvecTempSumCur4 = fvecTempSumCur5 = fvecTempSumCur6 = fvecTempSumCur7 = 0.0f;
	fvecTempSumNxt0 = fvecTempSumNxt1 = fvecTempSumNxt2 = fvecTempSumNxt3 = fvecTempSumNxt4 = fvecTempSumNxt5 = fvecTempSumNxt6 = fvecTempSumNxt7 = 0.0f;
    pfvecB = (xb_vecN_2xf32 *) In2;

    for (row = 0; row < COL; row++)
    {
      IVP_LSRN_2XF32_IP(fvecTempACur,fptrACur, 4); //offset in bytes
      IVP_LSRN_2XF32_IP(fvecTempANxt,fptrANxt, 4);

      IVP_LVN_2XF32_XP(fvecRowB0, pfvecB, 64);
      IVP_MULAN_2XF32(fvecTempSumCur0, fvecTempACur, fvecRowB0);
      IVP_MULAN_2XF32(fvecTempSumNxt0, fvecTempANxt, fvecRowB0);

      IVP_LVN_2XF32_XP(fvecRowB1, pfvecB, 64);
      IVP_MULAN_2XF32(fvecTempSumCur1, fvecTempACur, fvecRowB1);
      IVP_MULAN_2XF32(fvecTempSumNxt1, fvecTempANxt, fvecRowB1);

      IVP_LVN_2XF32_XP(fvecRowB2, pfvecB, 64);
      IVP_MULAN_2XF32(fvecTempSumCur2, fvecTempACur, fvecRowB2);
      IVP_MULAN_2XF32(fvecTempSumNxt2, fvecTempANxt, fvecRowB2);

      IVP_LVN_2XF32_XP(fvecRowB3, pfvecB, 64);
      IVP_MULAN_2XF32(fvecTempSumCur3, fvecTempACur, fvecRowB3);
      IVP_MULAN_2XF32(fvecTempSumNxt3, fvecTempANxt, fvecRowB3);

      IVP_LVN_2XF32_XP(fvecRowB4, pfvecB, 64);
      IVP_MULAN_2XF32(fvecTempSumCur4, fvecTempACur, fvecRowB4);
      IVP_MULAN_2XF32(fvecTempSumNxt4, fvecTempANxt, fvecRowB4);


      IVP_LVN_2XF32_XP(fvecRowB5, pfvecB, 64);
      IVP_MULAN_2XF32(fvecTempSumCur5, fvecTempACur, fvecRowB5);
      IVP_MULAN_2XF32(fvecTempSumNxt5, fvecTempANxt, fvecRowB5);

	  IVP_LVN_2XF32_XP(fvecRowB6, pfvecB, 64);
      IVP_MULAN_2XF32(fvecTempSumCur6, fvecTempACur, fvecRowB6);
      IVP_MULAN_2XF32(fvecTempSumNxt6, fvecTempANxt, fvecRowB6);

      IVP_LVN_2XF32_XP(fvecRowB7, pfvecB, 64);
      IVP_MULAN_2XF32(fvecTempSumCur7, fvecTempACur, fvecRowB7);
      IVP_MULAN_2XF32(fvecTempSumNxt7, fvecTempANxt, fvecRowB7);

    }

	fptrACur += STRIDE;
	fptrANxt += STRIDE;

    IVP_SVN_2XF32_XP(fvecTempSumCur0, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumCur1, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumCur2, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumCur3, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumCur4, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumCur5, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumCur6, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumCur7, pfvecC, 64);

    IVP_SVN_2XF32_XP(fvecTempSumNxt0, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumNxt1, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumNxt2, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumNxt3, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumNxt4, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumNxt5, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumNxt6, pfvecC, 64);
    IVP_SVN_2XF32_XP(fvecTempSumNxt7, pfvecC, 64);

  }
  return;
}

