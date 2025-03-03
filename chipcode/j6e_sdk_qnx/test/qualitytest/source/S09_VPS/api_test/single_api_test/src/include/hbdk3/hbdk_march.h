
// clang-format off
// @formatter:off
//===----- hbdk_march.h - Runtime definition and helper function ---*- C -*-===//
// Automatically generated. DO NOT EDIT
//
//                     The HBDK Compiler Infrastructure
//
// This file is subject to the terms and conditions defined in file
// 'LICENSE.txt', which is part of this source code package.
//
//===-----------------------------------------------------------------------===//

#ifndef HBDK_MARCH_H_
#define HBDK_MARCH_H_
#pragma once

#include "hbdk_config.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HBRT_MARCH_NAME_LENGTH (3U)

#define HBRT_MAGIC_HEADER_SIZE (16U)

typedef enum {
#ifdef __cplusplus
  HBRT_MARCH_UNKNOWN = (static_cast<unsigned>('?') << 0U) + (static_cast<unsigned>('?') << 8U) + (static_cast<unsigned>('?') << 16U),
#else
  HBRT_MARCH_UNKNOWN = ((unsigned)('?') << 0U) + ((unsigned)('?') << 8U) + ((unsigned)('?') << 16U),
#endif
#ifdef __cplusplus
  HBRT_MARCH_P1 = (static_cast<unsigned>('P') << 0U) + (static_cast<unsigned>('1') << 8U) + (static_cast<unsigned>(' ') << 16U),
#else
  HBRT_MARCH_P1 = ((unsigned)('P') << 0U) + ((unsigned)('1') << 8U) + ((unsigned)(' ') << 16U),
#endif
#ifdef __cplusplus
  HBRT_MARCH_BERNOULLI = (static_cast<unsigned>('X') << 0U) + (static_cast<unsigned>('2') << 8U) + (static_cast<unsigned>(' ') << 16U),
#else
  HBRT_MARCH_BERNOULLI = ((unsigned)('X') << 0U) + ((unsigned)('2') << 8U) + ((unsigned)(' ') << 16U),
#endif
#ifdef __cplusplus
  HBRT_MARCH_BERNOULLI2 = (static_cast<unsigned>('X') << 0U) + (static_cast<unsigned>('2') << 8U) + (static_cast<unsigned>('A') << 16U),
#else
  HBRT_MARCH_BERNOULLI2 = ((unsigned)('X') << 0U) + ((unsigned)('2') << 8U) + ((unsigned)('A') << 16U),
#endif
#ifdef __cplusplus
  HBRT_MARCH_BAYES1 = (static_cast<unsigned>('X') << 0U) + (static_cast<unsigned>('3') << 8U) + (static_cast<unsigned>(' ') << 16U),
#else
  HBRT_MARCH_BAYES1 = ((unsigned)('X') << 0U) + ((unsigned)('3') << 8U) + ((unsigned)(' ') << 16U),
#endif
#ifdef __cplusplus
  HBRT_MARCH_BAYES2 = (static_cast<unsigned>('B') << 0U) + (static_cast<unsigned>('2') << 8U) + (static_cast<unsigned>('5') << 16U),
#else
  HBRT_MARCH_BAYES2 = ((unsigned)('B') << 0U) + ((unsigned)('2') << 8U) + ((unsigned)('5') << 16U),
#endif
} hbrt_march_t;

/* Following definition is aim to keep compatible with 3.5.6 or earlier version */


#ifdef __cplusplus
}
#endif

#endif // HBDK_MARCH_H_
