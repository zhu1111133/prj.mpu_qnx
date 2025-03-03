/*
 * Copyright (c) 2019, Chips&Media
 * All rights reserved.
 * 
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 
 * 1. Redistributions of source code must retain the above copyright notice, this
 * list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 * this list of conditions and the following disclaimer in the documentation
 * and/or other materials provided with the distribution.
 * 
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#ifndef __CONFIG_H__
#define __CONFIG_H__

#if defined(_WIN32) || defined(__WIN32__) || defined(_WIN64) || defined(WIN32) || defined(__MINGW32__)
#	define PLATFORM_WIN32
#elif defined(linux) || defined(__linux) || defined(ANDROID)
#	define PLATFORM_LINUX
#elif defined(unix) || defined(__unix)
#define PLATFORM_QNX
#else
#	define PLATFORM_NON_OS
#endif

#if defined(_MSC_VER)
#	include <windows.h>
#	define inline _inline
#elif defined(__GNUC__)
#elif defined(__ARMCC__)
#else
#error "Unknown compiler."
#endif

#define API_VERSION_MAJOR       5
#define API_VERSION_MINOR       5
#define API_VERSION_PATCH       68
#define API_VERSION             ((API_VERSION_MAJOR<<16) | (API_VERSION_MINOR<<8) | API_VERSION_PATCH)

#define DEFAULT_HARDWARE_FREQUENCY 544000000
#if defined(J6)
#define VPU_HARDWARE_FREQUENCY 666666666
#define JPU_HARDWARE_FREQUENCY 800000000
#else
#define VPU_HARDWARE_FREQUENCY 544000000
#define JPU_HARDWARE_FREQUENCY 544000000
#endif

#if defined(PLATFORM_NON_OS) || defined (ANDROID) || defined(MFHMFT_EXPORTS) || defined(PLATFORM_QNX) || defined(CNM_SIM_PLATFORM)
//#define SUPPORT_FFMPEG_DEMUX
#else
#define SUPPORT_FFMPEG_DEMUX
#endif

//------------------------------------------------------------------------------
// COMMON
//------------------------------------------------------------------------------
#define SUPPORT_MULTI_INST_INTR // qnx patch temp.

#if defined(linux) || defined(__linux) || defined(ANDROID) || defined(CNM_FPGA_HAPS_INTERFACE)
// #define SUPPORT_MULTI_INST_INTR
#endif
#if defined(CNM_FPGA_HAPS_INTERFACE) || defined(CNM_FPGA_SIM_PLATFORM)
#else
#if defined(linux) || defined(__linux) || defined(ANDROID)
#define SUPPORT_INTERRUPT
#endif
#endif

#define SUPPORT_SET_PRIORITY_FOR_COMMAND

// do not define BIT_CODE_FILE_PATH in case of multiple product support. because wave410 and coda980 has different firmware binary format.
#define CORE_0_BIT_CODE_FILE_PATH   "cezzane.bin"     // for wave420
#define CORE_1_BIT_CODE_FILE_PATH   "coda980.out"     // for coda980
#define CORE_2_BIT_CODE_FILE_PATH   "pissarro.bin"    // for wave412
#define CORE_3_BIT_CODE_FILE_PATH   "michelangel.bin" // for wave410
#define CORE_4_BIT_CODE_FILE_PATH   "coda960.out"     // for coda960
#define CORE_5_BIT_CODE_FILE_PATH   "monet.bin"       // for wave420L
#define CORE_6_BIT_CODE_FILE_PATH   "chagall.bin"	// for wave521
#define CORE_7_BIT_CODE_FILE_PATH "vincent.bin"	// for wave517

//------------------------------------------------------------------------------
// OMX
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// WAVE521C
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// WAVE511
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// WAVE517
//------------------------------------------------------------------------------

//#define SUPPORT_SW_UART
//#define SUPPORT_SW_UART_V2    // WAVE511 or WAVE521C
// #define SUPPORT_SW_UART_ON_NONOS
#ifdef SUPPORT_SW_UART_ON_NONOS
    #if defined(SUPPORT_SW_UART) || defined(SUPPORT_SW_UART_V2)
    #else
    #error "SUPPORT_SW_UART_ON_NONOS define needs (#if defined(SUPPORT_SW_UART_V2) || defined(SUPPORT_SW_UART))"
    #endif
    #undef SUPPORT_MULTI_INST_INTR
    #undef SUPPORT_INTERRUPT
#endif


// #define USE_MUTEX_IN_KERNEL_SPACE
#if defined(__linux__)
#define JPU_USE_MUTEX_IN_KERNEL_SPACE
#else
#define USE_SHARE_SEM_BT_KERNEL_AND_USER
#define JPU_USE_SHARE_SEM_BT_KERNEL_AND_USER
#endif

#define CUSTOMER_TEST_WRITE_ENDIAN_IN_ASIC

//#define USE_SHARE_SEM_BT_KERNEL_AND_USER
#define SUPPORT_WAVE4ENC_SLICE_INTERRUPT
#define SUPPORT_ROI_MIN_MAX_QP
#define SUPPORT_RESET_GOP_INTRA_PERIOD


#define ENV_JPU_DEC_OUT_CACHE_NO_INVALIDATE "JPU_DECODE_OUT_CACHE_NO_INVALIDATE"
#define ENV_JPU_ENC_OUT_CACHE_NO_INVALIDATE "JPU_ENCODE_OUT_CACHE_NO_INVALIDATE"
#define ENV_LIBMM_FM_PATH "LIBMM_FM_PATH"
#define ENV_HB_MM_COM_WORK_MODE "HB_MM_COM_WORK_MODE"
#define ENV_VPU_DEC_OUT_CACHE_NO_INVALIDATE "VPU_DECODE_OUT_CACHE_NO_INVALIDATE"
#define ENV_VPU_ENC_OUT_CACHE_NO_INVALIDATE "VPU_ENCODE_OUT_CACHE_NO_INVALIDATE"
#define ENV_VPU_ENC_INPUT_FILE_PATH "VPU_ENC_INPUT_FILE_PATH"
#define ENV_VPU_DEC_INPUT_FILE_PATH "VPU_DEC_INPUT_FILE_PATH"
#define ENV_JPU_ENC_INPUT_FILE_PATH "JPU_ENC_INPUT_FILE_PATH"
#define ENV_JPU_DEC_INPUT_FILE_PATH "JPU_DEC_INPUT_FILE_PATH"
#ifdef CONFIG_HOBOT_CODEC_PAC
#define ENV_CODEC_PAC_BUS_ID "HOBOT_PAC_BUS_ID"
#endif
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
#define ENV_VPU_SET_COMMAND_PRIORITY "VPU_SET_COMMAND_PRIORITY"
#endif

#endif /* __CONFIG_H__ */
