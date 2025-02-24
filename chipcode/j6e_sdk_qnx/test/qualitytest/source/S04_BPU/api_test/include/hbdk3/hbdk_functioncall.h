//===----- hbdk_functioncall.h - Runtime definition and helper function ---*- C -*-===//
//
//                     The HBDK Compiler Infrastructure
//
// This file is subject to the terms and conditions defined in file
// 'LICENSE.txt', which is part of this source code package.
//
//===-----------------------------------------------------------------------------===//
#ifndef HBDK_FUNCTIONCALL_H_
#define HBDK_FUNCTIONCALL_H_
#pragma once

#include "hbdk_config.h"
#include "hbdk_error.h"
#include "hbdk_march.h"

#ifdef __cplusplus
#include <cstdbool>
#include <cstdint>
extern "C" {
#else
#include <stdbool.h>
#include <stdint.h>
#endif

#ifndef bpu_addr_t
#define bpu_addr_t uint64_t
#endif

typedef enum {
  REG_TYPE_NOT_SET = 0XFF,
  REG_TYPE_IMMEDIATE_ADDRESS,
  REG_TYPE_HEAP_OFFSET_ADDRESS,
  REG_TYPE_RAM_OFFSET_ADDRESS,
  REG_TYPE_CONSTANT,
} hbrt_register_usage_t;

typedef struct {
  // image before resizer, skip resizer if both Y and UV are nullptr
  bpu_addr_t y_address;   ///< nullptr if no Y
  bpu_addr_t uv_address;  ///< nullptr if no UV
  uint16_t y_height;
  uint16_t y_width;
  uint16_t y_stride;
  // ROI before resizer
  int16_t y_top;
  int16_t y_bottom;  ///< either inclusive or exclusive (MARCH dependent), just set into FUNCCALL field
  int16_t y_left;
  int16_t y_right;          ///< either inclusive or exclusive (MARCH dependent), just set into FUNCCALL field
  uint8_t y_top_subpixel;   ///< unit is 1/256 pixel
  uint8_t y_left_subpixel;  ///< unit is 1/256 pixel
  // scale of resizer
  uint16_t step_h;              ///< unit is 1/256 pixel
  uint16_t step_w;              ///< unit is 1/256 pixel
  bool pad_with_nearest_pixel;  ///< false to pad Y=0 and UV=128, true to padding with nearest pixel
  // feature after resizer
  uint16_t dest_height;
  uint16_t dest_width;
} hbrt_resizer_config_type1_t;

typedef struct {
  // image before resizer, skip resizer if both Y and UV are nullptr
  bpu_addr_t y_address;   ///< nullptr if no Y
  bpu_addr_t uv_address;  ///< nullptr if no UV
  uint16_t y_height;
  uint16_t y_width;
  uint32_t y_stride;
  // ROI before resizer
  int32_t y_top_with_decimal;   ///< may contain a few bits of decimal (MARCH dependent), just set into FUNCCALL field
  int32_t y_left_with_decimal;  ///< may contain a few bits of decimal (MARCH dependent), just set into FUNCCALL field
  int16_t y_bottom;             ///< either inclusive or exclusive (MARCH dependent), just set into FUNCCALL field
  int16_t y_right;              ///< either inclusive or exclusive (MARCH dependent), just set into FUNCCALL field
  // scale of resizer
  uint32_t step_h_with_decimal;  ///< unit is MARCH dependent
  uint32_t step_w_with_decimal;  ///< unit is MARCH dependent
  bool pad_with_nearest_pixel;   ///< false to pad Y=0 and UV=128, true to padding with nearest pixel
  // feature after resizer
  uint16_t dest_height;
  uint16_t dest_width;
} hbrt_resizer_config_type2_t;

#define HBRT_MAX_INPUT_PER_RI (16U)

#if defined(COMPILE_X2) || defined(COMPILE_X2A)
typedef struct {
  uint64_t registers[6];
  uint64_t heap_base[2];
  uint32_t heap_register_index;
  uint32_t ram_register_index;
  bool enable_performance_counter;
  bool heap_register_index_valid;
  bool ram_register_index_valid;
  hbrt_resizer_config_type1_t resizer_config;
} hbrt_bernoulli_config_t;
#endif

#ifdef COMPILE_X3
typedef struct {
  uint64_t registers[20];
  hbrt_register_usage_t register_type[20];
  uint64_t heap_base[2];
  uint32_t enable_pe_mask;  ///< one bit for each PE
  bool enable_performance_counter;
  uint32_t snapshot_inst_index;
  hbrt_resizer_config_type2_t resizer_config;
} hbrt_bayes1_config_t;
typedef hbrt_bayes1_config_t hbrt_bernoulli3_config_t HBRT_DEPRECATED_NAME(hbrt_bayes1_config_t,
                                                                           hbrt_bernoulli3_config_t, 3.18.1);
#endif

#ifdef COMPILE_B25
typedef struct {
  uint64_t registers[12];
  hbrt_register_usage_t register_type[12];
  uint64_t heap_base[2];
  bool enable_performance_counter;
  bool performance_frame_end;
  uint32_t snapshot_inst_index;
} hbrt_bayes2_config_t;
#endif

#ifdef COMPILE_P1
typedef struct {
  uint64_t registers[20];
  hbrt_register_usage_t register_type[20];
  uint64_t heap_base[2];
  hbrt_resizer_config_type1_t resizer_config;
} hbrt_p1_config_t;
#endif

#define HBRT_BPU_CONFIG_SIZE 1024

typedef struct {
  char reserved[1019];
  bool is_init_fc;                      // For compiler internal use only
  uint32_t worst_execution_time_in_us;  //@since abi_version==2
} hbrt_bpu_config_common_t;

typedef union {
  char all_values[HBRT_BPU_CONFIG_SIZE];
  hbrt_bpu_config_common_t common_config_;
#if defined(COMPILE_X2) || defined(COMPILE_X2A)
  hbrt_bernoulli_config_t bernoulli_config_;
#endif
#ifdef COMPILE_X3
  hbrt_bayes1_config_t bayes1_config_;
#endif
#ifdef COMPILE_B25
  hbrt_bayes2_config_t bayes2_config_;
#endif
#ifdef COMPILE_P1
  hbrt_p1_config_t p_1_config_;
#endif
} hbrt_bpu_config_t;

///@since HBDK 3.18
#define HBRT_FC_ABI_VERSION (2U)

typedef struct {
  // mandatory fields
  uint64_t abi_version;
  hbrt_march_t march;
  bool can_enable_preemption;  /// Eligible to be processed by hbrtRiEnablePreemption
  char reserved[3];
  bpu_addr_t inst_address;
  uint32_t inst_number;
  uint32_t interrupt_number;
  uint32_t core_index;
  uint32_t execution_time_in_us;
  hbrt_bpu_config_t bpu_config_;
  // misc for debugging
  bpu_addr_t debug_stream_for_this_fc;
  bpu_addr_t debug_c_strings_for_this_fc;
} hbrt_funccall_t;

#ifdef __cplusplus
}
#endif

#endif  // HBDK_FUNCTIONCALL_H_
