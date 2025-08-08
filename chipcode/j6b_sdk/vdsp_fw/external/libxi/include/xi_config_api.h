/*
 * Copyright (c) 2013 - 2023 Cadence Design Systems, Inc. ALL RIGHTS RESERVED.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */


#ifndef XI_CONFIG_API_H__
#define XI_CONFIG_API_H__

#include "xi_version.h"

#ifdef __XTENSA__
#include <xtensa/config/core-isa.h>
#else
#include "cstub_dummy.h"
#endif

#ifndef __XTENSA__
    #ifdef __cplusplus
            #define restrict 
    #endif
    #ifndef XCHAL_NUM_DATARAM
        #define XCHAL_NUM_DATARAM 2
    #endif
#endif

#if !defined(__XTENSA__) 
//#define XV_EMULATE_DMA
#endif

// #define XI_EMULATE_LOCAL_RAM 0
#ifndef XI_EMULATE_LOCAL_RAM
#  define XI_EMULATE_LOCAL_RAM 1
#endif

/* XI Library API qualifiers */

#if defined(XI_EMULATE_LOCAL_RAM) && defined(__XTENSA__)
#if XCHAL_NUM_DATARAM == 2
#  define XI_LOCAL_RAM0__ __attribute__((section(".dram0.data")))
#  define XI_LOCAL_RAM1__ __attribute__((section(".dram1.data")))
#elif XCHAL_NUM_DATARAM == 1
#  define XI_LOCAL_RAM0__ __attribute__((section(".dram0.data")))
#endif
#  define XI_LOCAL_IRAM__ __attribute__((section(".iram0.text")))
#else
#  define XI_LOCAL_RAM0__
#  define XI_LOCAL_RAM1__
#  define XI_LOCAL_IRAM__
#endif

#ifndef REF_C_MODEL
#if defined __GNUC__ && __GNUC__ >= 4
#  define XI_EXPORTS__ __attribute__((visibility ("default")))
#elif defined(_MSC_VER)
#  if defined(XI_CREATE_SHARED_LIBRARY)
#    define XI_EXPORTS__ __declspec(dllexport)
#  else
#    define XI_EXPORTS__ __declspec(dllimport)
#  endif
#else
#  define XI_EXPORTS__
#endif
#else //#REF_C_MODEL
#if defined __GNUC__ && __GNUC__ >= 4
#  define XI_EXPORTS__ __attribute__((visibility ("default")))
#else
#  define XI_EXPORTS__
#endif
#endif

#ifdef __cplusplus
#  define XI_EXTERN_C__ extern "C"
#else
#  define XI_EXTERN_C__ extern
#endif

#ifdef __cplusplus
#  define XI_DEFAULT(value) =(value)
#else
#  define XI_DEFAULT(value)
#endif

#define XI_API__ XI_EXTERN_C__ XI_EXPORTS__

/* data alignment */

#ifndef XI_KEYPOINT_ALIGNMENT
#    define XI_KEYPOINT_ALIGNMENT 1 // can be changed to support 32B alignment for xi_keypoint
#endif

/* error check levels */

/* do not check arguments for errors (dangerous) Donot use for safety products*/
#define XI_ERROR_LEVEL_NO_ERROR                     0
/* return corresponding error code on error without any processing (recommended)*/
#define XI_ERROR_LEVEL_RETURN_ON_ERROR              1
/* print error message to stdout and return without any processing */
#define XI_ERROR_LEVEL_PRINT_ON_ERROR               2

#ifndef XI_ERROR_LEVEL
#  define XI_ERROR_LEVEL XI_ERROR_LEVEL_RETURN_ON_ERROR
#endif

#endif  //XI_CONFIG_API_H__
