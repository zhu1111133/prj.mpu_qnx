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

/* *****************************************************************************
 * FILE:  defines.h
 *
 * DESCRIPTION:
 *
 *    This file contains prototype definitions of structures and Macros related to
 *    matrix multiply vectorization routines that are being used/accessed in other project files
 *
 * ****************************************************************************/

#ifndef _DEFINES_H__
#define _DEFINES_H__

#include <xtensa/tie/xt_timer.h>
#if defined(__XTENSA__)
#include <xtensa/xt_profiling.h>
#include <xtensa/sim.h>
#endif
#include "xt_ivpn_plus.h"
#include <xtensa/tie/xt_misc.h>


//#define MATCH_REF

#ifdef MATCH_REF
#define ACCURACY  0.000001f
#else
#define ACCURACY  0.001f
#endif

#ifdef USE_F16
#define ACCURACY_PERCENT  0.56f
#else
#define ACCURACY_PERCENT  0.0001f
#endif

extern float MatA[];
extern float MatB[];
extern float MatC[];
extern float MatD[];

extern int16_t MatA_Shr[];
extern int16_t MatB_Shr[];
extern int16_t MatC_Shr[];

extern float maxErr;
extern float avgErr;

#define ROW     128
#define COL     128
#define STRIDE  128


void init_rand(uint32_t x);
void Mat_Mul_NxN_Ref(float* c, float* a, float* b, int row, int col, int stride);
void create_random_mat(float *a, int row, int col, int stride);
void Mat_Mul_128x128_IVP(float* c, float* a, float* b);
void Mat_Mul_128x128_IVP_mod(float* Out, float* In1, float* In2);
int output_check(float* a, float* b, int row, int col, int stride);
void Mat_Mul_NxN_Auto(float* __restrict c, float* __restrict a, float* __restrict b);
uint32_t rand_cmwc(void);
int output_check_percentage(float* a, float* b, int row, int col, int stride);

#if defined(__XTENSA__) || defined(GCC)
#define ALIGN(x)  __attribute__((aligned(x)))
#define ALIGN16  __attribute__((aligned(16)))
#define ALIGN32  __attribute__((aligned(32)))
#define ALIGN64  __attribute__((aligned(64)))
#else
#define ALIGN(x)  _declspec(align(x))
#define ALIGN16  _declspec(align(16))
#define ALIGN32  _declspec(align(32))
#define ALIGN64  _declspec(align(64))
#define __restrict
#endif

#if defined(__XTENSA__)
#if (XCHAL_DATARAM0_PADDR < XCHAL_DATARAM1_PADDR)
    //Means stack is in dram1
#define _LOCAL_DRAM0_  __attribute__((aligned(64), section(".dram0.data")))
#define _LOCAL_DRAM1_  __attribute__((aligned(64), section(".dram1.data")))
#else
     //Means stack is in dram0
#define _LOCAL_DRAM0_  __attribute__((aligned(64), section(".dram1.data")))
#define _LOCAL_DRAM1_  __attribute__((aligned(64), section(".dram0.data")))
#endif
#else
#define _LOCAL_DRAM0_
#define _LOCAL_DRAM1_
#endif


#if defined(__XTENSA__)
#define TIME_STAMP(cyc_cnt)    \
  {                            \
    cyc_cnt = XT_RSR_CCOUNT(); \
  }

#ifdef MODE_SWITCH_DISABLE
#define xt_iss_switch_mode(a)
#endif

#define USER_DEFINED_HOOKS_START()                  \
  {                                                 \
    xt_iss_switch_mode(XT_ISS_CYCLE_ACCURATE);      \
    \
    xt_iss_trace_level(3);                          \
    xt_iss_client_command("all", "enable"); \
  }

#define USER_DEFINED_HOOKS_STOP()                    \
  {                                                  \
    xt_iss_switch_mode(XT_ISS_FUNCTIONAL);           \
    \
    xt_iss_trace_level(0);                           \
    xt_iss_client_command("all", "disable"); \
  }

#else //__XTENSA__
#define TIME_STAMP(cyc_cnt)    \
  {                            \
    cyc_cnt = 0;               \
  }

#define USER_DEFINED_HOOKS_START()

#define USER_DEFINED_HOOKS_STOP()

#endif //__XTENSA__
#endif /*  */
