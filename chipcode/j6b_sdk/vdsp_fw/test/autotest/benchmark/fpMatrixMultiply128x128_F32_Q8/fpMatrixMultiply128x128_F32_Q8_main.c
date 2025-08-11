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

/* *****************************************************************************
 * FILE:  main.c
 *
 * DESCRIPTION:
 *
 *    This file contains validation routine for matrix multiplication algorithm(s)
 *
 * ****************************************************************************/

#include "hb_vdsp_log.h"
#include "hb_vdsp_common.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#if defined(__XTENSA__)
#include <sys/times.h>
#include <xtensa/xos.h>
#include <xtensa/sim.h>
#include "xt_ivpn_plus.h"
#include <xtensa/tie/xt_misc.h>
#endif
#include "defines.h"

//#undef printf
//#define printf DSP_INFO

float ALIGN(2*XCHAL_VISION_SIMD16) MatA[ROW * STRIDE] _LOCAL_DRAM0_;
float ALIGN(2*XCHAL_VISION_SIMD16) MatB[ROW * STRIDE] _LOCAL_DRAM1_;
float ALIGN(2*XCHAL_VISION_SIMD16) MatC[ROW * STRIDE] _LOCAL_DRAM0_;
float ALIGN(2*XCHAL_VISION_SIMD16) MatD[ROW * STRIDE];

int16_t MatBuff[ROW * STRIDE] _LOCAL_DRAM1_;

#define OUTPUT_CHECK

float maxErr = 0.0;
float avgErr = 0.0;

#ifdef MODE_SWITCH_DISABLE
#define xt_iss_switch_mode(a)
#endif

typedef void(*vdsp_loading_ctrl)(int32_t *params);

static bool test_done = false;

int fpMatrixMultiply128x128_F32_Q8_main(int argc, char **argv, int32_t *params)
{
#if (XCHAL_HAVE_VISION_SP_VFPU==1)
  USER_DEFINED_HOOKS_STOP();
  float *pA, *pB, *pC, *pD;
  int flag = 0, checkAll;

  int start, stop, totaltime = 0, totalTimeManual = 0, overhead = 0;
  int runCnt = 0;
  float totalTimeManualSum = 0;
  vdsp_loading_ctrl loading_ctrl = (vdsp_loading_ctrl)params[1];

begin:
  if (loading_ctrl) {
    loading_ctrl(params);
  }
  init_rand(20);

#if defined(__XTENSA__)
  xt_iss_switch_mode(XT_ISS_CYCLE_ACCURATE);
  TIME_STAMP(start);
  TIME_STAMP(stop);
  xt_iss_switch_mode(XT_ISS_FUNCTIONAL);
  overhead = stop - start;
#endif
  //##### Creating Random Matrices A and B
  pA = MatA; pB = MatB; pC = MatC; pD = MatD;
  create_random_mat(pA, ROW, COL, STRIDE);
  create_random_mat(pB, ROW, COL, STRIDE);

  //##### Run Reference code for matrix multiply ####//
  Mat_Mul_NxN_Ref(pD, pA, pB, ROW, COL, STRIDE);

  //##### Run IVP code for matrix multiply ####//
  USER_DEFINED_HOOKS_START();
  TIME_STAMP(start);
  Mat_Mul_128x128_IVP_mod(pC, pA, pB);
  TIME_STAMP(stop);
  USER_DEFINED_HOOKS_STOP();
  totaltime       = (stop - start - overhead);
  totalTimeManual = totaltime;
  pC              = MatC; pD = MatD;
  //flag = output_check(pD, pC, ROW, COL, STRIDE);
  flag = output_check_percentage(pD, pC, ROW, COL, STRIDE);
  runCnt++;
  totalTimeManualSum += totalTimeManual;
  if (!test_done) {
    goto begin;
  }
  printf("runCnt: %d\n", runCnt);

  printf("Average percentage error : %f\n", avgErr);
  printf("Maximum percentage error : %f\n", maxErr);

  checkAll = flag;
  if (flag)
  {
    printf("fpMatrixMultiply128x128_F32\tMat_Mul_128x128_IVP(ManualVectorized)\t%f\tCPP\tFAIL\n\n", (float) totalTimeManualSum / (ROW * COL * 1.0));
  }
  else
  {
    printf("fpMatrixMultiply128x128_F32\tMat_Mul_128x128_IVP(ManualVectorized)\t%f\tCPP\tPASS\n\n", (float) totalTimeManualSum / (ROW * COL * 1.0));
  }

  if (!checkAll)
  {
    printf("\nfpMatrixMultiply128x128_F32\tivp_perf\tPASS\t%f\n", (float) totalTimeManualSum);
  }
  else
  {
    printf("\nfpMatrixMultiply128x128_F32\tivp_perf\tFAIL\t%f\n", (float) totalTimeManualSum);
  }
#else //(XCHAL_HAVE_VISION_SP_VFPU==1)
  printf("\nNeed 'Single Precision Vector Floating Point Package' enabled in your Vision DSP configuration, exiting ...\n");
#endif //(XCHAL_HAVE_VISION_SP_VFPU==1)

  printf("FMAC mode flops %f\n", (float)(128*128*128*2)/((float)(totalTimeManualSum/runCnt)*1000000000/(float)CUR_FREQUENCY));

  return(0);
}

static int32_t fpMatrixMultiply128x128_F32_Q8_test_func(void *params, int32_t unused)
{
  return fpMatrixMultiply128x128_F32_Q8_main(0, NULL, params);
}

struct rpmsg_handle_t;
typedef struct rpmsg_handle_t rpmsg_handle;
int32_t fpMatrixMultiply128x128_F32_Q8_test(rpmsg_handle *handle_test, int32_t *params)
{
  int32_t ret = 0;
  int32_t timeout = params[0];
  const char* thread_name = "fpMatrixMultiply128x128_F32";
  uint32_t stack_size = HB_THREAD_STACK_SIZE_1;
  uint8_t *task_stack = malloc(stack_size);
  XosThread tcb;

  if (NULL == task_stack) {
    printf("alloc task(%s) stack failed\n", thread_name);
    return -1;
  }

  ret = xos_thread_create(&tcb, 0, fpMatrixMultiply128x128_F32_Q8_test_func, params, thread_name,
    task_stack, stack_size, 6 /*THREAD_PRIO*/, 0, 0);
  if (ret == XOS_OK) {
    test_done = false;
    xos_thread_sleep_msec(timeout);
    test_done = true;
    xos_thread_join(&tcb, NULL);
  }

  free(task_stack);

  return ret;
}
