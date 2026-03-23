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


#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "defines.h"

void create_random_mat(float *a, int row, int col, int stride)
{
  int x, y;
  for (y = 0; y < row; y++)
  {
    for (x = 0; x < col; x++)
    {
      a[y * stride + x] = (float) (rand_cmwc() % 100) / 20.0;
    }
  }
  return;
}

/* ***********************************************************************
 * FUNCTION: Mat_Mul_NxN_Ref()
 * DESCRIPTION: reference implementation of matrix multiply function (if VFPU is available)
 * INPUTS:
 *          float*  a
 *          float*  b
 *          int row
 *          int col
 *          int stride
 *
 * OUTPUTS:
 *          float*  c :
 ************************************************************************/
void Mat_Mul_NxN_Ref(float* c, float* a, float* b, int row, int col, int stride)
{
  int y, x, k;
  for (k = 0; k < row * stride; k++)
  {
    c[k] = 0;
  }

  for (y = 0; y < row; y++)
  {
    for (x = 0; x < col; x++)
    {
      for (k = 0; k < col; k++)
      {
        c[stride * y + x] += (a[stride * y + k] * b[stride * k + x]);
      }
    }
  }
  return;
}

int output_check(float* a, float* b, int row, int col, int stride)
{
#ifdef MATCH_REF
  printf("\nChecking IVP and REF with Accuracy upto 6 decimal places \n");
#else
  printf("\nChecking IVP and REF with Accuracy upto 3 decimal places \n");
#endif
  int y, x, count = 0;
  float diff;
  for (y = 0; y < row; y++)
  {
    for (x = 0; x < col; x++)
    {
      //diff = 100 * (a[stride * y + x] - b[stride * y + x]) / a[stride * y + x];
      diff = (a[stride * y + x] - b[stride * y + x]);
      diff = diff < 0 ? -diff : diff;
      //printf("at (%d,%d) REF = %10.8f, IVP = %10.8f, error = %10.8f \n", y, x, a[stride * y + x], b[stride * y + x], diff);
      if (diff >= ACCURACY)
      {
        printf("mismatch at (%d,%d) REF = %10.8f, IVP = %10.8f, error = %10.8f \n", y, x, a[stride * y + x], b[stride * y + x], diff);
        count++;
      }
    }
  }
  return(count);
}

int output_check_percentage(float* a, float* b, int row, int col, int stride)
{
  //printf("\nChecking IVP and REF with Accuracy of %f percentage \n", ACCURACY_PERCENT);
  maxErr = 0.0;
  avgErr = 0.0;
  int y, x, count = 0;
  float diff;
  for (y = 0; y < row; y++)
  {
    for (x = 0; x < col; x++)
    {
      diff    = 100 * (a[stride * y + x] - b[stride * y + x]) / a[stride * y + x];
      diff    = diff < 0 ? -diff : diff;
      avgErr += diff;
      maxErr  = diff > maxErr ? diff : maxErr;
      //printf("at (%d,%d) REF = %10.8f, IVP = %10.8f, error = %10.8f \n", y, x, a[stride * y + x], b[stride * y + x], diff);
      if (diff >= ACCURACY_PERCENT)
      {
        printf("mismatch at (%d,%d) REF = %10.8f, IVP = %10.8f, error = %10.8f \n", y, x, a[stride * y + x], b[stride * y + x], diff);
        count++;
#ifdef EARLY_EXIT
        return(count);
#endif
      }
    }
  }
  avgErr = avgErr / (row * col);
  return(count);
}

void print_matrix(float *In, int row, int col, int stride)
{
  int x, y;
  printf("\n");
  for (y = 0; y < row; y++)
  {
    for (x = 0; x < col; x++)
    {
      printf("%6.3f, ", In[y * stride + x]);
    }
    printf(";\n");
  }
  return;
}

